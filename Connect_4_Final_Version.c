#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#define MAX_SIZE 10

//Include comments
//four pos - recheck for counter

/* This function is called fourPos which will overall search for the size given by the user
 and find if there are four in a row and if there are then it will output the index position of the first four in a row and
if there aren't any four in a row it will return -1 */
int FourPos(int values[], int length){
	int count = 0; // each entity count starts of at 0. 	
	//Comparing the temporary value which updates and gets compared with the value in the previous index position in each iteration.
	for(int i=1; i<length; i++){
		int temp = values[i];
		if (values [i-1] == temp){
			count = count + 1;
			if (count == 3){ // whenever three times as compared to before
			// This returns the index as it takes the length and counter and relative to it returns the first index position.
				int index = i - 3;
				return index;
			}			
		} else{ 
		//resetting the count to 0 as it doesn't repeat itself in the array.
			count = 0;
		}
		
	}
	return -1;
}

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
	int arr_len;



	if(initialise == NULL){ // checks whether it is a null or not then gives the arr_length
		arr_len = 0;
	}else{
		arr_len = strlen(initialise);
	}
	
	//Looping through the 2D array or 1D array board.
	for(int i = 0; i < size; i++){ // as want to limit the board size given by user
		for(int j = 0; j < size; j++){
			if (initialise != 0 && track < arr_len){// automatically points to first index position
				if(initialise[track] == 'X'){
					board[i][j] = 1;
				}else if(initialise[track] == 'O'){
					board[i][j] = 2;
				}else{
					board[i][j] = 0;
				}	
			}else{ //from the point of initialisation is not NULL but the board contains other elements rest will
				// be marked as 0.
				board[i][j] = 0; // resetting everything in board to 0s
			}
			track++;
		}
	}
}

//This will function will calculate tokens four in a row -recheck
int FourInARow(int board[MAX_SIZE][MAX_SIZE], int size, int row, int col) {
	//can't make a count otherwise won't work for the case of null remember.
	//remember that you won't be able get four in a row unless we have 4 as the board size.
	//we want to move from the board's input row and column
	//CHECK SIZE OF board when iterating and see if it has any impact.
	int result  = 0;
	int searchValue = board[row][col];//storing it in the search value

	//Since, constant to measure against it has to be a 1 or 2, if not we don't even need to go into the loop.
	if (searchValue == 1 || searchValue == 2) { // only when 1 or 2
		// Horizontal Match Logic 
		//starts counter at 1
		int fmatch = 1; //forward logic 
		int bmatch = 1; //backward logic
		int match_count = 0;

		for(int j = 0; j < 4; j++) {//j is just there to iterate and the iteration limitation is 4 so looking 4 away from the token on either side
			if (col+j < size && board[row][col+j] == searchValue && fmatch==1) {
				match_count++;//increasing the counter
			}
			else {
				fmatch = 0;//as soon it fails it no longer needs to look in that direction the fmatch is a checker.
			}

			if (col-j >=0 && board[row][col-j] == searchValue && bmatch==1) {
				match_count++;//increasing the counter
			}
			else {
				bmatch =0;//backwards match is a checker
			}
		}

	// we are considering matching should be minimum 5 because as part of the forward match and backward match the matching count will get increamented twice.
		if (match_count >= 5) {
			return result = searchValue;
		}
		// Vertical Match Logic
		fmatch = 1;
		bmatch = 1;
		match_count = 0;
		for(int j = 0; j < 4; j++) {//j is just there to iterate and the iteration limitation is 4 so looking 4 away from the token on either side
			if (row+j < size && board[row+j][col] == searchValue && fmatch==1) {
				match_count++;
			}
			else {
				fmatch =0;
			}

			if (row-j >=0 && board[row-j][col] == searchValue && bmatch==1) {
				match_count++;
			}
			else {
				bmatch =0;
			}
		}

		if (match_count >= 5) {
			return result = searchValue;
		}


	//  Left Diagonal Match Logic
		fmatch = 1;
		bmatch = 1;
		match_count=0;

		for(int j = 0; j < 4; j++) {//j is just there to iterate and the iteration limitation is 4 so looking 4 away from the token on either side
			if (row+j < size && col+j < size && board[row+j][col+j] == searchValue && fmatch==1) {
				match_count++;
			}
			else {
				fmatch =0;
			}

			if (row-j >=0 && col-j >=0 && board[row-j][col-j] == searchValue && bmatch==1) {
				match_count++;
			}
			else {
				bmatch =0;
			}
		}
		
		if (match_count >= 5){
			return result = searchValue;
		}

		//Right Diagonal Match Logic
		fmatch = 1;
		bmatch = 1;
		match_count=0;

		for(int j = 0; j < 4; j++) {//j is just there to iterate and the iteration limitation is 4 so looking 4 away from the token on either side
			if (row-j >= 0 && col+j < size && board[row-j][col+j] == searchValue && fmatch==1) {
				match_count++;
			}
			else {
				fmatch =0;
			}

			if (row+j < size && col-j >=0 && board[row+j][col-j] == searchValue && bmatch==1) {
				match_count++;
			}
			else {
				bmatch =0;
			}
		}

		if (match_count >= 5) { // we are returning it when it is 5 as 
			return result = searchValue;
		}
		else  {
			return result ;
		}
		return result;
	} else {
		return result;
	}
	return result; // after looping it doesn't find the four in a row in the if statement it will return 0 as usual.
}



//This function will calculate where to insert the token - recheck
void PopIn(int board[MAX_SIZE][MAX_SIZE], int size, char side, int move, int player){
	// anything other than the characters it does nothing
	//checking whether the PopIn token is
	if(side == 'L'){
	//read by i as row from left to right and j is used to see if there are any numbers
		if(move>= 0 && move < size){
			for(int i = 0; i<size; i++){
				for(int j = 0; j<size; j++){
					if ((i == move && board[i][j] != 0)){ // read all 0s
						board[i][j-1] = player; // one index before		
						return;
					}else if(i == move && j == size - 1){
						board[i][j] = player; // inserting in the last // careful double equal
						return;
					}
				}
			}
		}
	}else if(side == 'R'){ // two main buggy
			//read by i as rows from right to left
		if(move>= 0 && move < size){
			for(int i=0; i<size; i++){
				for(int j=0; j<size; j++){
					if ((i == move && board[i][size - 1 - j] != 0)){ // reading reverse // first reads this condition
						board[i][size - 1 - j + 1] = player; // one index after	- recheck these conditions
						return; // for it not replace all the values	
					}else if (i == move  && size - 1 - j == 0 ){ // this is another condition- check this
						board[i][size -1 -j] = player; // inserting in first column - as this is where it is 0
						return;
					}
				}
			}
		}
	}else if(side == 'T'){
		//read by j as columns from left to right if there are nothing in the top
		if(move>= 0 && move < size){
			for(int i=0; i<size; i++){
				for(int j=0; j<size; j++){
					if ((j == move && board[i][j] != 0)){ // read the last
						 // reading reverse
						board[i-1][j] = player; // one row before where it is first not 0	
						return;
					}else if(j ==  move && i == size - 1){
						board[i][j] = player;  // inserting in bottom row
						return;
					}
				}
			}
		}
	}else if(side == 'B'){ // two main buggy
		//read by j as columns from left to right but nothing in the bottom last row.
		if(move>= 0 && move < size){
			for(int i=0; i<size; i++){
				for(int j=0; j<size; j++){
					if ((j == move && board[size-1-i][j] != 0)){ // reading reverse
						board[size-1-i+1][j] = player; // one row before	
						return;	
					}else if(j == move && size - 1 - i == 0){
						board[size -1 -i][j] = player; // inserting in first row - could break hence not i but whatever reading is 0
						return;
					}
				}
			}
		}
	}else{
			//doesn't do anything and keep it the same.
	}

}

// also recheck if replacing or checking
//This function will caclulate pop out
void PopOut(int board[MAX_SIZE][MAX_SIZE], int size, char side, int move, int player){
	if(side == 'L'){
		if(move >= 0 && move < size){
			for(int i = 0; i<size; i++){
				for(int j = 0; j<size; j++){// when 0s how
					if(board[move][0] == player){// recheck if i and j or already capturing all the row and the positions related to it and only accepts first column as outter edge and the specified input move so only looks at that position
						//remove that piece and put all previous to next using temperory consider 1D array
						// so iterate inside - can have another for loop which is square we also know the constant is the row
						for(int k = 0; k < size-1; k++){ // case where size -1
							//int temp = board[move][k+1];//storing before
							if(board[move][k+1] != 0){//whenever not 0, so if full row with 0s then skips but if any in between 0 then breaks.
								board[move][k] = board[move][k+1]; // so that we don't swap with new one
							}else{
								board[move][k] = 0;//
								return;
							}
						}
						board[move][size-1] = 0; // to reassign the final column as 0;
						return;
					}
				}
			}
		}

	}else if(side == 'R'){
		if(move >=0 && move <size){
			for(int i = 0; i<size; i++){
				for(int j = 0; j<size; j++){// when 0s how
					if(board[move][size-1] == player){//because it has to iterate but only accepts those two boolean and outerpart as specified input row and the size - 1 as final column
						for(int k = size - 1; k > 0; k--){
							//separate case for 0
							// ask if temporary required
							if(board[move][k-1] != 0){
								board[move][k] = board[move][k-1]; // so that we don't swap with new one 
							}else{
								board[move][k] = 0;
								return;
							}

						}
						board[move][0] = 0; // to reassign the first column as 0; 
						return;
					}
				}
			}
		}
	}else if(side == 'T'){
		if(move >=0 && move <size){
			for(int i = 0; i<size; i++){
				for(int j = 0; j<size; j++){// when 0s how
					if(board[0][move] == player){// as first row is fixed as brief specified outeredge
						for(int k = 0; k < size-1; k++){//as final row will be reassigned separately
							if(board[k+1][move] != 0){
								board[k][move] = board[k+1][move];
							}else{// when recording 0 in between then replace it
								board[k][move] = 0;
								return; //so break out as you won't replace the bottom
							}
							
						}
						board[size-1][move] = 0; // final row as 0
						return;//breaks out to not let itself repeat another iteration

					}
				}
			}
		}
	}else if(side == 'B'){
		if(move >=0 && move <size){
			for(int i = 0; i<size; i++){
				for(int j = 0; j<size; j++){// when 0s how
					if(board[size-1][move] == player){//as looking at bottom row
						for(int k = size-1; k > 0; k--){// as has to read from downwards from size-1
							if(board[k-1][move] != 0){
								board[k][move] = board [k-1][move]; // as one index before
							}else{
								board[k][move] = 0; //
								return; // breaks out as doesn't replace the top
							}
						}
						board[0][move] = 0; // as at the first row it will be assigned separately -being reassigned here
						return;
					}
				}
			}
		}
	}
}


//This function will calculate the make move
void MakeMove(int board[MAX_SIZE][MAX_SIZE], int size, char side, int move, int player){
	// what two cases how does it know when to execute pop in or pop out
	// if outeredges aren't 0s then you have to do the PopOut validity
	// if outeredges are 0s then you have to do the PopIn validity

	if(move>=0 && move< size){// This first checks the validity of the move if not then keep same
		//if pop in is executed then pop out can't be executed otherwise it could reverse the effect think of popping in a token at the edge and then popping it out again
		if(side == 'L'){
			for(int i = 0; i < size; i++){
				for(int j = 0; j < size; j++){// loops through till i contains a value which is the same as the move
					// need to check for player validity - since code runner might not.
					//if(board[move][0] == player){} - can't work as case where player token - this is unique to pop out only
					if(board[move][0] != 0){//specified row and outedge only as the row varies as based on user input since this part has outeredge as not O execute PopOut function otherwise execute PopIn function.
						PopOut(board, size, side, move, player);
						return;
					}else{
						PopIn(board, size, side, move, player);
						return;
					}
				}
			}
		}else if(side == 'R'){
			for(int i = 0; i < size; i++){
				for(int j = 0; j < size; j++){
					if(board[move][size-1] != 0){ //what row is specified by the user
						PopOut(board, size, side, move, player);
						return;
					}else{
						PopIn(board, size, side, move, player);
						return;
					}
				}
			}			
		}else if(side  == 'T'){
			for(int i = 0; i < size; i++){
				for(int j = 0; j < size; j++){
					if(board[0][move] != 0){
						PopOut(board, size, side, move, player);
						return;
					}else{
						PopIn(board, size, side, move, player);
						return;

					}

				}
			}
		}else if(side == 'B'){
			for(int i = 0; i < size; i++){
				for(int j = 0; j < size; j++){
					if(board[size-1][move] != 0){
						PopOut(board, size, side, move, player);
						return;
					}else{
						PopIn(board, size, side, move, player);
						return;
					}
				}
			}
		}
	}
}


//This function will check whether the game is over or not
int CheckGameOver(int board[MAX_SIZE][MAX_SIZE], int size){
	int result = 0;
	int player_one_result = 0; // initially player_one_result is 0
	int player_two_result = 0; // initially player_two_result is 0
	for (int i = 0; i < size; i++){
		for (int j = 0; j < size; j++){
			//now as it loops through till the size now we have to check if there are four in a row
			// it dictates whether both of them won(draw), whether one of them won(result) or whether all of them won
			// so we have to send each index position of the two array and the players' token be the same as in the board[i][j] as we can't create a new one to the four in a row function so it can
			//check in all directions and tell whether it gets true or not for that position only.
			int result = FourInARow(board, size, i, j); // sending in the row and the column of the specific position and result being reassigned
			// from this result which is of 
			if(result == 1){
				//problem is that if any one of these results is true then it 
				//won't check for the second result - so we must have two variables to keep track of which player is winning
				//and which player isn't -----Key idea don't double initialise
				player_one_result = 1; // stores that player_one_result is 1 and is true that we detected four in a row for player 1's token. Think of boolean algebra but variables also.

			}else if(result == 2){
			 	player_two_result = 2; // stores that player_two_result is 2 and is true that we detected four in a row for player 2's token. Think of boolean algebra but variables also.
			}

		}
	}
	
	//once we exited through the for loop and we stored information in variables if player_one_result has turned to be true or not.
	//once looped through all indices and four in a row couldn't change any of the positions to 1 then return result as 0.
	if(player_one_result == 1 && player_two_result == 2){ // priority to check if both of them are true first after all iterations so that we can return 3 meaning draw
		result = 3;
		return result;
	}else if(player_one_result == 1){
		return player_one_result;
	}else if(player_two_result == 2){
		return player_two_result;
	}
	return result; // when nobody won then result 0 in the very end. -- recheck if this boolean and how computer reads approach like priority approach as above is good or correct.
}


//This function will print a nicely formatted version of the board
void PrintBoard(int board[MAX_SIZE][MAX_SIZE], int size){
	
	for(int row = -2; row < size + 2; row++){//i and j is just a number and we can manipulate it to centralise our board
		//such that it ranges differently so we can have our board in the middle with it ranging 0 and 1, the Xs and Os are given
		//
		for(int col = -3; col < size + 3; col++){ // as columns
			
			if((row == -1 || row == -2) && (col == size)){//separate formatting for the last column formats for size
				printf(" "); //have one extra space can have as individual as only formats top and bottom
			}
			
			if((row == size || row == size+1) && (col == size)){//separate formatting for the last column formats for size
				printf(" "); //have one extra space can have as individual as only formats top and bottom
			}

			// formatting for the top and don't want to execute the other ones as this one is on.
			if (row == -2 && (col >= 0 && col< size)){ // as these both depend on each other hence boolean and if and else if used and we print up to size so size-1 is last
				printf(" T");
			}else if (row == -2 && (col > -3 && col < size + 2)){// to not print double could put start AND end columns as not equal
				printf("-"); // for every new column it gives a gap
			}else if (row == -1 && (col >= 0 && col<size)){ // They all depend on each other
				printf(" %d", col); //printing out the column value
			}else if (row == -1 && (col > -3 && col < size + 2)){
				printf("-");
			}
			
			
			

			// formatting for the bottom.
			if (row == size+1 && (col >= 0 && col< size)){ // as these both depend on each other hence boolean and if and else if used and we print up to size so size-1 is last
				printf(" B");
			}else if (row == size+1 && (col > -3 && col < size + 2)){// to not print double
				printf("-"); // for every new column it gives a gap
			}else if (row == size && (col >= 0 && col<size)){ // They all depend on each other
				printf(" %d", col); //printing out the column value
			}else if (row == size && (col > -3 && col < size + 2)){ // as we don't want neither the last column or the first column to have this - or extra is produced
				printf("-"); // think of which is turning ON or OFF and also like patterns
			}
			
			
			
			//formatting for the left.
			if(col == -3 && (row >= 0 && row < size)){// as far left
				printf("L"); //no spaces or else doesn't align
			}else if(col == -2 && (row >= 0 && row < size)){ //
				printf("%d",row); 
			}
		
			//formatting for the right.
			if(col == size+1 && (row >= 0 && row < size)){// as far right
				printf(" %d",row); //creating space
			}else if(col == size+2 && (row >= 0 && row < size)){
				printf("R");
			}
			
			

			if((row>=0 && row<size) && (col>=0 && col < size)){ // classified range is as given here so we can manipulate it to fit the board's dimensions
				//board has 1s and 0s and as we loop through as usual and within the classified range
				
				if(board[row][col] == 1){ // as we can't replace the board which has numbers
					printf(" %c", 'X'); //This print out the X in each iteration.

				}else if(board[row][col] == 2){
					printf(" %c", 'O'); // This prints out what we inserted in each iteration.

				}else if(board[row][col] == 0){
					printf(" %c", '.'); // This centralises each part of the board. - removes extra space
				}
			}

		}
		//after every new row have to print new line logically to move to the next line
		printf("\n"); //causing to move to new line
	}
}


void GetMoveBot1(int board[MAX_SIZE][MAX_SIZE], int size, int player, char *side, int *move){
	//player value changes can be 1 or 2
	int rand_side;
	int rand_move;
	int checker; // This searches for the specific value

	player = board[0][0]; // statement to prevent compiler warning

	
	rand_side = rand() % 4; // the side is from 0 to 3 not 4 as modulo
	rand_move = rand() % size; // the move is from 0 to size-1 the last digit or box in the grid

	int temp = rand_move; // storing the move in a temporary array.
	int count = 0; // stores the rand_move or the counter.
	int org_board[MAX_SIZE][MAX_SIZE]; //initial board
	
	for (int i = 0; i< size; i++){
		for (int j = 0; j < size; j++){
			org_board[i][j] = board[i][j];
		}
	}


	if (rand_side == 0) { // treating if loops and else if loops like gates
		*side = 'T';
		checker = board[0][rand_move]; // as in the first row and now column and storing the value in checker
	} else if (rand_side == 1) {
		*side = 'B';
		checker = board[size-1][rand_move]; // as in the bottom row and now in the column that is selected by rand_move
	} else if (rand_side == 2) {
		*side = 'L';
		checker = board[rand_move][0]; // as has to be in the first column as the row is now selected to be inserted
	} else {
		*side = 'R';
		checker = board[rand_move][size-1]; // as it has to be the last column as the row is now selected to be inserted
	}

	
	//lose logic 
	MakeMove(org_board, size, *side , temp, player);

	if (checker != 0){ // either the opponents or my token we need to try again so it doesn't pop out
		*move = rand() % size;;
	}
	

	if ((CheckGameOver(org_board, size)) == player){ // same as player then execute that move and return out of it.
		// then reverse the move then send it back so that it can be made again - recheck!!!!!!!
		//so the main board hasn't yet been updated or made a move
		*move = temp;
		// return or continue or break out that random move stored in that temporary array as pointer is already dereferenced
	}else if (CheckGameOver(org_board, size) == 3-player){ //opponents game we want to block it
		//first reverse that move as pop out would be executed - no need to as temprorary board
		*move = temp;

	}
}


//This function will have two bots that fight against each other



int main(void){
    

	int size = 3;
	char *values = {"XXXXXXOOOOOOOXOXOXO"};

	//Print board
	int board[MAX_SIZE][MAX_SIZE] = {0};
	InitialiseBoard(board, size, values);
	PrintBoard(board, size);



    /*
    int size = 5;
	char *values = {NULL};//pull out full column and 0s tag along {"XOXOXOXOXOOOOOOOXOXOXOX0X"}
	int player = 2;
	char side = 'L';
	int move = 3;

	//Make Move call
	int board[MAX_SIZE][MAX_SIZE] = {0};
	InitialiseBoard(board, size, values);
	PrintGrid(board, size);
	MakeMove(board, size, side, move, player);
	printf("\nAfter player %d moves %c%d:\n", player, side, move);
	PrintGrid(board, size);
    */

	
	
	/*int board[MAX_SIZE][MAX_SIZE] = {0};
	int size = 1;
	char *values = {"XOXO"};
	InitialiseBoard(board, size, values);
	PrintGrid(board, size);*/
	/*int size = 5;
	char *values = {"OOOOOXXOXXOXXXXOOXXXXXXXX"};
	int row = 3;
	int col = 2;*/
	
    /*int size = 5;
	char *values = {"XOXOXOXOXO00000OXOXOXOXOX"};
	int player = 2;
	char side = 'B';
	int move = 3;
	
	int board[MAX_SIZE][MAX_SIZE] = {0};
	InitialiseBoard(board, size, values);
	PrintGrid(board, size);
	PopOut(board, size, side, move, player);
	printf("\nAfter player %d moves %c%d:\n", player, side, move);
	PrintGrid(board, size);*/

	/*int board[MAX_SIZE][MAX_SIZE] = {0};
	InitialiseBoard(board, size, values);
	PrintGrid(board, size);
	PopIn(board, size, side, move, player);
	printf("\nAfter player %d moves %c%d:\n", player, side, move);
	PrintGrid(board, size);*/


	/*int board[MAX_SIZE][MAX_SIZE] = {0};
	InitialiseBoard(board, size, values);
	PrintGrid(board, size);*/
	//printf("Result = %d\n", FourInARow(board, size, row, col));
	return 1;
}