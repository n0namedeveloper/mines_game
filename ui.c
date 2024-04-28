#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <stdlib.h>

#include "ui.h"
#include "view.h"
#include "str_utils.h"

#define HOF_FILENAME "score.txt"

/* private functions */
void game_loop(Game *game);
void print_play_field(Game *game, int input_row, int input_column);
void print_score(Player *list_of_players, int number_of_all_players);
void print_input_rules();
void print_board(Board *board); // Прототип для нової функції

/**
 * Print current state of the board.
 */
void print_board(Board *board) {
    printf("\nBoard:\n");
    for (int i = 0; i < board->row_count; i++) {
        for (int j = 0; j < board->column_count; j++) {
            Tile *tile = board->tiles[i][j];
            if (tile->tile_state == OPEN) {
                if (tile->is_mine) {
                    printf("* ");
                } else {
                    printf("%d ", tile->value);
                }
            } else if (tile->tile_state == MARKED) {
                printf("F ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

/**
 * Ask a player for his name and store in the game.
 */
void read_player_name(Game *game) {
    assert(game != NULL);
    printf("Zadajte vaše meno prosím: \n");
    char name_of_player[MAX_PLAYER_LENGTH];
    fgets(name_of_player, MAX_PLAYER_LENGTH, stdin);
    str_remove_spaces(name_of_player);
    strcpy(game->player->name, name_of_player);
}

/**
 * Handle whole process of the Game
 */
void play_game(Game *game) {
    assert(game != NULL);

    // Ask the user for board size and mine count
    int row_count, column_count, mine_count;
    printf("Zadajte počet riadkov, stĺpcov a mín oddelené medzerou: ");
    scanf("%d %d %d", &row_count, &column_count, &mine_count);

    // Validate user input
    if (row_count <= 0 || column_count <= 0 || mine_count <= 0 || mine_count >= row_count * column_count) {
        printf("Neplatné hodnoty! Zadajte kladні числа, відмінні від нуля, і кількість мін менше, ніж загальна кількість клітинок.\n");
        return;
    }

    // Create the game board with user-defined parameters
    game->board = create_board(row_count, column_count, mine_count);

    Player list_of_players[PLAYERS_LIMIT];
    int size_of_list = read_scores(HOF_FILENAME, list_of_players);
    if (size_of_list > 0) {
        print_score(list_of_players, size_of_list);
    }

    while (game->game_state == PLAYING) {
        print_board(game->board); // Виклик нової функції для відображення дошки
        printf("Enter command (o ROW COL or m ROW COL): ");

        char command;
        int row, col;
        scanf(" %c %d %d", &command, &row, &col);

        if (command == 'o') {
            open_tile(game, row, col);
        } else if (command == 'm') {
            mine_mark(game, row, col);
        } else {
            printf("Invalid command. Please enter 'o' to open or 'm' to mark a mine.\n");
            continue;
        }
    }

    if (game->game_state == SOLVED) {
        printf("Gratulujem %s. Riešenie je správne!\n", game->player->name);
    } else {
        printf("Ľutujem %s. Riešenie je nesprávne!\n", game->player->name);
    }
    printf("Vaše skóre je: %d\n", game->player->score);

    bool is_player_added_to_list =
            add_player_to_list(list_of_players, &size_of_list, *game->player);

    if (is_player_added_to_list) {
        save_scores(HOF_FILENAME, list_of_players, size_of_list);
    }
}

/**
 * Handles players input process
 * Loops until game state is playing
 */
void game_loop(Game *game) {
    assert(game != NULL);
    int input, input_row = -1, input_column = -1;
    do {
        print_play_field(game, input_row, input_column);
        print_input_rules();

        while ((input = scanf("%d %d", &input_row, &input_column)) == 0) {
            scanf("%*[^\n] %*[^\n]");
            print_input_rules();
        }
        if (input != EOF) {
            // if input is not empty and is correct then open the tileopen_tile(game, input_row - 1, input_column - 1);
        }
    } while (game->game_state == PLAYING);
    print_play_field(game, input_row, input_column);
}

void print_score(Player *list_of_players, int number_of_all_players) {
    char *text = view_hof(list_of_players, number_of_all_players);
    printf("%s", text);
    free(text);
}

void print_play_field(Game *game, int input_row, int input_column) {
    char *field = view_play_field(game->board, input_row, input_column);
    printf("\n%s\n", field);
    free(field);
}

void print_input_rules() {
    printf("Zadajte číslo riadka, medzeru a číslo stĺpca. Napr. 2 3, 5 9\n");
}