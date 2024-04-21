#include "hof.h"
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>

void sort_players(Player *list_of_players, const int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (list_of_players[j].score < list_of_players[j + 1].score) {
                Player temp = list_of_players[j];
                list_of_players[j] = list_of_players[j + 1];
                list_of_players[j + 1] = temp;
            }
        }
    }
}

int read_scores(char *filename, Player *list_of_players) {
    assert(filename != NULL);
    assert(list_of_players != NULL);

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return 0;
    }

    memset(list_of_players, 0, sizeof(Player) * PLAYERS_LIMIT);  // Initialize all players to zero

    int index_of_player = 0;
    while (index_of_player < PLAYERS_LIMIT && fscanf(file, "%29s %d", list_of_players[index_of_player].name,
                                                     &list_of_players[index_of_player].score) == 2) {
        index_of_player++;
    }

    fclose(file);
    sort_players(list_of_players, index_of_player);
    return index_of_player;
}

void save_scores(char *filename, Player *list_of_players, const int size) {
    assert(filename != NULL);
    assert(list_of_players != NULL);

    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        return;
    }

    for (int i = 0; i < size; i++) {
        if (i < PLAYERS_LIMIT) {
            fprintf(file, "%s %d\n", list_of_players[i].name, list_of_players[i].score);
        }
    }

    fclose(file);
}

bool add_player_to_list(Player list_of_players[], int *size_of_list, const Player new_player) {
    assert(list_of_players != NULL && size_of_list != NULL);
    bool found = false;


    for (int i = 0; i < *size_of_list; i++) {
        if (strcmp(list_of_players[i].name, new_player.name) == 0) {
            if (list_of_players[i].score < new_player.score) {
                list_of_players[i].score = new_player.score;
                sort_players(list_of_players, *size_of_list);
            }
            return true;
        }
    }

    if (*size_of_list < PLAYERS_LIMIT) {
        list_of_players[*size_of_list] = new_player;
        (*size_of_list)++;
        sort_players(list_of_players, *size_of_list);
        return true;
    }

    return false;
}