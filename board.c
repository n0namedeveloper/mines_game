#include <assert.h>
#include <stdlib.h>
#include <time.h>
#include "board.h"

bool is_mine_on(Board *board, int row, int column) {
    assert(board != NULL);
    return row >= 0 && row < board->row_count && column >= 0
           && column < board->column_count
           && board->tiles[row][column]->is_mine;
}

int count_neighbour_mines(Board *board, int row, int column) {
    assert(board != NULL);
    int count = 0;
    for (int drow = -1; drow <= 1; drow++) {
        for (int dcolumn = -1; dcolumn <= 1; dcolumn++) {
            if (is_mine_on(board, row + drow, column + dcolumn)) {
                count++;
            }
        }
    }
    return count;
}

void set_tile_values(Board *board) {
    assert(board != NULL);
    for (int row = 0; row < board->row_count; row++) {
        for (int column = 0; column < board->column_count; column++) {
            if (board->tiles[row][column]->is_mine) {
                board->tiles[row][column]->value = -1;
            } else {
                board->tiles[row][column]->value =
                        count_neighbour_mines(board, row, column);
            }
        }
    }
}

void mark_all_mines(Board *board) {
    assert(board != NULL);
    for (int row = 0; row < board->row_count; row++) {
        for (int column = 0; column < board->column_count; column++) {
            if (board->tiles[row][column]->is_mine) {
                board->tiles[row][column]->tile_state = MARKED;
            }
        }
    }
}

int generate_random_coordinates(int upper_range) {
    return rand() % upper_range;
}

void set_mines_randomly(Board *board, int safe_row, int safe_column) {
    assert(board != NULL);

    int board_mine_count = 0;
    srand(time(NULL));
    while (board_mine_count < board->mine_count) {
        int random_row = generate_random_coordinates(board->row_count);
        int random_column = generate_random_coordinates(board->column_count);

        if (!((abs(random_row - safe_row) <= 1) && (abs(random_column - safe_column) <= 1)) &&
            !board->tiles[random_row][random_column]->is_mine) {

            board->tiles[random_row][random_column]->is_mine = true;
            board_mine_count++;
        }
    }
}

Board *create_board(int row_count, int column_count, int mine_count) {
    Board *board = (Board *)calloc(1, sizeof(Board));
    if (!board) return NULL;

    board->row_count = row_count;
    board->column_count = column_count;
    board->mine_count = mine_count;

    for (int row = 0; row < board->row_count; row++) {
        for (int column = 0; column < board->column_count; column++) {
            board->tiles[row][column] = (Tile *)calloc(1, sizeof(Tile));
            if (!board->tiles[row][column]) {
                for (int i = 0; i <= row; i++) {
                    for (int j = 0; j < (i < row ? board->column_count : column); j++) {
                        free(board->tiles[i][j]);
                    }
                }
                free(board);
                return NULL;
            }
            board->tiles[row][column]->tile_state = CLOSED;
            board->tiles[row][column]->is_mine = false;
        }
    }
    return board;
}

void destroy_board(Board *board) {
    assert(board != NULL);

    for (int row = 0; row < board->row_count; row++) {
        for (int column = 0; column < board->column_count; column++) {
            free(board->tiles[row][column]);
        }
    }
    free(board);
}

bool is_input_data_correct(Board *board, int input_row, int input_column) {
    return input_row >= 0 && input_row < board->row_count &&
           input_column >= 0 &&
            input_column < board->column_count;
}

void open_all_mines(Board *board) {
    assert(board != NULL);
    for (int row = 0; row < board->row_count; row++) {
        for (int column = 0; column < board->column_count; column++) {
            if (board->tiles[row][column]->is_mine) {
                board->tiles[row][column]->tile_state = OPEN;
            }
        }
    }
}

bool is_game_solved(Board *board) {
    assert(board != NULL);
    for (int row = 0; row < board->row_count; row++) {
        for (int column = 0; column < board->column_count; column++) {
            Tile *tile = board->tiles[row][column];
            // Якщо клітинка з міною не позначена, або безпечна клітинка закрита, гра ще не завершена
            if ((tile->is_mine && tile->tile_state != MARKED) ||
                (!tile->is_mine && tile->tile_state == CLOSED)) {
                return false;
            }
        }
    }
    return true; // Усі міни позначені, і всі безпечні клітинки відкриті
}