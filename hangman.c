#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>


bool lives_left(int lives){
    if (lives == 0){
        return false;
    }
    else {
        return true;
    }
}

int count_characters(){

    FILE* file_ptr = fopen("words.txt", "r");

    int count = 0;

    while (fgetc(file_ptr) != EOF)
    {
        count++;
    }

    fclose(file_ptr);
    return count;
}

//so whats happening here is that i am trying to return the pointer to the array i created in the function. to fix this i can pass in the array instead.
char* get_word(char word[]){
    srand(time(NULL));
    int random_num = rand() % count_characters();


    FILE* fptr;
    fptr = fopen("words.txt", "r");

    fseek(fptr, random_num, SEEK_SET);

    while (fgetc(fptr) != '\n')
    {
    }

    char* hangman_word = fgets(word,20,fptr);

    fclose(fptr);
    return hangman_word;
}



int main(){
    int lives = 3;
    char word[20];
    char choice;

    char* hangman_word = get_word(word);
    int string_size = strlen(hangman_word);
    


    char *blank_word = malloc(string_size);
    blank_word[string_size - 1] = '\0';

    if (blank_word == NULL) {
        fprintf(stderr, "Allocation failed\n");
        return 1;
    }

    for (int i = 0; i < string_size - 1; i++){
        blank_word[i] = '_';
    }
    
    

    //gameplay loop
    while (lives != 0){
    bool in_word = false;
    printf("Lives left: %d\n", lives);
    printf("%s\n", blank_word);
    printf("%s", "Guess a letter:");
    scanf("%c", &choice);
    
    for (int i = 0; i < string_size - 1; i++){
        if (choice == hangman_word[i]){
            blank_word[i] = hangman_word[i];
            in_word = true;
        }

        

    }

    if (!in_word){
            lives--;
        }
    getchar();
    }

    if (lives == 0){
        printf("word was: %s", hangman_word);
    }

    
    
    free(blank_word);
    return 0;
}

//Use fseek to read from a line thats not the beginning
