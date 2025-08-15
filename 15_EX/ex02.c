// Exercise 2: Lottery game
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void getUserNumbers(int userNumbers[]) {
    printf("Enter 6 different numbers between 1 and 32:\n");
    for(int i = 0; i < 6; i++) {
        do {
            printf("Number %d: ", i + 1);
            scanf("%d", &userNumbers[i]);
            if(userNumbers[i] < 1 || userNumbers[i] > 32) {
                printf("Please enter a number between 1 and 32.\n");
            }
        } while(userNumbers[i] < 1 || userNumbers[i] > 32);
    }
}

void generateRandomNumbers(int randomNumbers[]) {
    srand(time(NULL));
    for(int i = 0; i < 6; i++) {
        int duplicate;
        do {
            duplicate = 0;
            randomNumbers[i] = rand() % 25 + 1;
            // Check for duplicates
            for(int j = 0; j < i; j++) {
                if(randomNumbers[i] == randomNumbers[j]) {
                    duplicate = 1;
                    break;
                }
            }
        } while(duplicate);
    }
}

int checkMatches(int userNumbers[], int randomNumbers[]) {
    int matches = 0;
    for(int i = 0; i < 6; i++) {
        for(int j = 0; j < 6; j++) {
            if(userNumbers[i] == randomNumbers[j]) {
                matches++;
                break;
            }
        }
    }
    return matches;
}

int main() {
    int userNumbers[6];
    int randomNumbers[6];
    int matches;
    
    getUserNumbers(userNumbers);
    generateRandomNumbers(randomNumbers);
    matches = checkMatches(userNumbers, randomNumbers);
    
    if(matches > 0) {
        printf("You won\n");
        printf("You matched %d numbers.\n", matches);
    } else {
        printf("No matches.\n");
        printf("The random numbers were: ");
        for(int i = 0; i < 6; i++) {
            printf("%d ", randomNumbers[i]);
        }
    }
    
    return 0;
} 