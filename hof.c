#include "hof.h"
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>

// Helper function to swap two players
void swap_players(Player *a, Player *b) {
    Player temp = *a;
    *a = *b;
    *b = temp;
}

// Sort players by score in descending order
void sort_players(Player *list_of_players, const int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (list_of_players[j].score < list_of_players[j + 1].score) {
                swap_players(&list_of_players[j], &list_of_players[j + 1]);
            }
        }
    }
}

// Read scores from a file and sort them
int read_scores(const char *filename, Player *list_of_players) {
    assert(filename && list_of_players);

    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return 0;
    }

    memset(list_of_players, 0, sizeof(Player) * PLAYERS_LIMIT);
    int index_of_player = 0;
    while (index_of_player < PLAYERS_LIMIT && fscanf(file, "%29s %d", list_of_players[index_of_player].name,
                                                     &list_of_players[index_of_player].score) == 2) {
        index_of_player++;
    }

    fclose(file);
    sort_players(list_of_players, index_of_player);
    return index_of_player;
}

// Save scores to a file
void save_scores(const char *filename, const Player *list_of_players, int size) {
    assert(filename && list_of_players);

    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Failed to open file for writing");
        return;
    }

    for (int i = 0; i < size && i < PLAYERS_LIMIT; i++) {
        fprintf(file, "%s %d\n", list_of_players[i].name, list_of_players[i].score);
    }

    fclose(file);
}

// Add a new player to the list or update the score if the player exists
bool add_player_to_list(Player *list_of_players, int *size_of_list, const Player new_player) {
    assert(list_of_players && size_of_list);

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