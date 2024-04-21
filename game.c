#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include "game.h"
#include "board.h"

/**
 * Change players score.
 * Adds value of opened tile to the score.
 * If game is solved/failed then multiples/divide the score by 2.
 */
void update_player_score(Game *game, int input_row, int input_column) {

    if (game->game_state == FAILED) {
        game->player->score /= 2;
    } else {
        game->player->score +=
                game->board->tiles[input_row][input_column]->value;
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
/**
 * Create and allocate pointers of a Board, Player and Game.
 * Sets Game state to PLAYING.
 * @return pointer to the Game
 */
Game *create_game(int row_count, int column_count) {
    Game *game = (Game *) calloc(1, sizeof(Game));
    if (game == NULL) {
        // Обробка помилки, якщо не вдалося виділити пам'ять для гри
        return NULL;
    }
    Player *player = (Player *) calloc(1, sizeof(Player));
    if (player == NULL) {
        // Обробка помилки, якщо не вдалося виділити пам'ять для гравця
        free(game); // Звільнення пам'яті, яка була виділена для гри
        return NULL;
    }
    game->player = player;
    game->player->score = 1;
    game->game_state = PLAYING;

    // Вибираємо координати першого безпечного ходу для гравця
    int first_move_row = generate_random_coordinates(row_count);
    int first_move_column = generate_random_coordinates(column_count);

    // Створюємо інші елементи гри
    game->board = create_board(row_count, column_count, 0);
    if (game->board == NULL) {
        // Обробка помилки, якщо не вдалося створити ігрову дошку
        free(game->player); // Звільнення пам'яті, яка була виділена для гравця
        free(game); // Звільнення пам'яті, яка була виділена для гри
        return NULL;
    }
    // Опціонально можна вивести координати першого безпечного ходу
    printf("First move: %d, %d\n", first_move_row, first_move_column);
    open_tile(game, first_move_row, first_move_column); // Відкриваємо перший безпечний хід
    return game;
}



/**
 * Open selected Tile(s) according to input coordinates.
 * Checks if input coordinates are in the correct range if Game state is playing.
 * Can change Game state to solved or failed.
 */
void open_tile(Game *game, int input_row, int input_column) {

    if (game->game_state != PLAYING
        || !is_input_data_correct(game->board, input_row, input_column)) {
        return;
    }

    if (game->board->tiles[input_row][input_column]->tile_state == CLOSED) {
        game->board->tiles[input_row][input_column]->tile_state = OPEN;

        if (game->board->tiles[input_row][input_column]->is_mine) {
            game->game_state = FAILED;
            open_all_mines(game->board);
        }

        if (!game->board->tiles[input_row][input_column]->is_mine
            && game->board->tiles[input_row][input_column]->value == 0) {
            open_neighbour_tiles(game, input_row, input_column);
        }
        if (is_game_solved(game->board)) {
            game->game_state = SOLVED;
        }
        update_player_score(game, input_row, input_column);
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
