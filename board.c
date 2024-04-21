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
            if (board->tiles[row][column]->tile_state == CLOSED) {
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
            board->tiles[random_row][random_column]->is_mine == false) {

            board->tiles[random_row][random_column]->is_mine = true;
            board_mine_count++;
        }
    }
}

Board *create_board(int row_count, int column_count, int mine_count) {
    Board *board = (Board *)calloc(1, sizeof(Board));
    if (!board) return NULL; // Checking the successful allocation of memory

    board->row_count = row_count;
    board->column_count = column_count;
    board->mine_count = mine_count;

    // Allocate memory for each cell
    for (int row = 0; row < board->row_count; row++) {
        for (int column = 0; column < board->column_count; column++) {
            board->tiles[row][column] = (Tile *)calloc(1, sizeof(Tile));
            if (!board->tiles[row][column]) {
                // If you failed to allocate memory for a cell, you need to free the already allocated memory
                for (int i = 0; i < row; i++) {
                    for (int j = 0; j < board->column_count; j++) {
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
    // Notes: Mines will be placed after the first move of the user
    return board;
}

void destroy_board(Board *board) {
    assert(board != NULL);

    // Freeing up memory for each cell
    for (int row = 0; row < board->row_count; row++) {
        for (int column = 0; column < board->column_count; column++) {
            free(board->tiles[row][column]);
        }
    }
    free(board);
}

// Remarks: It is necessary to additionally implement the logic of interaction with the user to determine the first move
// and then call `set_mines_randomly` with coordinates that should not contain a mine.