#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#define MAX_SIZE 10


//This will print the grid and the board
void PrintGrid(int board[MAX_SIZE][MAX_SIZE], int size) {

//This will display the board up to the row and column required.
	for (int r = -1; r < size+1; r++) {
		int count = 0;
		char sp_char = '#';
		for(int c = -1; c < size+1; c++) {
// Special case and if statement so doesn't impact the other if statements
			if (c == size && (r == -1 || r == size)) {
				for(int i = 0; i < size-1; i++) {
					printf("%c", '#');
				}
			}

			if (r == -1 || r == size || c == -1 || c == size) {
				printf("%c", sp_char);
			} else if(c == 0) {
				printf("%d", board[r][c]);
			} else { //remember otherwise do as usual - logically purpose of if loop
				printf(" %d", board[r][c]);
//printf("ROW: %d COLUMN: %d", r, c);
			}
			count++;
		}
		printf("\n");
	}
}

//This will initialise the board
void InitialiseBoard(int board[MAX_SIZE][MAX_SIZE], int size, char *initialise) {
//whatever is inside this pointer is the address that contains the values array
	/*board is preallocated with 0s now with the XOXOs we want to replace it using
	the same technique as in PrintGrid where the board was modified but we don't
	print the board but rather give the values that we want to replace the 0 with.
	*/
	/* So 3 cases - when NULL replace the board with 0, when X replace the board with 1
	when O replace the board i and jth element with 2. So we need to loop through.*/
	int track = 0;
//Looping through the 2D array or 1D array board.
	for(int i = 0; i < size; i++) { // as want to limit the board size given by user
		for(int j = 0; j < size; j++) {
			if (initialise != 0) { // automatically points to first index position
				if(initialise[track] == 'X') {
					board[i][j] = 1;
				} else if(initialise[track] == 'O') {
					board[i][j] = 2;
				}
			}
			track++;
		}
	}
}

//This will function will calculate tokens four in a row
int FourInARow(int board[MAX_SIZE][MAX_SIZE], int size, int row, int col) {

//can't make a count otherwise won't work for the case of null remember.
//remember that you won't be able get four in a row unless we have 4 as the board size.
//we want to move from the board's input row and column
//CHECK SIZE OF board when iterating and see if it has any impact. ---
	int h_count = 0; // as the count is initially 1 as itself only.
	int v_count = 0;
	int d_count = 0;

	int searchValue = board[row][col];

//Since, constant to measure against it has to be a 1 or 2, if not we don't even need to go into the loop.
	if (searchValue == 1 || searchValue == 2) { // only when 1 or 2


// Horizontal Match Logic
		int fmatch = 1;
		int bmatch = 1;
		int count=0;

		for(int k = 0; k < 4; k++) {
			if (col+k < size && board[row][col+k] == searchValue && fmatch==1) {
				count++;
			}
			else {
				fmatch = 0;
			}
			if (col-k >=0 && board[row][col-k] == searchValue && bmatch==1) {
				count++;
			}
			else {
				bmatch =0;
			}
		}
		if (count >= 5) {
			return "Horizontal Matched";
		}

// Vertical Match Logic
		fmatch = 1;
		bmatch = 1;
		count=0;

		for(int k = 0; k < 4; k++) {
			if (row+k < size && board[row+k][col] == searchValue && fmatch==1) {
				count++;
			}
			else {
				fmatch =0;
			}

			if (row-k >=0 && board[row-k][col] == searchValue && bmatch==1) {
				count++;
			}
			else {
				bmatch =0;
			}
		}

		if (count >= 5) {
			return "Vertical Matched";
		}

//  Left Diagonal Match Logic
		fmatch = 1;
		bmatch = 1;
		count=0;

		for(int k = 0; k < 4; k++) {
			if (row+k < size && col+k < size && board[row+k][col+k] == searchValue && fmatch==1) {
				count++;
			}
			else {
				fmatch =0;
			}

			if (row-k >=0 && col-k >=0 && board[row-k][col-k] == searchValue && bmatch==1) {
				count++;
			}
			else {
				bmatch =0;
			}
//printf(" k:%d, i: %d , j: %d , count: %d", k, row+k, col+k,count  );
		}



		if (count >= 5) {
			return "Left Diagonal Matched";
		}


//  Right Diagonal Match Logic
		fmatch = 1;
		bmatch = 1;
		count=0;

		for(int k = 0; k < 4; k++) {
			if (row-k >= 0 && col+k < size && board[row-k][col+k] == searchValue && fmatch==1) {
				count++;
			}
			else {
				fmatch =0;
			}

			if (row+k < size && col-k >=0 && board[row+k][col-k] == searchValue && bmatch==1) {
				count++;
			}
			else {
				bmatch =0;
			}
//printf(" k:%d, i: %d , j: %d , count: %d", k, row+k, col+k,count  );
		}



		if (count >= 5) {
			return "Right Diagonal Matched";
		}
		else  {
			return "Not Matched";
		}


		return result;
	} else {
		return result;
	}
	return result; // after looping it doesn't find the four in a row in the if statement it will return 0 as usual.
}

int main(void) {
// char *values = {"OOOOOXXOXXOXXXXOOXXXXXXXX"}; //5*5
//char *values = {"OXOOXO XOXXOX OXXOOX XOOOXO XXOXXO OXOXXO"}; //6*6
    int size = 4;
    char *values = {"XOXOXOOOXOXXO"};
    int row = 0;
    int col = 3;

	int board[MAX_SIZE][MAX_SIZE] = {0};
	InitialiseBoard(board, size, values);
	PrintGrid(board, size);
	printf("Result of %d matching in a row = %s\n",board[row][col], FourInARow(board, size, row, col));
	return 1;
}