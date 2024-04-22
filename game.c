#include <stdlib.h>
#include <assert.h>
#include "game.h"


/**
 * Change players score.
 * Adds value of opened tile to the score.
 * If game is solved/failed then multiples/divide the score by 2.
 */
void update_player_score(Game *game, int input_row, int input_column) {
    if (!game || !game->board || !is_input_data_correct(game->board, input_row, input_column)) {
        return;  
    }
    Tile *tile = game->board->tiles[input_row][input_column];
    if (tile->tile_state != OPEN) {
        return;
    }
    if (game->game_state == FAILED) {
        game->player->score /= 2;
    } else if (game->game_state == PLAYING) {
        if (!tile->is_mine) {
            game->player->score += tile->value;
        }
    }
    if (game->game_state == SOLVED) {
        game->player->score *= 2;
    }
}


/**
 * Open neighbour Tile if value of the clue is 0.
 * Checks main and mixed directions of the opened Tile.
 */
void open_neighbour_tiles(Game *game, int row, int column) {
    assert(game != NULL);
    // iterates every possible direction of opened Tile
    for (int d_row = -1; d_row <= 1; d_row++) {
        for (int d_column = -1; d_column <= 1; d_column++) {
            int a_row = row + d_row;
            int a_column = column + d_column;
            if (a_row >= 0 && a_row < game->board->row_count && a_column >= 0
                && a_column < game->board->column_count) {
                open_tile(game, a_row, a_column);
            }
        }
    }
}


/**
 * Create and allocate pointers of a Board, Player and Game.
 * Sets Game state to PLAYING.
 * @return pointer to the Game
 */
Game *create_game() {
    Game *game = (Game *) calloc(1, sizeof(Game));
    Player *player = (Player *) calloc(1, sizeof(Player));
    game->player = player;
    game->player->score = 1;
    game->game_state = PLAYING;
    return game;
}


/**
 * Open selected Tile(s) according to input coordinates.
 * Checks if input coordinates are in the correct range if Game state is playing.
 * Can change Game state to solved or failed.
 */
void open_tile(Game *game, int input_row, int input_column) {
    if (game->game_state != PLAYING || 
        !is_input_data_correct(game->board, input_row, input_column)) {
        return;
    }
    
    Tile *tile = game->board->tiles[input_row][input_column];
    if (tile->tile_state != CLOSED) {
        return;
    }
    tile->tile_state = OPEN;
    if (tile->is_mine) {
        game->game_state = FAILED;
        open_all_mines(game->board); 
        return;
    }
    if (tile->value == 0) {
        open_neighbour_tiles(game, input_row, input_column);
    }
    if (is_game_solved(game->board)) {
        game->game_state = SOLVED;
    }
}





    

void mine_mark(Game *game, int input_row, int input_column) {
    if (game->game_state != PLAYING || !is_input_data_correct(game->board, input_row, input_column)) {
        return;
    }

    Tile *tile = game->board->tiles[input_row][input_column];
    if (tile->tile_state == CLOSED) {
        tile->tile_state = MARKED;
    } else if (tile->tile_state == MARKED) {
        tile->tile_state = CLOSED;
    }
}


/**
 * Free pointers of the Player and Game.
 */
void destroy_game(Game *game) {
    assert(game != NULL);
    destroy_board(game->board);
    free(game->player);
    free(game);
}
