#include "greatest.h"
#include "../board.h"
#include "../game.h"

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
    if (game->board != NULL) {
        destroy_game(game);
    }
    PASS();
}

TEST count_score_after_move() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 70);
    if (game->board != NULL) {
        destroy_game(game);
    }
    PASS();
}

TEST count_score_when_game_failed() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 30);
    if (game->board != NULL) {
        destroy_game(game);
    }
    PASS();
}

TEST mine_mark() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5); 
    game->board = board;
    
   
    mine_mark(game, 0, 0);
    ASSERT_EQ(MARKED, game->board->tiles[0][0]->tile_state);
    
    
    mine_mark(game, 0, 0);
    ASSERT_EQ(CLOSED, game->board->tiles[0][0]->tile_state);

    if (game->board != NULL) {
        destroy_game(game);
    }
    PASS();
}

TEST mark_non_mine() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5);
    game->board = board;
    
    mine_mark(game, 1, 1);
    ASSERT_EQ(CLOSED, game->board->tiles[1][1]->tile_state);

    if (game->board != NULL) {
        destroy_game(game);
    }
    PASS();
}

TEST update_player_score_failed() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5);
    game->board = board;
    game->player->score = 10;
    open_tile(game, 0, 0); 
    ASSERT_EQ(5, game->player->score);

    if (game->board != NULL) {
        destroy_game(game);
    }
    PASS();
}

TEST update_player_score_solved() {
    Game *game = create_game();
    Board *board = create_board(2, 2, 0); 
    game->board = board;
    game->player->score = 10;

   
    game->game_state = SOLVED;
    update_player_score_solved(game, 0, 0); 
    ASSERT_EQ(20, game->player->score);

    if (game->board != NULL) {
        destroy_game(game);
    }
    PASS();
}

TEST open_tile_on_mine() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5); 
    game->board = board;
    
    open_tile(game, 0, 0); 
    ASSERT_EQ(FAILED, game->game_state);
    
    if (game->board != NULL) {
        destroy_game(game);
    }
    PASS();
}

TEST open_tile_on_non_mine() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5); 
    game->board = board;
    open_tile(game, 1, 1); 
    ASSERT_EQ(PLAYING, game->game_state);

    if (game->board != NULL) {
        destroy_game(game);
    }
    PASS();
}

TEST open_tile_solves_game() {
    Game *game = create_game();
    Board *board = create_board(2, 2, 0); 
    game->board = board;
    open_tile(game, 0, 0); 
    open_tile(game, 0, 1);
    open_tile(game, 1, 0);
    open_tile(game, 1, 1);
    ASSERT_EQ(SOLVED, game->game_state);

    if (game->board != NULL) {
        destroy_game(game);
    }
    PASS();
}

SUITE(test_game_functions) {
    RUN_TEST(open_tile_with_bad_coordinates);
    RUN_TEST(count_score_after_move);
    RUN_TEST(count_score_when_game_failed);
    RUN_TEST(mine_mark);
    RUN_TEST(mark_non_mine);
    RUN_TEST(update_player_score_failed);
    RUN_TEST(update_player_score_solved);
    RUN_TEST(open_tile_on_mine);
    RUN_TEST(open_tile_on_non_mine);
    RUN_TEST(open_tile_solves_game);
}
