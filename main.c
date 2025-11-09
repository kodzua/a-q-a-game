#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include "JEU_QA_LL_BIBLIO.h"
#include "JEU_QA_LL_BIBLIO.c"

const char* password = "11037";

int main() {
    srand(time(NULL));
    int choice;  // for the main menu
    int choice1; // for the administration menu
    question* head = NULL;
    question* head1 = NULL;
    question* head2 = NULL;
    question* head3 = NULL; // these are for the sub-lists (choice 9 of the admin menu)
    player* headp = NULL;
    game* headg = NULL;
    char pass[255];
    read_from_file(&head);
    do {
        printf("----------------------------MAIN MENU----------------------------\n");
        printf("   1. play a game\n");
        printf("   2. administration\n");
        printf("   3. exit\n");
        printf("enter your choice here ---> ");
        scanf("%d", &choice);
        if (choice == 1) {
            launch_game(&headp, head, &headg);
        }
        else if (choice == 2) {
            int attempts = 5;
            printf("for authentication, please enter the password : ");
            scanf("%s", pass);
            while (strcmp(pass, password) != 0 && attempts > 1) {
                attempts--;
                printf("incorrect password! please re-try (%d attempt(s) left)\n", attempts);
                scanf("%s", pass);
            }
            if (strcmp(pass, password) != 0) {
                exit(1);
            }
            #ifdef _WIN32
                system("cls");
            #else
                system("clear");
            #endif
            do {
                printf("----------------------------ADMINISTRATION MENU----------------------------\n");
                printf("   1. add a question\n");
                printf("   2. delete a question\n");
                printf("   3. add a player\n");
                printf("   4. delete a player\n");
                printf("   5. view players' scores\n");
                printf("   6. sort players by number of games played\n");
                printf("   7. sort players by score\n");
                printf("   8. view questions with the highest correct answer rate\n");
                printf("   9. view the questions categorized by difficulty\n");
                printf("   10. return to main menu\n");
                printf("enter your choice here --> ");
                scanf("%d", &choice1);
                if (choice1 == 1) {
                    add_question(&head);
                }
                else if (choice1 == 2) {
                    int num;
                    display_questions(head);
                    printf("enter the number of the question you wish to delete : ");
                    scanf("%d", &num);
                    delete_question(&head, num);
                }
                else if (choice1 == 3) {
                    register_player(&headp);
                }
                else if (choice1 == 4) {
                    char pseudo[255];
                    printf("enter the pseudonym of the player you want to delete : ");
                    scanf("%s", pseudo);
                    delete_player(&headp, pseudo);
                }
                else if (choice1 == 5) {
                    display_scores(headp);
                }
                else if (choice1 == 6) {
                    sorting_players_num_games(&headp);
                    printf("sort successfully completed.\n");
                    display_players_num_games(headp);
                }
                else if (choice1 == 7) {
                    sorting_players_total_score(&headp); 
                    printf("sort successfully completed.\n");
                    display_scores(headp);
                }
                else if (choice1 == 8) {
                    correct_answers_highest_rate(head);   
                }
                else if (choice1 == 9) {
                    splitting_list(head, &head1, &head2, &head3);
                    printf("easy :\n");
                    display_questions(head1);
                    printf("medium :\n");
                    display_questions(head2);
                    printf("hard :\n");
                    display_questions(head3);
                }
                else if (choice1 < 1 || choice1 > 10) {
                    printf("invalid choice, please pick a valid option.\n");
                }
            } while (choice1 != 10);
            #ifdef _WIN32
                system("cls");
            #else
                system("clear");
            #endif
        } 
        else if (choice == 3) {
            printf("thank you for trying my game out!\n");
        } 
        else {
            printf("invalid choice, please pick a valid option.\n");
        }
    } while (choice != 3);
    free_list(head);
    free_list(head1);
    free_list(head2);
    free_list(head3);
    free_favorite_domains(headp->fav_domain);
    free_players(headp);
    free_games(headg);
    
    return 0;
}
