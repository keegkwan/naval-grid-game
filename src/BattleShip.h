#ifndef BATTLESHIP_H
#define BATTLESHIP_H

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define GRID_SIZE 10

typedef struct {
    int total_hits;
    int total_misses;
    int total_shots;
} Stats;

// Function Declarations
void clear_screen();
void display_menu();
void init_board(char board[GRID_SIZE][GRID_SIZE]);
void print_board(char board[GRID_SIZE][GRID_SIZE], bool is_player_board);
bool placeShip(char board[GRID_SIZE][GRID_SIZE], int row, int col, int length, char orientation, char symbol);
void getShipPlacement(char board[GRID_SIZE][GRID_SIZE], int length, char symbol);
void random_place_ships(char board[GRID_SIZE][GRID_SIZE]);
void shoot(char board[GRID_SIZE][GRID_SIZE], int row, int col, Stats* stats, FILE* log_file, const char* player_name);
void init_stats(Stats* stats);
void print_statistics(Stats player_stats, Stats computer_stats, FILE* log_file);

#endif
