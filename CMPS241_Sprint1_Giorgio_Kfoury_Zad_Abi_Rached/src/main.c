#include "bot.h"
#include "game.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_usage(const char *program) {
    printf("Usage: %s [--bot [--bot-depth 1..6]]\n", program);
    puts("Default: two human players (A and B). --bot: human A vs. hard bot B.");
    puts("At each turn enter: row1 col1 row2 col2 (e.g., 0 0 0 1).");
    puts("Claiming a box awards a point and an extra turn.");
    puts("Enter q to stop the game early.");
}

static int read_move(const char *line, int *r1, int *c1, int *r2, int *c2) {
    char trailing;
    return sscanf(line," %d %d %d %d %c",r1,c1,r2,c2,&trailing)==4;
}

int main(int argc, char **argv) {
    int bot=0, depth=3;
    for (int i=1;i<argc;++i) {
        if (strcmp(argv[i],"--help")==0 && argc==2) {
            print_usage(argv[0]);
            return 0;
        } else if (strcmp(argv[i],"--bot")==0) {
            bot=1;
        } else if (strcmp(argv[i],"--bot-depth")==0 && i+1<argc) {
            char *end=NULL;
            long parsed=strtol(argv[++i],&end,10);
            if (*end!='\0' || parsed<1 || parsed>6) {
                fputs("--bot-depth requires an integer from 1 to 6.\n",stderr);
                return 2;
            }
            depth=(int)parsed;
        } else {
            fprintf(stderr,"Unknown option: %s. Use --help.\n",argv[i]);
            return 2;
        }
    }
    if (!bot && depth!=3) {
        fputs("--bot-depth requires --bot.\n",stderr);
        return 2;
    }
    Game game;
    game_init(&game);
    printf("Welcome to Dots and Boxes! %s\n",bot?"Human A vs Hard Bot B.":"Two human players: A and B.");
    puts("Draw one horizontal or vertical line between adjacent dots.");
    puts("Complete a box to score a point and play again.");
    puts("Type q to exit.\n");
    char line[256];
    while (!game_is_over(&game)) {
        game_print(&game,stdout);
        if (bot && game.current_player==1) {
            BotMove move;
            if (!bot_choose_move(&game,depth,&move)) {
                fputs("Bot could not choose a move.\n",stderr);
                return 1;
            }
            MoveResult mr=game_play_move(&game,move.r1,move.c1,move.r2,move.c2);
            if (mr.status!=MOVE_OK) {
                fputs("Bot made an invalid move.\n",stderr);
                return 1;
            }
            printf("Bot B draws: %d %d %d %d (depth %d, %ld search nodes)\n",
                   move.r1,move.c1,move.r2,move.c2,move.depth_used,move.nodes_searched);
            if (mr.boxes_claimed) printf("Bot B completed %d box(es) and plays again!\n",mr.boxes_claimed);
            continue;
        }
        printf("Player %c's turn. Enter row1 col1 row2 col2: ",game.current_player?'B':'A');
        fflush(stdout);
        if (!fgets(line,sizeof(line),stdin)) {
            puts("\nEnd of input. Game stopped.");
            return 0;
        }
        if (line[0]=='q' || line[0]=='Q') {
            puts("Game stopped by player.");
            return 0;
        }
        if (!strchr(line,'\n') && !feof(stdin)) {
            int ch;
            while ((ch=getchar())!='\n' && ch!=EOF) {}
            puts("Please enter four integers on one line.");
            continue;
        }
        int r1,c1,r2,c2;
        if (!read_move(line,&r1,&c1,&r2,&c2)) {
            puts("Invalid input. Example: 0 0 0 1 (or q to quit).");
            continue;
        }
        MoveResult mr=game_play_move(&game,r1,c1,r2,c2);
        if (mr.status!=MOVE_OK) {
            puts(game_status_text(mr.status));
            puts("The current player can try again; no turn was lost.");
            continue;
        }
        if (mr.boxes_claimed) {
            printf("Player %c completed %d box%s and gets another turn!\n",
                   mr.played_by?'B':'A',mr.boxes_claimed,mr.boxes_claimed==1?"":"es");
        } else {
            puts("Line drawn. Turn passes to the other player.");
        }
    }
    game_print(&game,stdout);
    char winner=game_winner(&game);
    if (winner=='T') printf("GAME OVER: It's a tie! A = %d, B = %d.\n",game.scores[0],game.scores[1]);
    else printf("GAME OVER: Player %c wins! A = %d, B = %d.\n",winner,game.scores[0],game.scores[1]);
    return 0;
}
