#include <stdlib.h>
#include <assert.h>
#include "game.h"


/**
 * Change players score.
 * Adds value of opened tile to the score.
 * If game is solved/failed then multiples/divide the score by 2.
 */
void update_player_score(Game *game, int input_row, int input_column) {
    // Додаємо значення відкритої клітинки до рахунку лише якщо гра триває
    if (game->game_state == PLAYING) {
        game->player->score += game->board->tiles[input_row][input_column]->value;
    }
    // Переносимо логіку зміни рахунку при завершенні гри в інші частини коду, де стан гри змінюється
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
    // Перевірка, чи гра все ще триває та чи введені координати коректні
    if (game->game_state != PLAYING || !is_input_data_correct(game->board, input_row, input_column)) {
        return;
    }

    Tile *tile = game->board->tiles[input_row][input_column];

    // Якщо клітинка вже відкрита або позначена, нічого не робимо
    if (tile->tile_state != CLOSED) {
        return;
    }

    // Відкриття клітинки
    tile->tile_state = OPEN;

    // Якщо клітинка містить міну, оновлюємо стан гри на FAILED і відкриваємо всі міни
    if (tile->is_mine) {
        game->game_state = FAILED;
        open_all_mines(game->board);
    } else {
        // Якщо значення клітинки 0, відкриваємо сусідні клітинки
        if (tile->value == 0) {
            open_neighbour_tiles(game, input_row, input_column);
        }

        // Перевіряємо, чи гра вирішена після кожного успішного ходу
        if (is_game_solved(game->board)) {
            game->game_state = SOLVED;
        }
    }

    // Оновлення рахунку гравця. Можливо, це потрібно зробити лише при певних умовах,
    // наприклад, якщо гра все ще триває або якщо клітинка без міни була відкрита.
    // Тут може знадобитися додаткова логіка в залежності від вашого дизайну гри.
    if (game->game_state == PLAYING) {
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
