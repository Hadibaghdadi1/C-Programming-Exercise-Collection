    // Exercise 8: 100 random numbers, pointer search, and percentage calculation
    #include <stdio.h>
    #include <stdlib.h>
    #include <time.h>

    #define ARRAY_SIZE 100
    #define MAX_RANDOM 10

    int main() {
        int numbers[ARRAY_SIZE];
        int *ptr;
        int userNumber, count = 0;

        // Seed random number generator
        srand(time(NULL));

        // Fill array with random numbers 0-9
        ptr = numbers;  // Point to start of array
        for(int i = 0; i < ARRAY_SIZE; i++) {
            *ptr = rand() % MAX_RANDOM;
            ptr++;
        }

        // Display the array
        printf("Generated array of 100 random numbers (0-9):\n");
        ptr = numbers;  // Reset pointer to start
        for(int i = 0; i < ARRAY_SIZE; i++) {
            printf("%d ", *ptr);
            if((i + 1) % 20 == 0) printf("\n");  // New line every 20 numbers
            ptr++;
        }

        // Get user input
        do {
            printf("Enter a number to search for (0-9): ");
            scanf("%d", &userNumber);
            if(userNumber < 0 || userNumber > 9) {
                printf("Please enter a number between 0 and 9.\n");
            }
        } while(userNumber < 0 || userNumber > 9);

        // Search for user number using pointer manipulation
        ptr = numbers;  // Reset pointer to start
        count = 0;

        printf("Searching for %d in the array\n", userNumber);
        printf("Positions found: ");

        for(int i = 0; i < ARRAY_SIZE; i++) {
            if(*ptr == userNumber) {
                count++;
                printf("%d ", i);
            }
            ptr++;
        }

        if(count == 0) {
            printf("None");
        }

        printf("The number %d appears %d times in the array.\n", userNumber, count);
        printf("Percentage: %.2f%%\n", (float)count / ARRAY_SIZE * 100);

        return 0;
    }