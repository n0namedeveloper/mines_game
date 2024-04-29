#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include "game.h"
#include "ui.h"
#include "board.h"

int main() {
    Game *game = create_game();
    read_player_name(game);

    // Цикл для повторных игр
    while (true) {
        Board *board = create_board(9, 9, 9);
        game->board = board;
        play_game(game);

        // Запрашиваем пользователя о повторной игре
        char input[4];
        printf("Do you want to play again? (yes/no): ");
        scanf("%3s", input);

        // Приводим ответ к нижнему регистру для упрощения проверки
        for (int i = 0; input[i]; i++) {
            input[i] = tolower(input[i]);
        }

        if (strcmp(input, "y") == 0 || strcmp(input, "ye") == 0 || strcmp(input, "yes") == 0) {
            // Если ответ "y", "ye" или "yes", продолжаем цикл (перезапускаем игру)
            continue;
        } else {
            // Иначе, выходим из цикла (завершаем игру)
            break;
        }
    }

    destroy_game(game);
    exit(EXIT_SUCCESS);
}