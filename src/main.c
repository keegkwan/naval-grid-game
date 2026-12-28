#include "BattleShip.h"

int main() {
    char playerBoard[GRID_SIZE][GRID_SIZE];
    char computerBoard[GRID_SIZE][GRID_SIZE];
    Stats playerStats, computerStats;
    int menuChoice, row, col;
    bool game_over = false;

    srand(time(0)); 
    
    init_board(playerBoard);
    init_board(computerBoard);
    init_stats(&playerStats);
    init_stats(&computerStats);

    // Open log file
    FILE* log_file = fopen("battleship.log", "w");
    if (!log_file) {
        printf("Error opening log file.\n");
        return 1;
    }

    // Display menu and ship placement
    printf("***** Welcome to Battleship! *****\n");
    display_menu();
    printf("Enter your choice (1 or 2): ");
    if (scanf("%d", &menuChoice) != 1) return 1;

    while (menuChoice != 1 && menuChoice != 2) {
        printf("Enter 1 or 2: ");
        if (scanf("%d", &menuChoice) != 1) return 1;
    }
    if (menuChoice == 1) {
        printf("You chose to manually place ships.\n");
        getShipPlacement(playerBoard, 5, 'c');  // Carrier
        getShipPlacement(playerBoard, 4, 'b');  // Battleship
        getShipPlacement(playerBoard, 3, 'r');  // Cruiser
        getShipPlacement(playerBoard, 3, 's');  // Submarine
        getShipPlacement(playerBoard, 2, 'd');  // Destroyer
    }
    else if (menuChoice == 2) {
        printf("You chose to let the program randomly place ships.\n");
        random_place_ships(playerBoard); // Place ships randomly for the player
    }

    // Random ship placement for the computer
    random_place_ships(computerBoard);

    // Display Player 1's Board
    printf("\nPlayer1's Board (Ships Visible):\n");
    print_board(playerBoard, true);

    // Display Player 2's Board 
    printf("\nPlayer2's Board (Ships Hidden):\n");
    print_board(computerBoard, false);



    // Gameplay loop
    while (!game_over) {
        // Player's turn
        printf("Your turn! Enter target (row col): ");
        if (scanf("%d %d", &row, &col) != 2) break;
        shoot(computerBoard, row, col, &playerStats, log_file, "Player 1");

        // Display boards after Player's turn
        printf("\nPlayer1's Board (Ships Visible):\n");
        print_board(playerBoard, true);
        printf("\nPlayer2's Board (Ships Hidden):\n");
        print_board(computerBoard, false);

        // Check win condition
        if (playerStats.total_hits == 17) {
            fprintf(log_file, "Player 1 sinks all ships! Player 1 wins!\n");
            printf("You win!\n");
            game_over = true;
            break;
        }

        // Computer's turn
        do {
            row = rand() % GRID_SIZE;
            col = rand() % GRID_SIZE;
        } while (playerBoard[row][col] == '*' || playerBoard[row][col] == 'm');
        shoot(playerBoard, row, col, &computerStats, log_file, "Player 2");

        // Display boards after Computer's turn
        printf("\nPlayer1's Board (Ships Visible):\n");
        print_board(playerBoard, true);
        printf("\nPlayer2's Board (Ships Hidden):\n");
        print_board(computerBoard, false);

        // Check win condition
        if (computerStats.total_hits == 17) {
            fprintf(log_file, "Player 2 sinks all ships! Player 2 wins!\n");
            printf("Computer wins!\n");
            game_over = true;
            break;
        }
    }


    // Print final statistics
    print_statistics(playerStats, computerStats, log_file);

    // Close log file
    fclose(log_file);
    return 0;
}
