#define _CRT_SECURE_NO_WARNINGS_
#include <stdio.h>
#include <string.h>
#define MAX_SIZE 10


int main(void){
    char *word = {"OXXO"};
    int x = strlen(word);
    printf("%d", x);
    for(int i = 0; i < x; i++){
        printf("%c", word[i]);
    }
}