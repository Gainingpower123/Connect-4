#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define MAX_SIZE 10

/*	for (int r = -1 ; r <= size; r++){
		for(int c = -1; c <= size; c++){
			if ( (r == -1 || r == size )  && (c == -1 || c == size || c == 0) ) {
				for (int spc = 0; spc < size; spc++) {
				     printf("%c", sp_char);
				}
			}
			if ( (r != -1 || r != size )  && (c == -1 || c == size) ) {
				printf("%c", sp_char); 
			}else if (c == 0) {
				 printf("%d", board[r][c]);
			} 
			else{ 
				printf(" %d", board[r][c]);
			}
		}
		printf("\n");	
	}
}
*/

void PrintGrid(int board[MAX_SIZE][MAX_SIZE], int size){
//This will display the board up to the row and column required.
    char sp_char = '#';
	for (int r = -1 ; r <= size; r++){
		for(int c = -1; c <= size  ; c++){
			if ( (r == -1 || r == size ) && (c == size) ) {
				for (int i = 1; i < size ; i++){
						printf("%c", sp_char);
				}
			} 
			if (r == -1 || r == size || c == -1 || c == size) {
				printf("%c", sp_char); 
			}else if (c == 0) {
				 printf("%d", board[r][c]);
			} 
			else{ 
				printf(" %d", board[r][c]);
			}
		}
		printf("\n");	
	}
}
int main(void){	
	int board[MAX_SIZE][MAX_SIZE] = {{1,2,3,1},{4,5,6},{7,8,9,5},{1,3,2}};
	int size = 9;
	PrintGrid(board, size);
	return 1;
}