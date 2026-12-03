#include "game.h"

#include <stdlib.h>
#include <string.h>

void game_init(Game *game) {
    if (game != NULL) {
        memset(game, 0, sizeof(*game));
    }
}

bool game_is_over(const Game *game) {
    return game != NULL && game->completed_boxes == BOX_COUNT;
}

static bool box_is_closed(const Game *game, int row, int col) {
    return game->horizontal[row][col] && game->horizontal[row + 1][col] &&
           game->vertical[row][col] && game->vertical[row][col + 1];
}

/* Only boxes incident to the new edge can possibly become complete. */
static int claim_box_if_closed(Game *game, int row, int col, int player) {
    if (row < 0 || row >= BOX_ROWS || col < 0 || col >= BOX_COLS) {
        return 0;
    }
    if (game->owner[row][col] != '\0' || !box_is_closed(game, row, col)) {
        return 0;
    }

    game->owner[row][col] = (player == 0) ? 'A' : 'B';
    game->scores[player]++;
    game->completed_boxes++;
    return 1;
}

MoveResult game_play_move(Game *game, int row1, int col1, int row2, int col2) {
    MoveResult result = {MOVE_OK, 0, 0};
    if (game == NULL) {
        result.status = MOVE_OUT_OF_BOUNDS;
        return result;
    }
    result.played_by = game->current_player;

    if (game_is_over(game)) {
        result.status = MOVE_GAME_OVER;
        return result;
    }
    if (row1 < 0 || row1 >= DOT_ROWS || row2 < 0 || row2 >= DOT_ROWS ||
        col1 < 0 || col1 >= DOT_COLS || col2 < 0 || col2 >= DOT_COLS) {
        result.status = MOVE_OUT_OF_BOUNDS;
        return result;
    }
    if (abs(row1 - row2) + abs(col1 - col2) != 1) {
        result.status = MOVE_NOT_ADJACENT;
        return result;
    }

    if (row1 == row2) {
        const int row = row1;
        const int col = (col1 < col2) ? col1 : col2;
        if (game->horizontal[row][col]) {
            result.status = MOVE_ALREADY_DRAWN;
            return result;
        }
        game->horizontal[row][col] = true;
        result.boxes_claimed += claim_box_if_closed(game, row - 1, col, result.played_by);
        result.boxes_claimed += claim_box_if_closed(game, row, col, result.played_by);
    } else {
        const int row = (row1 < row2) ? row1 : row2;
        const int col = col1;
        if (game->vertical[row][col]) {
            result.status = MOVE_ALREADY_DRAWN;
            return result;
        }
        game->vertical[row][col] = true;
        result.boxes_claimed += claim_box_if_closed(game, row, col - 1, result.played_by);
        result.boxes_claimed += claim_box_if_closed(game, row, col, result.played_by);
    }

    game->moves_made++;
    /* Standard Dots-and-Boxes rule: closing a box earns another turn. */
    if (result.boxes_claimed == 0) {
        game->current_player = 1 - game->current_player;
    }
    return result;
}

char game_winner(const Game *game) {
    if (!game_is_over(game)) {
        return '\0';
    }
    if (game->scores[0] == game->scores[1]) {
        return 'T';
    }
    return (game->scores[0] > game->scores[1]) ? 'A' : 'B';
}

const char *game_status_text(MoveStatus status) {
    switch (status) {
    case MOVE_OK:
        return "Move accepted.";
    case MOVE_OUT_OF_BOUNDS:
        return "Invalid move: coordinates must be within rows 0-4 and columns 0-5.";
    case MOVE_NOT_ADJACENT:
        return "Invalid move: choose two neighboring dots, not a diagonal or long line.";
    case MOVE_ALREADY_DRAWN:
        return "Invalid move: this line has already been drawn.";
    case MOVE_GAME_OVER:
        return "The game has already ended.";
    default:
        return "Unknown move result.";
    }
}

void game_print(const Game *game, FILE *stream) {
    if (game == NULL || stream == NULL) {
        return;
    }

    fprintf(stream, "\n================================================\n");
    fprintf(stream, "             DOTS AND BOXES  (4 x 5)\n");
    fprintf(stream, "================================================\n");
    fprintf(stream, "     0   1   2   3   4   5\n");
    for (int row = 0; row < DOT_ROWS; row++) {
        fprintf(stream, " %d   +", row);
        for (int col = 0; col < BOX_COLS; col++) {
            fprintf(stream, "%s+", game->horizontal[row][col] ? "---" : "   ");
        }
        fputc('\n', stream);

        if (row < BOX_ROWS) {
            fprintf(stream, "     ");
            for (int col = 0; col < BOX_COLS; col++) {
                fprintf(stream, "%c %c ", game->vertical[row][col] ? '|' : ' ',
                        game->owner[row][col] ? game->owner[row][col] : ' ');
            }
            fprintf(stream, "%c\n", game->vertical[row][BOX_COLS] ? '|' : ' ');
        }
    }
    fprintf(stream, "\nScore -> Player A: %d   Player B: %d   Claimed: %d/%d\n",
            game->scores[0], game->scores[1], game->completed_boxes, BOX_COUNT);
    fprintf(stream, "Valid coordinates: row 0-4, column 0-5.\n");
}
