#include <assert.h>
#include <stdlib.h>
#include <time.h>
#include "board.h"


/**
 * Check if mine is on the current Tile.
 * @return true if Tile has mine on or false otherwise
 */
bool is_mine_on(Board *board, int row, int column) {
    assert(board != NULL);
    return row >= 0 && row < board->row_count && column >= 0
           && column < board->column_count
           && board->tiles[row][column]->is_mine;
}


/**
 * Count number of mines interacted with Tile.
 * @return count of mines
 */
int count_neighbour_mines(Board *board, int row, int column) {
    assert(board != NULL);

    // iterates with interacting tiles and counts clue value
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


/**
 * Set values to tiles according to neighbour mines count.
 * If Tile is a mine then value is set to -1.
 */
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


/**
 * When Game is won all mines are shown as marked.
 */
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


/**
 * Generate random value from 0 to upper range of the border.
 * @return random number in range 0 to upper_range param
 */
int generate_random_coordinates(int upper_range) {
    return rand() % upper_range;
}


/**
 * Generate random coordinates to row and column according to mine count value.
 * Randomly sets mines to the Board pointer
 */
void set_mines_randomly(Board *board, int safe_row, int safe_column) {
    assert(board != NULL);

    int board_mine_count = 0;
    srand(time(NULL)); // This can be called once in the main program, if necessary
    while (board_mine_count < board->mine_count) {
        int random_row = generate_random_coordinates(board->row_count);
        int random_column = generate_random_coordinates(board->column_count);

        // Checking that a randomly selected field is not the user's first choice
        // and also does not lie around this choice
        if (!((abs(random_row - safe_row) <= 1) && (abs(random_column - safe_column) <= 1)) &&
            board->tiles[random_row][random_column]->is_mine == false) {

            board->tiles[random_row][random_column]->is_mine = true;
            board_mine_count++;
        }
    }
}

/**
 * Create and allocate pointer of the Board.
 * @return pointer of the Board
 */
Board *create_board(int row_count, int column_count, int mine_count) {
    Board *board = (Board *)calloc(1, sizeof(Board));
    if (!board) return NULL; // Added check for successful memory allocation

    board->row_count = row_count;
    board->column_count = column_count;
    board->mine_count = mine_count;

    for (int row = 0; row < board->row_count; row++) {
        for (int column = 0; column < board->column_count; column++) {
            board->tiles[row][column] = (Tile *)calloc(1, sizeof(Tile));
            if (!board->tiles[row][column]) { // Added check for successful memory allocation
                // Here you need to add code to free the already allocated memory before the error
                return NULL;
            }
            board->tiles[row][column]->tile_state = CLOSED;
            board->tiles[row][column]->is_mine = false;
        }
    }
    // We do not place mines in this place
    // set_mines_randomly(board, safe_row, safe_column); - this should be done after the first user selection
    return board;
}


/**
 * Free the Board and each Tile.
 */
void destroy_board(Board *board) {
    assert(board != NULL);

    for (int row = 0; row < board->row_count; row++) {
        for (int column = 0; column < board->row_count; column++) {
            free(board->tiles[row][column]);
        }
    }
    free(board);
}


/**
 * Check if Game is solved.
 * @return false if Board consists of any Tile which is closed and has clue value, else true
 */
bool is_game_solved(Board *board) {
    assert(board != NULL);
    for (int row = 0; row < board->row_count; row++) {
        for (int column = 0; column < board->column_count; column++) {
            if (board->tiles[row][column]->tile_state == CLOSED
                && !board->tiles[row][column]->is_mine) {
                return false;
            }
        }
    }
    mark_all_mines(board);
    return true;
}


/**
 * Check if input row and column are within correct range.
 * @return true if input coordinates are within the range, false otherwise
 */
bool is_input_data_correct(Board *board, int input_row, int input_column) {
    assert(board != NULL);
    return input_row >= 0 && board->row_count > input_row
           && input_column >= 0 && board->column_count > input_column;
}


/**
 * If Game is lost all mines are shown.
 */
void open_all_mines(Board *board) {
    assert(board != NULL);
    for (int row = 0; row < board->row_count; row++) {
        for (int column = 0; column < board->column_count; column++) {
            if (board->tiles[row][column]->tile_state == CLOSED
                && board->tiles[row][column]->is_mine) {
                board->tiles[row][column]->tile_state = OPEN;
            }
        }
    }
}
