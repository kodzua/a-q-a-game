#include "JEU_QA_LL_BIBLIO.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

char* uppercase(char *string) {
    static char temp[4][255]; // 4 for safely utilizing the function 4 times at most at one
    static int index = 0;
    // i used static types in order to save the previous values in case of multiple calls at once
    index = (index + 1) % 4; // to prevent overwriting the previous indices 
    int i = 0;
    while (string[i] != '\0' && i < 254) { 
        temp[index][i] = toupper(string[i]);
        i++;
    }
    temp[index][i] = '\0'; 
    return temp[index]; 
}

char* trim_whitespace(char* input) { // using this for the scoring function only as it's the only one i faced an issue regarding this area with
    int i = 0;
    while (input[i] != '\0' && isspace(input[i])) {
        i++;
    }
    if (input[i] == '\0') {
        return input;
    }
    int j = strlen(input) - 1; // -1 for subtracting the null-terminator
    while (j > i && isspace(input[j])) {
        j--; // trimming
    }
    int k = 0;
    while (i <= j) {
        input[k] = input[i];
        k++;
        i++;
    }
    input[k] = '\0';
    return input;
}
        
void read_from_file(question** head) { // initializing the list
    FILE* file = fopen("questions.txt", "r");
    if (file == NULL) {
        printf("error. can't open this file.");
        return;
    }
    question* tail = NULL;
    char temp[700]; // a temporary array for the file's contents
    while (fgets(temp, sizeof(temp), file)) {
        question* quest = (question*)malloc(sizeof(question));
        if (quest == NULL) {
            printf("weren't capable of allocating memory...");
            return;
        }
        quest->next = NULL;
        quest->used = 0;
        quest->correct_answers_num = 0;
        quest->answered = 0;
        quest->fav = 0;
        sscanf(temp, "%d/%30[^/]/%10[^/]/%255[^/]/%255[^/]", &quest->number, quest->subject_area, quest->difficulty, quest->content, quest->answer); // we're using "/" as the delimiter
        if (strcmp(quest->difficulty, "easy") == 0) {
            quest->options[0] = (char*)malloc(256);
            quest->options[1] = (char*)malloc(256);
            sscanf(temp, "%*d/%*[^/]/%*[^/]/%*[^/]/%*[^/]/%255[^/]/%255[^/]", quest->options[0], quest->options[1]); // reading 2 options
        } 
        else if (strcmp(quest->difficulty, "medium") == 0) {
            for (int i = 0; i < 4; i++) {
                quest->options[i] = (char*)malloc(256);
            }
            sscanf(temp, "%*d/%*[^/]/%*[^/]/%*[^/]/%*[^/]/%255[^/]/%255[^/]/%255[^/]/%255[^/]", 
                   quest->options[0], quest->options[1], quest->options[2], quest->options[3]); // reading 4 options
        }
        if (*head == NULL) {
            *head = quest;
        }
        else {
            tail->next = quest;
        }
        tail = quest;
    }
    fclose(file);
}

void add_question(question** head) {
    question* p = (question*)malloc(sizeof(question));
    if (p == NULL) {
        printf("were not able to allocate memory.");
        return;
    }
    p->next = NULL; 
    p->used = 0;
    p->correct_answers_num = 0;
    p->answered = 0;
    p->fav = 0;
    printf("enter the following information : ");
    printf("question domain : ");
    scanf(" %[^\n]", p->subject_area);
    printf("difficulty (easy/medium/hard) : ");
    scanf(" %[^\n]", p->difficulty);
    if (strcmp(uppercase(p->difficulty), "EASY") != 0 && strcmp(uppercase(p->difficulty), "MEDIUM") != 0 && strcmp(uppercase(p->difficulty), "HARD") != 0) {
    do {
            printf("invalid difficulty level. please enter one from what's specified.\n");
            scanf(" %[^\n]", p->difficulty);
    } while (strcmp(uppercase(p->difficulty), "EASY") != 0 && strcmp(uppercase(p->difficulty), "MEDIUM") != 0 && strcmp(uppercase(p->difficulty), "HARD") != 0);
    }
    printf("question's text : ");
    scanf(" %[^\n]", p->content);
    printf("correct answer : ");
    scanf(" %[^\n]", p->answer);
    if (strcmp(uppercase(p->difficulty), "EASY") == 0 || strcmp(uppercase(p->difficulty), "MEDIUM") == 0) {
        p->options[0] = (char*)malloc(255*sizeof(char));
        p->options[1] = (char*)malloc(255*sizeof(char));
        printf("first option : ");
        scanf(" %[^\n]", p->options[0]);
        printf("second option : ");
        scanf(" %[^\n]", p->options[1]);
    }
    if (strcmp(uppercase(p->difficulty), "MEDIUM") == 0) {
        p->options[2] = (char*)malloc(255 * sizeof(char));
        p->options[3] = (char*)malloc(255 * sizeof(char));
        printf("third option : ");
        scanf(" %[^\n]", p->options[2]);
        printf("fourth option : ");
        scanf(" %[^\n]", p->options[3]);
    }
    if (*head == NULL) {
        *head = p;
        p->number = 1;
    } else {
        question* q = *head;
        int count = 1; // to find the number of the question
        while (q->next != NULL) {
            count++;
            q = q->next;
        }
        q->next = p;
        p->number = count+1;
    }
}

void display_questions(question* head) {
    while (head != NULL) {
        printf("%d. %s\n", head->number, head->content);
        head = head->next;
    }
}

question* access_pos_ll(question* head, int pos) {
    question* q = head;
    int i = 1;
    if (pos < 1) return NULL;
    while (q != NULL && i < pos) {
        q = q->next;
        i = i + 1;
    }
    return q;
}

void delete_question(question** head, int num) {
    question* p = NULL;
    if (num == 1) {
        p = *head;
        *head = p->next;
    }
    else {
        question* q = access_pos_ll(*head, num-1);
        if (q != NULL) {
            p = q->next;
            if (p != NULL) {
                q->next = p->next;
            }  
        }
    }
    if (strcmp(uppercase(p->difficulty), "EASY") == 0 || strcmp(uppercase(p->difficulty), "MEDIUM") == 0) {
        free(p->options[0]);
        free(p->options[1]);
        if (strcmp(uppercase(p->difficulty), "MEDIUM") == 0) {
            free(p->options[2]);
            free(p->options[3]);
        }
    }  
    free(p);
    question* temp = *head;
    int i = 1;
    while (temp != NULL) { // re-numbering
        temp->number = i;
        i++; 
        temp = temp->next;
    }
    printf("question deleted successfully.\n");
}

void add_favorite_domain(player* p, char* domain) {
    favorite_domains* domains = (favorite_domains*)malloc(sizeof(favorite_domains));
    if (domains == NULL) {
        printf("weren't capable of allocating memory\n");
        return;
    }
    strcpy(domains->domain, domain);
    domains->next = p->fav_domain; 
    p->fav_domain = domains;
}

void storing_favorite_domains(player* p, char* player_input) {
    char temp[50];
    int i;
    int j = 0;
    for (int i = 0; player_input[i] != '\0'; i++) {
        if (player_input[i] == '/') {
            if (j > 0) { 
                temp[j] = '\0';
                add_favorite_domain(p, temp);
                j = 0;
            }
        } else {
            temp[j] = player_input[i];
            j++;
        }
    }
    if (j > 0) { // storing the last domain (which isn't finished off with a '/')
        temp[j] = '\0';
        add_favorite_domain(p, temp);
    }
}

void register_player(player** head) {
    char player_input[255];
    player* p = (player*)malloc(sizeof(player));
    printf("enter the specifics of the player : \n");
    printf("pseudonym :\n ");
    scanf(" %[^\n]", p->pseudonym);
    printf("registration date (in the form yyyy-mm-dd) :\n ");
    scanf(" %[^\n]", p->reg_date);
    printf("player's favorite area(s) (separate with a /): \n");
    scanf(" %[^\n]", player_input);
    p->fav_domain = NULL; // initializing
    storing_favorite_domains(p, player_input);  
    p->num_games = 0;
    p->total_score = 0;
    p->next = NULL;
    if (*head == NULL) {
        *head = p;
    } else {
        player* q = *head;
        while (q->next != NULL) {
            q = q->next;
        }
        q->next = p;
    }
}

void display_scores(player* head) {
    while (head != NULL) {
        printf("%s's", head->pseudonym);
        printf(" score : %d\n", head->total_score);
        head = head->next;
    }
}

void display_players_num_games(player* head) {
    while (head != NULL) {
        printf("%s :", head->pseudonym);
        printf(" %d game(s)\n", head->num_games);
        head = head->next;
    }
}
 
void delete_player(player** head, char pseudo[30]) {
    player* p = *head;
    player* previous = NULL;
    while (p != NULL && strcmp(uppercase(p->pseudonym), uppercase(pseudo)) != 0) {
        previous = p;
        p = p->next;
    }
    if (p == NULL) {
        printf("the player you're looking for isn't on the list. \n");
        return;
    }
    if (previous == NULL) {
        *head = p->next;
    }
    else {
        previous->next = p->next;
    }
    free(p);
    player* q = *head;
    int i = 1;
    while (q != NULL) { // re-numbering the players
        q->id = i;
        i++;
        q = q->next;
    }    
    printf("player deleted successfully.\n");
} 

void add_new_game(game** head, player* p, content* quest, int level, int* score) {
    game* new = (game*)malloc(sizeof(game));
    new->player_id = p->id;
    new->level = level;
    new->scores = *score;
    new->next = NULL;
    for (int i = 0; i < 15; i++) {
        new->questions_answered[i] = quest[i]; 
    }

    if (*head == NULL) {
        *head = new;
    } else {
        game* q = *head;
        while (q->next != NULL) {
            q = q->next;
        }
        q->next = new;
    }
}

void delete_game(game** head, int player_id, int level) {
    game* temp = *head;
    if (temp == NULL) {
        printf("game non-existing.");
        return;
    }
    else {
        if (temp->player_id == player_id && temp->level == level) {
            *head = temp->next;
            free(temp);
            }
            game* previous;
            while (!(temp->player_id == player_id && temp->level == level)) {
                previous = temp;
                temp = temp->next;
            }
        previous->next = temp->next;
        free(temp);
    }
}

void splitting_list(question* head, question** head1, question** head2, question** head3) {
    question* p  = head;
    question* p1 = NULL;
    question* p2 = NULL;
    question* p3 = NULL;
    while (p != NULL) {
        question* next = p->next;  
        question* temp1 = (question*)malloc(sizeof(question)); // so as not to mess with the original list
        *temp1 = *p;
        temp1->next = NULL;
        if (strcmp(uppercase(temp1->difficulty), "EASY") == 0) {
            if (p1 != NULL) {
                p1->next = temp1;
            } else {
                *head1 = temp1;
            }
            p1 = temp1;
        } 
        else if (strcmp(uppercase(temp1->difficulty), "MEDIUM") == 0) {
            if (p2 != NULL) {
                p2->next = temp1;
            } else {
                *head2 = temp1;
            }
            p2 = temp1;
        } 
        else if (strcmp(uppercase(temp1->difficulty), "HARD") == 0) {
            if (p3 != NULL) {
                p3->next = temp1;
            } else {
                *head3 = temp1;
            }
            p3 = temp1;
        }
        p = next;
    }
    if (p1 != NULL) { 
        p1->next = NULL; 
    }
    if (p2 != NULL) { 
        p2->next = NULL; 
    }
    if (p3 != NULL) { 
        p3->next = NULL;
    }
}
        
question* random_question_selection(question* head, favorite_domains* domain, char difficulty[10]) {
    question* temp[50]; // to store the questions of the specified criteria 
    int i = 0;
    while (head != NULL) {
        if (strcmp((uppercase(head->subject_area)), uppercase(domain->domain)) == 0 && 
            strcmp(uppercase(head->difficulty), uppercase(difficulty)) == 0 && head->used == 0) {
            temp[i] = head;
            i++;
        }
        head = head->next;
    }
    if (i == 0) {
        return NULL;
    }
    int index = rand() % i;
    temp[index]->used = 1;
    return temp[index];
}

question* random_question_selection_by_difficulty(question* head, char difficulty[10]) {
    question* temp[50]; // to store the questions of the specified criteria
    int i = 0;
    while (head != NULL) {
        if (strcmp(uppercase(head->difficulty), uppercase(difficulty)) == 0 && head->used == 0) {
            temp[i] = head;
            i++;
        }
        head = head->next;
    }
    if (i == 0) {
        return NULL;
    }
    int index = rand() % i;
    temp[index]->used = 1;
    return temp[index];
} 

favorite_domains* random_domain(player* p) {
    int count = 0;
    favorite_domains* temp = p->fav_domain;
    while (temp != NULL) {
        count++; // to count the number of domains
        temp = temp->next;
    }
    int index = rand() % count;
    temp = p->fav_domain;
    for (int i = 0; i < index; i++) {
        temp = temp->next; // to access the randomly picked domain's node
    }
    return temp;
}

int domain_check(question* quest, player* p) {
    favorite_domains* domain = p->fav_domain;
    while (domain != NULL) {
        if (strcmp(quest->subject_area, domain->domain) == 0) {
            return 1; // player's fav, don't use
        }
        domain = domain->next;
    }
    return 0; // safe to use :>
}

int calculate_answer_score(question* quest, char* answer, int fav_domain) {
    trim_whitespace(quest->answer);
    trim_whitespace(answer);
        if (strcmp(uppercase(quest->answer), uppercase(answer)) != 0) {
            return 0; // no points awarded since the it's the wrong answer
        }
        else {
        if (strcmp(uppercase(quest->difficulty), "EASY") == 0) {
            if (fav_domain == 1) { // 1 for fav, 0 otherwise
                return 1;
            } else {
                return 2;
            }
        }
        else if (strcmp(uppercase(quest->difficulty), "MEDIUM") == 0) {
            if (fav_domain == 1) {
                return 2;
            } else {
                return 3;
            }
        }
        else if (strcmp(uppercase(quest->difficulty), "HARD") == 0) {
            if (fav_domain == 1) {
                return 4;
            } else {
                return 5;
            }
        }
    }
    }    

void ask_questions(question* head, player* head1, int number, char* difficulty, int* score, content* answered_questions, int* index) {
    char choice[5];
    char answer[255];
    question* temp = NULL;
    favorite_domains* domain;
    int scr = 0; // for the score
    for (int i = 0; i < number; i++) {
        printf("do you want the next question to necessarily be from your favorite domain(s)? (yes/no) : ");
        scanf("%s", choice);
        while (strcmp(uppercase(choice), "YES") != 0 && strcmp(uppercase(choice), "NO") != 0) {
            printf("invalid choice. please enter either a 'yes' or a 'no' : ");
            scanf("%s", choice);
        }
        if (strcmp(uppercase(choice), "YES") == 0) {
            int done = 0;
            domain = random_domain(head1);
            if ((domain == NULL || strlen(domain->domain) == 0) && done == 0){
                printf("some of your favorite domains aren't utilized in our database, sorry !\n");
                done = 1; 
            }
            else {
                int attempts = 100; // to ensure we don't get an infinite loop in case of a question that meets the wanted criteria not existing
                do {
                    temp = random_question_selection(head, domain, difficulty);
                    domain = random_domain(head1); // in case the domain picked up ran out of questions
                    attempts--;
                } while (attempts > 0 && temp == NULL);
                if (temp != NULL) {
                    temp->fav = 1;
                } else {
                    printf("no matching question found for your favorite domains (if you think it's an error from the game, please contact me!), we're going to generate a random question\n");
                    temp = random_question_selection_by_difficulty(head, difficulty);
                }
            }           
        }
        else {
            int tem = 0;
            do {
                temp = random_question_selection_by_difficulty(head, difficulty);
                tem = domain_check(temp, head1); 
            } while (tem == 1); // to ensure questions don't get picked from the player's favorite domains
            temp->fav = 0;
            if (temp == NULL) {
                printf("no valid question found.");
                return;
            }  
        }
        printf("%s ", temp->content);
        printf("[%s]\n", temp->subject_area);
        if (strcmp(uppercase(temp->difficulty), "EASY") == 0) {
            printf("- %s\n", temp->options[0]);
            printf("- %s\n", temp->options[1]);
        }
        if (strcmp(uppercase(temp->difficulty), "MEDIUM") == 0) {
            printf("- %s\n", temp->options[0]);
            printf("- %s\n", temp->options[1]);
            printf("- %s\n", temp->options[2]);
            printf("- %s\n", temp->options[3]);
        }
        printf("your answer -> "); 
        scanf(" %[^\n]", answer);  
        scr = calculate_answer_score(temp, answer, temp->fav);
        if (scr == 0) {
            printf("incorrect... the correct answer was : %s\n", temp->answer);
        }
        else {
            printf("correct answer ! %d point(s) granted\n", scr);
            temp->correct_answers_num++;
        }
        *score = *score + scr;
        temp->answered++;
        answered_questions[*index].number = temp->number;
        strcpy(answered_questions[*index].given_answer, answer);
        answered_questions[*index].domain = temp->fav;
        answered_questions[*index].score = calculate_answer_score(head, answer, temp->fav);  // storing answered questions
        (*index)++; // to move to the next slot in answered_questions field
    }
}

void launch_game(player** head, question* head1, game** head2) {
    char pseudo[30];
    int level;
    int i;
    char choice[5];
    int score = 0; 
    content answered_questions[15]; // to store answered questions
    int index = 1; // to track the questions stored in the new game structure
    printf("welcome ! please, enter your pseudonym here --> ");
    scanf(" %[^\n]", pseudo);
    player* temp = *head;
    int found = 0;
    while (temp != NULL && found == 0) {
        if (strcmp(uppercase(pseudo), uppercase(temp->pseudonym)) == 0) {
            found = 1;
            break; // i had to use it so that we do not accidentally move to the next player
        }
        temp = temp->next;
    }
    if (found == 0) {
        printf("player not found! we will register you now: ");
        register_player(head);
        temp = *head;
        while (temp != NULL) {
            if (strcmp(uppercase(pseudo), uppercase(temp->pseudonym)) == 0) {
                break;
            }
            temp = temp->next;
        }
    }
    printf("please select the level you want for the game (1, 2 or 3) :\n");
    do { 
        scanf("%d", &level);
    } while (level < 1 || level > 3);
    if (level == 1) {
        printf("easy : \n");
        ask_questions(head1, temp, 6, "easy", &score, answered_questions, &index);
        printf("medium : \n");
        ask_questions(head1, temp, 6, "medium", &score, answered_questions, &index);
        printf("hard : \n");
        ask_questions(head1, temp, 3, "hard", &score, answered_questions, &index);
    }
    else if (level == 2) {
        printf("easy : \n");
        ask_questions(head1, temp, 5, "easy", &score, answered_questions, &index);
        printf("medium : \n");
        ask_questions(head1, temp, 5, "medium", &score, answered_questions, &index);
        printf("hard : \n");
        ask_questions(head1, temp, 5, "hard", &score, answered_questions, &index);
    }
    else if (level == 3) {
        printf("easy : \n");
        ask_questions(head1, temp, 2, "easy", &score, answered_questions, &index);
        printf("medium : \n");
        ask_questions(head1, temp, 5, "medium", &score, answered_questions, &index);
        printf("hard : \n");
        ask_questions(head1, temp, 8, "hard", &score, answered_questions, &index);
    }
    else {
        printf("invalid input. please ensure picking from the specified levels.");
    }
    printf("game over ! your total score for this game was : %d\n", score);
    add_new_game(head2, temp, answered_questions, level, &score);
    temp->total_score = temp->total_score + score;
    temp->num_games++;
    question* temp1 = head1;
    while (temp1 != NULL) {
        temp1->used = 0; // restoring the fields to ensure the questions could repeat in another session
        temp1 = temp1->next; 
    }
}

void swap_adjacent_nodes(player** head, player* player1, player* player2) {
    player* temp = *head;
    while (temp != NULL && temp->next != player1) {
        temp = temp->next; // finding the node before player 1's
    }
    player* prev = temp;
    if (prev != NULL) {
        prev->next = player2;
    } else {
        *head = player2; // case of player 1 being the head
    }
    player1->next = player2->next;
    player2->next = player1;
}

void sorting_players_num_games(player** head) {
    int swapped;
do {
    swapped = 0; // as in false
    player* p = *head;
    player* q = (*head)->next;
    while (q != NULL) {
        if (q->num_games > p->num_games) {
            swap_adjacent_nodes(head, p, q);
            swapped = 1;
        }
        p = q;
        q = q->next;
    }
} while (swapped == 1);
}

void sorting_players_total_score(player** head) {
    int swapped;
do {
    swapped = 0; // as in false
    player* p = *head;
    player* q = (*head)->next;
    while (q != NULL) {
        if (q->total_score > p->total_score) {
            swap_adjacent_nodes(head, p, q);
            swapped = 1;
        }
        p = q;
        q = q->next;
    }
} while (swapped == 1);
}

void correct_answers_highest_rate(question* head) {
    float highest_rate = 0;
    question* temp = head;
    while (temp != NULL) {
        if (temp->answered > 0) { // to avoid division by zero
            float temp_rate = (float)temp->correct_answers_num / temp->answered; // (float) is to ensure a real result from the integer division
            if (temp_rate > highest_rate) {
                highest_rate = temp_rate;
            }
        }
        temp = temp->next;
    }
    if (highest_rate == 0) {
        printf("no questions have been answered yet.\n");
        return;
    }
    printf("questions with the highest correct answers rate :\n");
    temp = head;
    while (temp != NULL) {
        if (temp->answered > 0) {
            float temp_rate = (float)temp->correct_answers_num / temp->answered;
            if (temp_rate == highest_rate) {
                printf("%s\n", temp->content);
            }
        }
        temp = temp->next;
    }
}

void free_list(question* head) {
    question* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        for (int i = 0; i < 4; i++) {
            if (temp->options[i] != NULL) {
                free(temp->options[i]);
            }
        }
        free(temp);
    }
}

void free_favorite_domains(favorite_domains* head) {
    favorite_domains* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void free_players(player* head) {
    player* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void free_games(game* head) {
    game* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

