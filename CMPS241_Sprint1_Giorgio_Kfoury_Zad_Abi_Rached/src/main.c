#include "game.h"

#include <stdio.h>
#include <string.h>

static void print_usage(const char *program) {
    printf("Usage: %s [--help]\n", program);
    puts("Two human players connect adjacent dots to complete boxes.");
    puts("At each turn enter: row1 col1 row2 col2 (e.g., 0 0 0 1).");
    puts("Claiming a box awards a point and an extra turn.");
    puts("Enter q to stop the game early.");
}

static int read_move(const char *line, int *r1, int *c1, int *r2, int *c2) {
    char trailing;
    if (sscanf(line, " %d %d %d %d %c", r1, c1, r2, c2, &trailing) != 4) {
        return 0;
    }
    return 1;
}

int main(int argc, char **argv) {
    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        print_usage(argv[0]);
        return 0;
    }
    if (argc != 1) {
        fprintf(stderr, "Unknown command line option. Use --help.\n");
        return 2;
    }

    Game game;
    game_init(&game);
    puts("Welcome to Dots and Boxes! Two players: A and B.");
    puts("Draw one horizontal or vertical line between adjacent dots.");
    puts("Complete a box to score a point and play again.");
    puts("Type q to exit.\n");

    char line[256];
    while (!game_is_over(&game)) {
        int row1, col1, row2, col2;
        game_print(&game, stdout);
        printf("Player %c's turn. Enter row1 col1 row2 col2: ",
               game.current_player == 0 ? 'A' : 'B');
        fflush(stdout);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            puts("\nEnd of input. Game stopped.");
            return 0;
        }
        if (line[0] == 'q' || line[0] == 'Q') {
            puts("Game stopped by player.");
            return 0;
        }
        if (!strchr(line, '\n') && !feof(stdin)) {
            /* Discard the rest of an overlong line, then reject it. */
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            puts("Please enter four integers on one line.");
            continue;
        }
        if (!read_move(line, &row1, &col1, &row2, &col2)) {
            puts("Invalid input. Example: 0 0 0 1 (or q to quit).");
            continue;
        }

        MoveResult move = game_play_move(&game, row1, col1, row2, col2);
        if (move.status != MOVE_OK) {
            puts(game_status_text(move.status));
            puts("The current player can try again; no turn was lost.");
            continue;
        }
        if (move.boxes_claimed > 0) {
            printf("Player %c completed %d box%s and gets another turn!\n",
                   move.played_by == 0 ? 'A' : 'B', move.boxes_claimed,
                   move.boxes_claimed == 1 ? "" : "es");
        } else {
            puts("Line drawn. Turn passes to the other player.");
        }
    }

    game_print(&game, stdout);
    char winner = game_winner(&game);
    if (winner == 'T') {
        printf("GAME OVER: It's a tie! A = %d, B = %d.\n", game.scores[0], game.scores[1]);
    } else {
        printf("GAME OVER: Player %c wins! A = %d, B = %d.\n",
               winner, game.scores[0], game.scores[1]);
    }
    return 0;
}
