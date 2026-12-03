#include "bot.h"
#include "game.h"

#include <assert.h>
#include <stdio.h>

static void legal_bot_from_every_position(void) {
    Game g;
    game_init(&g);
    while (!game_is_over(&g)) {
        BotMove m;
        assert(bot_choose_move(&g,2,&m));
        MoveResult r=game_play_move(&g,m.r1,m.c1,m.r2,m.c2);
        assert(r.status==MOVE_OK);
        assert(g.moves_made<=TOTAL_EDGES);
    }
    assert(g.completed_boxes==BOX_COUNT);
    assert(g.scores[0]+g.scores[1]==BOX_COUNT);
    BotMove extra;
    assert(!bot_choose_move(&g,2,&extra));
}

static void must_take_free_box(void) {
    Game g;
    game_init(&g);
    assert(game_play_move(&g,0,0,0,1).status==MOVE_OK);
    assert(game_play_move(&g,0,0,1,0).status==MOVE_OK);
    assert(game_play_move(&g,1,0,1,1).status==MOVE_OK);
    BotMove chosen;
    assert(bot_choose_move(&g,3,&chosen));
    Game next=g;
    MoveResult mr=game_play_move(&next,chosen.r1,chosen.c1,chosen.r2,chosen.c2);
    assert(mr.status==MOVE_OK);
    assert(mr.boxes_claimed>=1); /* Closing first box beats a quiet move. */
}

static void bot_avoids_giving_away_easy_box(void) {
    Game g;
    game_init(&g);
    assert(game_play_move(&g,0,0,0,1).status==MOVE_OK);
    assert(game_play_move(&g,0,0,1,0).status==MOVE_OK);
    BotMove chosen;
    assert(bot_choose_move(&g,3,&chosen));
    Game after=g;
    MoveResult mr=game_play_move(&after,chosen.r1,chosen.c1,chosen.r2,chosen.c2);
    assert(mr.status==MOVE_OK);
    /* Do not create a third side of the top-left box while other safe moves exist. */
    int count=(int)after.horizontal[0][0]+(int)after.horizontal[1][0]+
              (int)after.vertical[0][0]+(int)after.vertical[0][1];
    assert(count<3);
}

int main(void) {
    legal_bot_from_every_position();
    must_take_free_box();
    bot_avoids_giving_away_easy_box();
    puts("PASS: bot legal full game, forced box and safe-move strategy");
    return 0;
}
