#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

/* This function is called fourPos which will overall search for the size given by the user
 and find if there are four in a row and if there are then it will output the index position of the first four in a row and
if there aren't any four in a row it will return -1 */
int FourPos(int values[], int length){
	int count = 0; // each entity count starts of at 1. 	
	//Comparing the temporary value which updates and gets compared with the value in the previous index position in each iteration.
	for(int i=1; i<length; i++){
		int temp = values[i];
		if (values [i-1] == temp){
			count = count + 1;
			if (count == 4){
			// This returns the index as it takes the length and counter and relative to it returns the first index position.
				int index = i - 3;
				return index;
			}			
		} else{ 
		//resetting the count to 1 as it doesn't repeat itself in the array.
			count = 1;
		}
		
	}
	return -1;
}

int main(void){
	int values[] = {1,2,2,2,2,10,10,10,10,1,1,2};
	int size = 5;
	int result = FourPos(values, size);
	printf("Result = %d\n", result);
	return 1;
}

