#include "greatest.h"
#include "../hof.h"
#include <stdio.h>
#include <string.h>

TEST read_scores_optimal_size() {
    char hof_file[] = "tests/score/optimal_size";
    Player list_of_players[PLAYERS_LIMIT];

            ASSERT_EQ(5, read_scores(hof_file, list_of_players));
            ASSERT_STR_EQ("player1", list_of_players[0].name);
            ASSERT_EQ(100, list_of_players[0].score);
            ASSERT_STR_EQ("player5", list_of_players[4].name);
            ASSERT_EQ(50, list_of_players[4].score);

            PASS();
}

TEST read_scores_over_limit() {
    char hof_file[] = "tests/score/over_size";
    Player list_of_players[PLAYERS_LIMIT];

            ASSERT_EQ(PLAYERS_LIMIT, read_scores(hof_file, list_of_players));
            ASSERT_STR_EQ("player1", list_of_players[0].name);
            ASSERT_EQ(100, list_of_players[0].score);
            ASSERT_STR_EQ("player10", list_of_players[PLAYERS_LIMIT - 1].name);
            ASSERT_EQ(10, list_of_players[PLAYERS_LIMIT - 1].score);

            PASS();
}

TEST read_scores_nonexistent_file() {
    char hof_file[] = "tests/score/nonexistent";
    Player list_of_players[PLAYERS_LIMIT];

            ASSERT_EQ(0, read_scores(hof_file, list_of_players));

            PASS();
}

TEST save_and_read_scores() {
    Player list_of_players[PLAYERS_LIMIT] = {
            {"player1", 100},
            {"player2", 90},
            {"player3", 80}
    };
    int size = 3;
    char hof_file[] = "tests/score/test_save_file";

    save_scores(hof_file, list_of_players, size);

    Player loaded_players[PLAYERS_LIMIT];
    int loaded_size = read_scores(hof_file, loaded_players);

            ASSERT_EQ(size, loaded_size);
            ASSERT_MEM_EQ(list_of_players, loaded_players, size * sizeof(Player));

    remove(hof_file);
            PASS();
}

TEST add_player_to_list_optimal() {
    Player list_of_players[PLAYERS_LIMIT] = {
            {"player1", 100},
            {"player2", 90},
            {"player3", 80}
    };
    int size = 3;
    Player new_player = {"player4", 95};

            ASSERT(add_player_to_list(list_of_players, &size, new_player));
            ASSERT_EQ(4, size);
            ASSERT_STR_EQ("player4", list_of_players[1].name);
            ASSERT_EQ(95, list_of_players[1].score);

            PASS();
}

TEST add_player_to_list_over_limit() {
    Player list_of_players[PLAYERS_LIMIT];
    int size = PLAYERS_LIMIT;
    Player new_player = {"player11", 5};

    for (int i = 0; i < PLAYERS_LIMIT; i++) {
        sprintf(list_of_players[i].name, "player%d", i + 1);
        list_of_players[i].score = 100 - i * 10;
    }

            ASSERT_FALSE(add_player_to_list(list_of_players, &size, new_player));
            ASSERT_EQ(PLAYERS_LIMIT, size);

            PASS();
}

TEST add_player_update_existing() {
    Player list_of_players[PLAYERS_LIMIT] = {
            {"player1", 100},
            {"player2", 90},
            {"player3", 80}
    };
    int size = 3;
    Player new_player = {"player2", 95};

            ASSERT(add_player_to_list(list_of_players, &size, new_player));
            ASSERT_EQ(3, size);
            ASSERT_STR_EQ("player1", list_of_players[0].name);
            ASSERT_EQ(100, list_of_players[0].score);
            ASSERT_STR_EQ("player2", list_of_players[1].name);
            ASSERT_EQ(95, list_of_players[1].score);
            ASSERT_STR_EQ("player3", list_of_players[2].name);
            ASSERT_EQ(80, list_of_players[2].score);

            PASS();
}

TEST add_player_to_empty_list() {
    Player list_of_players[PLAYERS_LIMIT];
    int size = 0;
    Player new_player = {"player1", 100};

            ASSERT(add_player_to_list(list_of_players, &size, new_player));
            ASSERT_EQ(1, size);
            ASSERT_STR_EQ("player1", list_of_players[0].name);
            ASSERT_EQ(100, list_of_players[0].score);

            PASS();
}

SUITE (test_hall_of_fame) {
            RUN_TEST(read_scores_optimal_size);
            RUN_TEST(read_scores_over_limit);
            RUN_TEST(read_scores_nonexistent_file);
            RUN_TEST(save_and_read_scores);
            RUN_TEST(add_player_to_list_optimal);
            RUN_TEST(add_player_to_list_over_limit);
            RUN_TEST(add_player_update_existing);
            RUN_TEST(add_player_to_empty_list);
}
