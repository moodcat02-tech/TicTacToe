#include <stdio.h>
#define MAP_SIZE 9 //0 to 8
                                                //Continue game until win or draw
                                                //Game state
                                                //Player turn
                                                //Check win condition
                                                //Position taken check
                                                //Update board after valid move
                                                
char map[MAP_SIZE];
int choice;
int player = 1;
int game_status = 0; //0 = ongoing, 1 = win, -1 = draw

void welcome(void);
int pick_position(int player);
int check_win(void);

int main(void) {
    printf("Welcome to Tic Tac Toe!\nPlayer 1 is 'X' and Player 2 is 'O'.\nPlayer 1 starts first.\n\n");

    for (int i = 0; i < MAP_SIZE; i++)
    map[i] = '1' + i;
    
    do{
    welcome();

 char mark = (player == 1) ? 'X' : 'O';
        printf("\nPlayer %d's turn (%c)", player, mark);
        choice = pick_position(player);
        map[choice - 1] = mark;

        game_status = check_win();
        if (game_status == 0)
            player = (player == 1) ? 2 : 1;
    } while (game_status == 0);

    welcome();
    if (game_status == 1){
        printf("Player %d wins! Congratulations!\n", player);
    } else if (game_status == -1){
        printf("It's a draw! Well played both!\n");
    }
    
    return 0;
}


void welcome(void) {
    printf("Here is the board layout:\n\n");
    printf(" %c  | %c | %c \n", map[0], map[1], map[2]);
    printf("-----------\n");
    printf(" %c  | %c | %c \n", map[3], map[4], map[5]);
    printf("-----------\n");
    printf(" %c  | %c  | %c \n", map[6], map[7], map[8]);
}

int pick_position(int player) {
    int validchoice = 1;

    do {
        printf("\nPick a position (1-9): ");

        if(scanf("%d", &choice) != 1){
            printf("Invalid input! Please enter a number between 1 and 9.\n");
            while(getchar() != '\n'); // Clear invalid input
            validchoice = 0;
        } else if (choice < 1 || choice > 9) {
            printf("Invalid choice! Please pick a position between 1 and 9.\n");
            validchoice = 0;
        } else if (map[choice - 1] == 'X' || map[choice - 1] == 'O') {
            printf("Position already taken! Please pick another position.\n");
            validchoice = 0;
        }
    printf("You picked position %d.\n", choice);
} while (validchoice == 0);
    return choice;
}

int check_win(void){
    //All possibile win conditions
    if (map[0] == map[1] && map[1] == map[2]){
        return 1;
    } else if (map[3] == map[4] && map[4] == map[5]){
        return 1;
    } else if (map[6] == map[7] && map[7] == map[8]){
        return 1;
    } else if (map[0] == map[3] && map[3] == map[6]){
        return 1;
    } else if (map[1] == map[4] && map[4] == map[7]){
        return 1;
    } else if (map[2] == map[5] && map[5] == map[8]){
        return 1;
    } else if (map[0] == map[4] && map[4] == map[8]){
        return 1;
    } else if (map[2] == map[4] && map[4] == map[6]){
        return 1;
    }
    int draw = 0;
    for (int i = 0; i < MAP_SIZE; i++){
        if (map[i] == 'X' || map[i] == 'O'){
            draw++;
        }
    }
    if (draw == MAP_SIZE){
        return -1;
    }

    return 0;
}