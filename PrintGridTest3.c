#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#define MAX_SIZE 10

//Include comments
// This code is forr DiagonalMatch
/*
int DiagonalMatch(int board[MAX_SIZE][MAX_SIZE], int size, int row, int col) {
        int diff = -(size - 1);
        for(int d = diff; d <= (size - 1); d++){
            for (int drow = 0; drow < size; drow++){   
                 int dcol = drow - diff;       
                 printf("You are before diagnal code, d : %d, board[drow][dcol] : %d,  \n", d, board[drow][dcol]);
		        if ( (board[drow][dcol] == current) ){// have to find a case for diagonal
                    d_count++;                
                    printf("You are inside diagnal code, drow : %d, dcol: %d d_count : %d \n", drow, dcol, d_count);
		            if(d_count == 4){                    
				      return result = current;
			        }
                }
            }
        }
}

*/
//This will print the grid and the board
void PrintGrid(int board[MAX_SIZE][MAX_SIZE], int size){

	//This will display the board up to the row and column required.
	for (int r = -1; r < size+1; r++){
		int count = 0;
		char sp_char = '#';
		for(int c = -1; c < size+1; c++){
			// Special case and if statement so doesn't impact the other if statements
			if (c == size && (r == -1 || r == size)){ 
				for(int i = 0; i < size-1; i++){
					printf("%c", '#');
				}
			}

			if (r == -1 || r == size || c == -1 || c == size) {
				printf("%c", sp_char);
			}else if(c == 0){
				printf("%d", board[r][c]);
			}else{ //remember otherwise do as usual - logically purpose of if loop
				printf(" %d", board[r][c]);
				//printf("ROW: %d COLUMN: %d", r, c);
			}
			count++;
		}
		printf("\n");	
	}
}

//This will initialise the board
void InitialiseBoard(int board[MAX_SIZE][MAX_SIZE], int size, char *initialise){
	//whatever is inside this pointer is the address that contains the values array
	/*board is preallocated with 0s now with the XOXOs we want to replace it using
	the same technique as in PrintGrid where the board was modified but we don't
	print the board but rather give the values that we want to replace the 0 with.
	*/
	/* So 3 cases - when NULL replace the board with 0, when X replace the board with 1
	when O replace the board i and jth element with 2. So we need to loop through.*/
	int track = 0;
	//Looping through the 2D array or 1D array board.
	for(int i = 0; i < size; i++){ // as want to limit the board size given by user
		for(int j = 0; j < size; j++){
			if (initialise != 0){// automatically points to first index position
				if(initialise[track] == 'X'){
					board[i][j] = 1;
				}else if(initialise[track] == 'O'){
					board[i][j] = 2;
				}		
			}
			track++;
		}
	}
}

//This will function will calculate tokens four in a row
int FourInARow(int board[MAX_SIZE][MAX_SIZE], int size, int row, int col){
	int result = 0;
	//can't make a count otherwise won't work for the case of null remember.
	//remember that you won't be able get four in a row unless we have 4 as the board size.
	//we want to move from the board's input row and column
	//CHECK SIZE OF board when iterating and see if it has any impact. ---
	int h_count = 0; // as the count is initially 1 as itself only.
	int v_count = 0;
	int d_count = 0;
	//Since, constant to measure against it has to be a 1 or 2, if not we don't even need to go into the loop.
	if (board[row][col] == 1 || board [row][col] == 2){ // only when 1 or 2
		int current = board[row][col];
        for(int d = 0; d <= size; d++){          
            printf("You are before diagnal code, d : %d, board[d][d-1] : %d, board[d+1][d] : %d  \n", d, board[d][d-1], board[d+1][d]);
		    if ( (board[d][d] == board[d+1][d+1]) && (board[d][d] == current) ){// have to find a case for diagonal
                 d_count++;                
                printf("You are inside diagnal code, row : %d, col: %d d_count : %d \n", d, d, d_count);
		        if(d_count == 4){                    
				   return result = current;
			    }
            }
        }
		for(int i = 0; i < size; i++){
			for(int j = 0; j < size; j++){
				if(i == row && board[i][j] == current){
					h_count++;
					if(h_count == 4){
						return result = current; // returning whatever we measured against
					}
				}else if(j == col && board[i][j] == current){// as restartin will be in same column 0.
					v_count++;
					if(v_count == 4){
						return result = current;
					} 
				}
			}	
		}	
	}else{
		return result;
	}
	return result; // after looping it doesn't find the four in a row in the if statement it will return 0 as usual.
}

int main(void){
	
	/*int board[MAX_SIZE][MAX_SIZE] = {0};
	int size = 1;
	char *values = {"XOXO"};
	InitialiseBoard(board, size, values);
	PrintGrid(board, size);*/
	int size = 5;
	char *values = {"XOOOOXXOXXOXXXXOOXXXXXXXX"};
	int row = 3;
	int col = 3;


	int board[MAX_SIZE][MAX_SIZE] = {0};
	InitialiseBoard(board, size, values);
	PrintGrid(board, size);
	printf("Result = %d\n", FourInARow(board, size, row, col));
	return 1;
}