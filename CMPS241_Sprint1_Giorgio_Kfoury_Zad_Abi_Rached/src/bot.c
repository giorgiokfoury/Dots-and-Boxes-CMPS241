#include "bot.h"

#include <limits.h>
#include <stddef.h>

#define MAX_BOT_DEPTH 6
#define NEG_INF (-100000000)
#define POS_INF (100000000)

typedef struct {
    int r1, c1, r2, c2;
    int priority;
} Candidate;

typedef struct {
    int bot_player;
    long nodes;
} Search;

static int count_sides(const Game *g, int r, int c) {
    return (int)g->horizontal[r][c] + (int)g->horizontal[r + 1][c] +
           (int)g->vertical[r][c] + (int)g->vertical[r][c + 1];
}

/* Edges are enumerated in a stable order, for reproducible games/tests. */
static int enumerate(const Game *g, Candidate moves[TOTAL_EDGES]) {
    int n = 0;
    for (int r = 0; r < DOT_ROWS; ++r) {
        for (int c = 0; c < BOX_COLS; ++c) {
            if (!g->horizontal[r][c]) {
                moves[n++] = (Candidate){r,c,r,c+1,0};
            }
        }
    }
    for (int r = 0; r < BOX_ROWS; ++r) {
        for (int c = 0; c < DOT_COLS; ++c) {
            if (!g->vertical[r][c]) {
                moves[n++] = (Candidate){r,c,r+1,c,0};
            }
        }
    }
    return n;
}

static int evaluate(const Game *g, int bot_player) {
    const int opponent = 1 - bot_player;
    int three_sided = 0;
    int two_sided = 0;
    for (int r = 0; r < BOX_ROWS; ++r) {
        for (int c = 0; c < BOX_COLS; ++c) {
            if (!g->owner[r][c]) {
                int sides = count_sides(g,r,c);
                three_sided += (sides == 3);
                two_sided += (sides == 2);
            }
        }
    }
    /* Completing boxes matters much more than static edge placement. A
     * 3-sided box is a tactical opportunity for whoever moves next. */
    int initiative = (g->current_player == bot_player) ? 1 : -1;
    int result = 1000 * (g->scores[bot_player] - g->scores[opponent]);
    result += initiative * 160 * three_sided;
    result -= 3 * two_sided;
    if (game_is_over(g)) {
        result += 10000 * (g->scores[bot_player] > g->scores[opponent]);
        result -= 10000 * (g->scores[bot_player] < g->scores[opponent]);
    }
    return result;
}

/* Prefer captures, then safe edges that do not give an immediate box.
 * The game copy makes the heuristic independent of turn ownership. */
static int move_priority(const Game *g, const Candidate *m) {
    Game after = *g;
    int before_threes = 0;
    int after_threes = 0;
    for (int r=0;r<BOX_ROWS;++r) {
        for (int c=0;c<BOX_COLS;++c) {
            before_threes += (!g->owner[r][c] && count_sides(g,r,c)==3);
        }
    }
    MoveResult played = game_play_move(&after,m->r1,m->c1,m->r2,m->c2);
    if (played.status != MOVE_OK) return NEG_INF;
    for (int r=0;r<BOX_ROWS;++r) {
        for (int c=0;c<BOX_COLS;++c) {
            after_threes += (!after.owner[r][c] && count_sides(&after,r,c)==3);
        }
    }
    return played.boxes_claimed * 10000 - (after_threes - before_threes) * 150;
}

static void sort_moves(const Game *g, Candidate *moves, int n) {
    for (int i=0;i<n;++i) moves[i].priority=move_priority(g,&moves[i]);
    /* Stable insertion sort. At most 49 candidates. */
    for (int i=1;i<n;++i) {
        Candidate temp=moves[i];
        int j=i;
        while (j>0 && moves[j-1].priority<temp.priority) {
            moves[j]=moves[j-1];
            --j;
        }
        moves[j]=temp;
    }
}

static int alphabeta(const Game *g, int depth, int alpha, int beta, Search *s) {
    ++s->nodes;
    if (depth==0 || game_is_over(g)) return evaluate(g,s->bot_player);
    Candidate moves[TOTAL_EDGES];
    int n=enumerate(g,moves);
    if (n==0) return evaluate(g,s->bot_player);
    sort_moves(g,moves,n);
    int maximizing=(g->current_player==s->bot_player);
    int best=maximizing?NEG_INF:POS_INF;
    for (int i=0;i<n;++i) {
        Game child=*g;
        MoveResult mr=game_play_move(&child,moves[i].r1,moves[i].c1,moves[i].r2,moves[i].c2);
        if (mr.status!=MOVE_OK) continue;
        int score=alphabeta(&child,depth-1,alpha,beta,s);
        if (maximizing) {
            if (score>best) best=score;
            if (best>alpha) alpha=best;
        } else {
            if (score<best) best=score;
            if (best<beta) beta=best;
        }
        if (beta<=alpha) break;
    }
    return best;
}

int bot_choose_move(const Game *g, int requested_depth, BotMove *out) {
    if (!g || !out || game_is_over(g)) return 0;
    int depth=requested_depth;
    if (depth<1) depth=3;
    if (depth>MAX_BOT_DEPTH) depth=MAX_BOT_DEPTH;
    int remaining=TOTAL_EDGES-g->moves_made;
    if (depth>remaining) depth=remaining;
    /* Avoid pathological runtimes when depth is set aggressively. */
    if (remaining>22 && depth>3) depth=3;
    if (remaining>12 && depth>4) depth=4;
    Candidate moves[TOTAL_EDGES];
    int n=enumerate(g,moves);
    if (n==0) return 0;
    sort_moves(g,moves,n);
    Search search={g->current_player,0};
    int best=NEG_INF;
    int alpha=NEG_INF;
    int best_i=0;
    for (int i=0;i<n;++i) {
        Game child=*g;
        MoveResult mr=game_play_move(&child,moves[i].r1,moves[i].c1,moves[i].r2,moves[i].c2);
        if (mr.status!=MOVE_OK) continue;
        int score=alphabeta(&child,depth-1,alpha,POS_INF,&search);
        if (score>best) {
            best=score;
            best_i=i;
        }
        if (best>alpha) alpha=best;
    }
    *out=(BotMove){moves[best_i].r1,moves[best_i].c1,
                   moves[best_i].r2,moves[best_i].c2,search.nodes,depth};
    return 1;
}
