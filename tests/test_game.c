#include "greatest.h"
#include "../board.h"
#include "../game.h"

extern Game *create_game();
extern void open_tile(Game *game, int row, int column);
extern void mine_mark(Game *game, int row, int column);
extern Board *create_board(int rows, int columns, int mines);

TEST open_tile_on_mine_sets_game_to_failed() {
    Game *game = create_game();
    game->board = create_board(5, 5, 10);
    
    game->board->tiles[0][0]->is_mine = true;

    open_tile(game, 0, 0);

    ASSERT_EQ(FAILED, game->game_state);
    destroy_game(game);
    PASS();
}

TEST mine_mark_marks_and_unmarks_tile() {
    Game *game = create_game();
    game->board = create_board(5, 5, 10);
    int row = 1, column = 1;
    mine_mark(game, row, column);
    ASSERT_EQ(MARKED, game->board->tiles[row][column]->tile_state);
    mine_mark(game, row, column);
    ASSERT_EQ(CLOSED, game->board->tiles[row][column]->tile_state);

    destroy_game(game);
    PASS();
}


TEST open_tile_with_bad_coordinates() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5);
    game->board = board;
    open_tile(game, -1, -1);
    open_tile(game, game->board->row_count, game->board->column_count);

    for (int row = 0; row < game->board->row_count; row++) {
        for (int column = 0; column < game->board->column_count; column++) {
            ASSERT_EQ(CLOSED, game->board->tiles[row][column]->tile_state);
        }
    }
    destroy_game(game);
    PASS();
}

TEST open_tile_without_mine_opens_tile() {
    Game *game = create_game();
    game->board = create_board(5, 5, 10);
    game->board->tiles[0][0]->is_mine = false;

    open_tile(game, 0, 0);

    ASSERT_EQ(OPEN, game->board->tiles[0][0]->tile_state);
    destroy_game(game);
    PASS();
}

TEST count_score_after_move() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 70);
    game->board = board;
    bool is_closed_tile_open = false;
    int score = 1;
    while (!is_closed_tile_open) {
        int row = rand() % game->board->row_count;
        int column = rand() % game->board->column_count;
        if (!game->board->tiles[row][column]->is_mine) {
            open_tile(game, row, column);
            score += game->board->tiles[row][column]->value;
            ASSERT_EQ(score, game->player->score);
            is_closed_tile_open = true;
        }
    }

    destroy_game(game);
    PASS();
}

TEST count_score_when_game_failed() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 30);
    game->board = board;
    game->player->score = 30;
    for (int row = 0; row < game->board->row_count; row++) {
        for (int column = 0; column < game->board->column_count; column++) {
            if (game->board->tiles[row][column]->is_mine) {
                open_tile(game, row, column);
                ASSERT_EQ(15, game->player->score);
                break;
            }
        }
    }

    destroy_game(game);
    PASS();
}

GREATEST_SUITE(game_suite) {
    RUN_TEST(open_mine);
    RUN_TEST(open_tile_with_bad_coordinates);
    RUN_TEST(count_score_after_move);
    RUN_TEST(count_score_when_game_failed);
    RUN_TEST(mine_mark_marks_and_unmarks_tile);
    RUN_TEST(open_tile_on_mine_sets_game_to_failed);
    RUN_TEST(open_tile_without_mine_opens_tile);
}