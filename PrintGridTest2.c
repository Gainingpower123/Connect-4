#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define MAX_SIZE 10

//Include comments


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

	//Looping through the 2D array or 1D array board.
    int k = 0;
	for(int i = 0; i < size; i++){
		for(int j = 0; j < size; j++){
			//Only when not null it avoids cases of skipping
			if (initialise != 0){
				if(initialise[k] == 'X'){
					board[i][j] = 1;
				}else if(initialise[k] == 'O'){
					board[i][j] = 2;
				}		
			}
            k++;
		}
        
	}

}

int main(void){
	int board[MAX_SIZE][MAX_SIZE] = {0};
	int size = 1;
	char *values = {"XOOOOXXO"};
	InitialiseBoard(board, size, values);

	PrintGrid(board, size);
	return 1;
}