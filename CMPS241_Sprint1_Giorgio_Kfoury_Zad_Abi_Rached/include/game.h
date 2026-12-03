#ifndef DOTS_AND_BOXES_GAME_H
#define DOTS_AND_BOXES_GAME_H

#include <stdbool.h>
#include <stdio.h>

/* A 4x5 array of boxes has 5x6 dots. */
#define BOX_ROWS 4
#define BOX_COLS 5
#define DOT_ROWS (BOX_ROWS + 1)
#define DOT_COLS (BOX_COLS + 1)
#define BOX_COUNT (BOX_ROWS * BOX_COLS)
#define TOTAL_EDGES ((DOT_ROWS * BOX_COLS) + (BOX_ROWS * DOT_COLS))

typedef enum {
    MOVE_OK = 0,
    MOVE_OUT_OF_BOUNDS,
    MOVE_NOT_ADJACENT,
    MOVE_ALREADY_DRAWN,
    MOVE_GAME_OVER
} MoveStatus;

typedef struct {
    bool horizontal[DOT_ROWS][BOX_COLS];
    bool vertical[BOX_ROWS][DOT_COLS];
    char owner[BOX_ROWS][BOX_COLS]; /* 'A', 'B', or '\0' */
    int scores[2];
    int completed_boxes;
    int moves_made;
    int current_player; /* index 0 -> A; index 1 -> B */
} Game;

typedef struct {
    MoveStatus status;
    int boxes_claimed;
    int played_by; /* player index before the attempted move */
} MoveResult;

void game_init(Game *game);
bool game_is_over(const Game *game);
MoveResult game_play_move(Game *game, int row1, int col1, int row2, int col2);
void game_print(const Game *game, FILE *stream);
const char *game_status_text(MoveStatus status);
char game_winner(const Game *game); /* 'A', 'B', 'T' for tie, or '\0' if not finished */

#endif
