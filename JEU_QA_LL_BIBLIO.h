#ifndef  JEU_QA_LL_BIBLIO_H
#define  JEU_QA_LL_BIBLIO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct question {
    int number;
    char subject_area[50];
    char difficulty[10];
    char content[255];
    char answer[255];
    char* options[4]; // options for easy and medium levels
    int correct_answers_num; // to keep track of correct answers
    int answered; // to keep track of how many times the question has been answered
    int used; // 1 if the question has been picked already, 0 otherwise
    int fav; // 1 if from player's fav, 0 otherwise
    struct question* next;
} question;

typedef struct favorite_domains {
    char domain[50];
    struct favorite_domains* next;
} favorite_domains;

typedef struct player {
    int id;
    char pseudonym[30];
    char reg_date[10];
    favorite_domains* fav_domain;
    int num_games;
    int total_score;
    struct player* next;
} player;

typedef struct content {
    int number;
    char given_answer[255];
    int domain; // 1 for favorite, 0 otherwise
    int score;
} content;

typedef struct game {
    int player_id;
    int level;
    content questions_answered[15];
    int scores;
    struct game* next;
} game;

char* uppercase(char *string);
char* trim_whitespace(char* input);
void read_from_file(question** head);
void add_question(question** head);
void add_favorite_domain(player* p, char* domain);
void storing_favorite_domains(player* p, char* player_input);
void display_questions(question* head);
question* access_pos_ll(question* head, int pos);
void delete_question(question** head, int num);
void register_player(player** head);
void display_scores(player* head);
void display_players_num_games(player* head);
void delete_player(player** head, char pseudo[30]);
void add_new_game(game** head, player* p, content* quest, int level, int* score);
void delete_game(game** head, int player_id, int level);
void splitting_list(question* head, question** head1, question** head2, question** head3);
question* random_question_selection(question* head, favorite_domains* domain, char difficulty[10]);
question* random_question_selection_by_difficulty(question* head, char difficulty[10]);
favorite_domains* random_domain(player* p);
int domain_check(question* quest, player* p);
int calculate_answer_score(question* quest, char* answer, int fav_domain);
void ask_questions(question* head, player* head1, int number, char* difficulty, int* score, content* answered_questions, int* index);
void launch_game(player** head, question* head1, game** head2);
void swap_adjacent_nodes(player** head, player* player1, player* player2);
void sorting_players_num_games(player** head);
void sorting_players_total_score(player** head);
void correct_answers_highest_rate(question* head);
void free_list(question* head);
void free_favorite_domains(favorite_domains* head);
void free_players(player* head);
void free_games(game* head);

#endif
