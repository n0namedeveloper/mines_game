#include "greatest.h"
#include "../board.h"
#include "../game.h"

TEST open_mine() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5);
    game->board = board;
    for (int row = 0; row < game->board->row_count; row++) {
        for (int column = 0; column < game->board->column_count; column++) {
            if(game->board->tiles[row][column]->is_mine){
                open_tile(game, row, column);
            }
        }
    }
            ASSERT_EQ(FAILED, game->game_state);
    destroy_game(game);
            PASS();
}

TEST open_tile_on_mine_changes_game_state() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5); 
    game->board = board;
    game->board->tiles[0][0]->is_mine = true;
    open_tile(game, 0, 0); 
    ASSERT_EQ(FAILED, game->game_state);
    
    destroy_game(game);
    PASS();
}

TEST open_tile_on_non_mine_doesnt_change_game_state() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5); 
    game->board = board;
    
    open_tile(game, 1, 1); 
    ASSERT_EQ(PLAYING, game->game_state);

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



TEST mine_mark_marks_then_unmarks() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5); 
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
    
    mine_mark(game, 0, 0);
    ASSERT_EQ(MARKED, game->board->tiles[0][0]->tile_state);
    
    mine_mark(game, 0, 0);
    ASSERT_EQ(CLOSED, game->board->tiles[0][0]->tile_state);

    destroy_game(game);
            PASS();
}

TEST mine_mark_out_of_bounds() {
    Game *game = create_game();
    Board *board = create_board(10, 10, 5); 
    game->board = board;
    
    mine_mark(game, -1, -1);
    mine_mark(game, game->board->row_count, game->board->column_count);

    for (int row = 0; row < game->board->row_count; row++) {
        for (int column = 0; column < game->board->column_count; column++) {
            ASSERT_EQ(CLOSED, game->board->tiles[row][column]->tile_state);
        }
    }
    destroy_game(game);
    PASS();
}
TEST win_game_on_opening_all_safe_tiles() {
    Game *game = create_game();
    Board *board = create_board(5, 5, 2); 
    game->board = board;
    for (int row = 0; row < board->row_count; row++) {
        for (int column = 0; column < board->column_count; column++) {
            if (!board->tiles[row][column]->is_mine) {
                open_tile(game, row, column);
                        ASSERT_EQ(15, game->player->score);
                break;
            }
        }
    }
    ASSERT_EQ(SOLVED, game->game_state); 
    destroy_game(game);
    PASS();
}

TEST update_player_score_decreases_score_when_game_failed () {
    Game *game = create_game();
    Board *board = create_board(3, 3, 0); 
    game->board = board;
    game->game_state = FAILED;
    game->player->score = 10;
    update_player_score(game, 0, 0);
    ASSERT_EQ(5, game->player->score);

    destroy_game(game);
            PASS();
}


TEST update_player_score_doubles_score_when_game_solved () {
    Game *game = create_game();
    Board *board = create_board(3, 3, 0);  
    game->board = board;
    game->game_state = SOLVED;
    game->player->score = 10;
    update_player_score(game, 0, 0);
    ASSERT_EQ(20, game->player->score);

    destroy_game(game);
    PASS();
}


TEST open_neighbour_tiles_does_not_open_already_opened_tiles () {
    Game *game = create_game();
    Board *board = create_board(3, 3, 0);  
    game->board = board;
    for (int i = 0; i < game->board->row_count; i++) {
        for (int j = 0; j < game->board->column_count; j++) {
            open_tile(game, i, j);
        }
    }
    open_neighbour_tiles(game, 1, 1);
    for (int i = 0; i < game->board->row_count; i++) {
        for (int j = 0; j < game->board->column_count; j++) {
            ASSERT_EQ(OPEN, game->board->tiles[i][j]->tile_state);
        }
    }

    destroy_game(game);
    PASS();
}


SUITE (test_game) {
            RUN_TEST(open_mine);
            RUN_TEST(count_score_after_move);
            RUN_TEST(count_score_when_game_failed);
    RUN_TEST(open_tile_on_mine_changes_game_state);
    RUN_TEST(open_tile_on_non_mine_doesnt_change_game_state);
    RUN_TEST(open_tile_with_bad_coordinates);
    RUN_TEST(mine_mark_marks_then_unmarks);
    RUN_TEST(mine_mark_out_of_bounds);
    RUN_TEST(win_game_on_opening_all_safe_tiles);
    RUN_TEST(update_player_score_decreases_score_when_game_failed);
    RUN_TEST(update_player_score_doubles_score_when_game_solved);
    RUN_TEST(open_neighbour_tiles_does_not_open_already_opened_tiles);
}

