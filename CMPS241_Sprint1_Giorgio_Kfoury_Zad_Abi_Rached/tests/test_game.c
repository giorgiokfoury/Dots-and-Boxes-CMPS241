#include "game.h"

#include <assert.h>
#include <stdio.h>

#define CHECK_OK(g, r1, c1, r2, c2) \
    assert(game_play_move((g), (r1), (c1), (r2), (c2)).status == MOVE_OK)

static void test_initial_state(void) {
    Game g;
    game_init(&g);
    assert(BOX_ROWS == 4 && BOX_COLS == 5);
    assert(DOT_ROWS == 5 && DOT_COLS == 6);
    assert(BOX_COUNT == 20 && TOTAL_EDGES == 49);
    assert(g.current_player == 0 && g.scores[0] == 0 && g.scores[1] == 0);
    assert(g.moves_made == 0 && !game_is_over(&g));
    assert(game_winner(&g) == '\0');
}

static void test_horizontal_and_vertical_lines(void) {
    Game g;
    game_init(&g);
    CHECK_OK(&g, 0, 0, 0, 1);
    assert(g.horizontal[0][0] && g.current_player == 1);
    CHECK_OK(&g, 1, 2, 0, 2); /* Reversed endpoint order. */
    assert(g.vertical[0][2] && g.current_player == 0);
    CHECK_OK(&g, 4, 5, 4, 4);
    assert(g.horizontal[4][4] && g.moves_made == 3);
}

static void test_invalid_moves_do_not_advance_turn(void) {
    Game g;
    game_init(&g);
    assert(game_play_move(&g, -1, 0, 0, 0).status == MOVE_OUT_OF_BOUNDS);
    assert(game_play_move(&g, 0, 6, 0, 5).status == MOVE_OUT_OF_BOUNDS);
    assert(game_play_move(&g, 0, 0, 1, 1).status == MOVE_NOT_ADJACENT);
    assert(game_play_move(&g, 0, 0, 0, 2).status == MOVE_NOT_ADJACENT);
    assert(game_play_move(&g, 0, 0, 0, 0).status == MOVE_NOT_ADJACENT);
    assert(g.current_player == 0 && g.moves_made == 0);

    CHECK_OK(&g, 0, 0, 0, 1);
    assert(game_play_move(&g, 0, 1, 0, 0).status == MOVE_ALREADY_DRAWN);
    assert(g.current_player == 1 && g.moves_made == 1);
}

static void test_single_box_and_extra_turn(void) {
    Game g;
    game_init(&g);
    CHECK_OK(&g, 0, 0, 0, 1); /* A */
    CHECK_OK(&g, 0, 0, 1, 0); /* B */
    CHECK_OK(&g, 1, 0, 1, 1); /* A */
    MoveResult last = game_play_move(&g, 0, 1, 1, 1); /* B closes (0,0) */
    assert(last.status == MOVE_OK && last.boxes_claimed == 1 && last.played_by == 1);
    assert(g.owner[0][0] == 'B' && g.scores[1] == 1);
    assert(g.current_player == 1 && g.completed_boxes == 1);
}

static void test_two_boxes_with_shared_edge(void) {
    Game g;
    game_init(&g);
    CHECK_OK(&g, 0, 0, 0, 1);
    CHECK_OK(&g, 0, 1, 0, 2);
    CHECK_OK(&g, 1, 0, 1, 1);
    CHECK_OK(&g, 1, 1, 1, 2);
    CHECK_OK(&g, 0, 0, 1, 0);
    CHECK_OK(&g, 0, 2, 1, 2);
    assert(g.completed_boxes == 0);
    MoveResult last = game_play_move(&g, 0, 1, 1, 1);
    assert(last.status == MOVE_OK && last.boxes_claimed == 2);
    assert(g.owner[0][0] == 'A' && g.owner[0][1] == 'A');
    assert(g.scores[0] == 2 && g.current_player == 0);
}

static void test_full_game_and_winner(void) {
    Game g;
    game_init(&g);
    for (int row = 0; row < DOT_ROWS; row++) {
        for (int col = 0; col < BOX_COLS; col++) {
            CHECK_OK(&g, row, col, row, col + 1);
        }
    }
    for (int row = 0; row < BOX_ROWS; row++) {
        for (int col = 0; col < DOT_COLS; col++) {
            CHECK_OK(&g, row, col, row + 1, col);
        }
    }
    assert(g.moves_made == TOTAL_EDGES);
    assert(g.completed_boxes == BOX_COUNT && game_is_over(&g));
    assert(g.scores[0] + g.scores[1] == BOX_COUNT);
    assert(game_winner(&g) == 'A' || game_winner(&g) == 'B' || game_winner(&g) == 'T');
    assert(game_play_move(&g, 0, 0, 0, 1).status == MOVE_GAME_OVER);
}

int main(void) {
    test_initial_state();
    test_horizontal_and_vertical_lines();
    test_invalid_moves_do_not_advance_turn();
    test_single_box_and_extra_turn();
    test_two_boxes_with_shared_edge();
    test_full_game_and_winner();
    puts("PASS: 6 unit-test scenarios (49-edge completed game included)");
    return 0;
}
