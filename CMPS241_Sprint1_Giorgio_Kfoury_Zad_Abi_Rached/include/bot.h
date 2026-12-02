#ifndef DOTS_AND_BOXES_BOT_H
#define DOTS_AND_BOXES_BOT_H

#include "game.h"

typedef struct {
    int r1, c1, r2, c2;
    long nodes_searched;
    int depth_used;
} BotMove;

/* Nonzero on success. Does not modify the supplied game. */
int bot_choose_move(const Game *game, int requested_depth, BotMove *out);

#endif
