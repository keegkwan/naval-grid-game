#include "BattleShip.h"

/*
Function name:Display Menu
Date Created: 11/10/24
Description: Displays menu for player
Inputs: none
Outputs:printed menu
*/

void display_menu() {
    printf("Please select from the following menu:\n");
    printf("1. Enter positions of ships manually.\n");
    printf("2. Allow the program to randomly select positions of ships.\n");
}


/*
Function name:init board
Date Created: 11/10/24
Description: initializes the empty board
Inputs: 2d board array
Outputs: board changed
*/
void init_board(char board[GRID_SIZE][GRID_SIZE]) {
    // Initialize the board with empty cells
    for (int row = 0; row < GRID_SIZE; row++) {
        for (int col = 0; col < GRID_SIZE; col++) {
            board[row][col] = '-';
        }
    }
}



/*
Function name: print board
Date Created: 11/10/24
Description: prints the board shows hits and misses
Inputs: board array, and whether its the playerboard
Outputs:board printed to console
*/
void print_board(char board[GRID_SIZE][GRID_SIZE], bool is_player_board) {
    // Print the column headers (0 to GRID_SIZE - 1)
    printf("  ");
    for (int col = 0; col < GRID_SIZE; col++) {
        printf("%d ", col);
    }
    printf("\n");

    // Print each row with the row index (0 to GRID_SIZE - 1)
    for (int row = 0; row < GRID_SIZE; row++) {
        printf("%d ", row);
        for (int col = 0; col < GRID_SIZE; col++) {
            if (is_player_board) {
                // Show ships for Player 1
                printf("%c ", board[row][col]);
            }
            else {
                // Hide ships for Player 2 (show only hits and misses)
                if (board[row][col] == 'm' || board[row][col] == '*') {
                    printf("%c ", board[row][col]); // Show hits and misses
                }
                else {
                    printf("- "); // Hide ship parts with '-'
                }
            }
        }
        printf("\n");
    }
}


/*
Function name: place ship
Date Created: 11/10/24
Description:places  a ship 
Inputs: board, row, colomn, length, orientation, symbol
Outputs: board with ship placed
*/
bool placeShip(char board[GRID_SIZE][GRID_SIZE], int row, int col, int length, char orientation, char symbol) {
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE || length <= 0) return false;
    if (orientation != 'H' && orientation != 'h' && orientation != 'V' && orientation != 'v') return false;
    //printf("Placing ship %c at %d,%d with length %d, orientation %c\n", symbol, row, col, length, orientation);
    if (orientation == 'H' || orientation == 'h') { // Horizontal
        if (col + length > GRID_SIZE) return false;
        for (int i = 0; i < length; i++) {
            if (board[row][col + i] != '-') return false;
        }
        for (int i = 0; i < length; i++) {
            board[row][col + i] = symbol;
        }
    }
    else if (orientation == 'V' || orientation == 'v') { // Vertical
        if (row + length > GRID_SIZE) return false;
        for (int i = 0; i < length; i++) {
            if (board[row + i][col] != '-') return false;
        }
        for (int i = 0; i < length; i++) {
            board[row + i][col] = symbol;
        }
    }
    return true;
}


/*
Function name: get ship placement
Date Created: 11/10/24
Description:prompts user for ship placement and places ship
Inputs: board, length of ship, symbol
Outputs: the ship placement
*/
void getShipPlacement(char board[GRID_SIZE][GRID_SIZE], int length, char symbol) {
    int row, col;
    char orientation;
    printf("Please enter the coordinates to place the ship of length %d (example: row col orientation(H/V)):\n", length);
    scanf("%d %d %c", &row, &col, &orientation);
    while (!placeShip(board, row, col, length, orientation, symbol)) {
        printf("Invalid placement. Please try again.\n");
        scanf("%d %d %c", &row, &col, &orientation);
    }
}


/*
Function name:random place ships
Date Created: 11/10/24
Description:randomely places ships
Inputs: board
Outputs:board with ships randomly placed
*/
void random_place_ships(char board[GRID_SIZE][GRID_SIZE]) {
    char ships[] = { 'c', 'b', 'r', 's', 'd' };  // Ship symbols
    int lengths[] = { 5, 4, 3, 3, 2 };  // Ship lengths

    for (int i = 0; i < 5; i++) {
        int row, col;
        char orientation;
        bool placed = false;
        while (!placed) {
            row = rand() % GRID_SIZE;
            col = rand() % GRID_SIZE;
            orientation = rand() % 2 == 0 ? 'H' : 'V'; // Randomly choose horizontal or vertical
            placed = placeShip(board, row, col, lengths[i], orientation, ships[i]);
        }
    }
}



/*
Function name: shoot
Date Created: 11/10/24
Description: shoots at the oponents board and logs whether it hits or misses
Inputs: board, row, column, stats, log file, and player
Outputs: board with shot and updated stats
*/
void shoot(char board[GRID_SIZE][GRID_SIZE], int row, int col, Stats* stats, FILE* log_file, const char* player_name) {
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE) {
        printf("Invalid coordinates.\n");
        return;
    }
    if (board[row][col] == 'm' || board[row][col] == '*') {
        printf("Already targeted.\n");
        return;
    }
    stats->total_shots++;

    if (board[row][col] != '-' && board[row][col] != 'm' && board[row][col] != '*') {
        fprintf(log_file, "%s fires at (%d, %d): HIT\n", player_name, row, col);
        printf("%s hits at (%d, %d)!\n", player_name, row, col);
        board[row][col] = '*'; // Mark hit
        stats->total_hits++;
    }
    else {
        fprintf(log_file, "%s fires at (%d, %d): MISS\n", player_name, row, col);
        printf("%s misses at (%d, %d).\n", player_name, row, col);
        board[row][col] = 'm'; // Mark miss
        stats->total_misses++;
    }
}


/*
Function name: init stats
Date Created: 11/10/24
Description: initializes stats
Inputs:stats
Outputs: hits, misses, total
*/
void init_stats(Stats* stats) {
    stats->total_hits = 0;
    stats->total_misses = 0;
    stats->total_shots = 0;
}



/*
Function name: print stats
Date Created: 11/10/24
Description:prints out the stats to the log for the player
Inputs: player and computer stats, log file
Outputs: outputs into the log file the stats
*/

void print_statistics(Stats player_stats, Stats computer_stats, FILE* log_file) {
    fprintf(log_file, "\n--- Final Statistics ---\n");
    fprintf(log_file, "Player 1 (You): Hits: %d, Misses: %d, Shots: %d, Accuracy: %.2f%%\n",
        player_stats.total_hits, player_stats.total_misses, player_stats.total_shots,
        player_stats.total_shots ? (player_stats.total_hits / (float)player_stats.total_shots) * 100 : 0.0);
    fprintf(log_file, "Player 2 (Computer): Hits: %d, Misses: %d, Shots: %d, Accuracy: %.2f%%\n",
        computer_stats.total_hits, computer_stats.total_misses, computer_stats.total_shots,
        computer_stats.total_shots ? (computer_stats.total_hits / (float)computer_stats.total_shots) * 100 : 0.0);
}

