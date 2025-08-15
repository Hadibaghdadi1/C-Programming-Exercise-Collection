// Exercise 15: Sentence counter (file I/O, abbreviations, decimals, menu)
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

int isSentenceTerminator(char c) {
    return (c == '.' || c == '!' || c == '?');
}

int isAbbreviation(char* buffer, int pos) {
    // Check for common abbreviations before a period
    if (pos < 2) return 0;
    
    // Check for Mr., Dr., Mrs., Ms., etc.
    if (pos >= 2 && buffer[pos-2] == 'r' && buffer[pos-1] == 'M' && buffer[pos] == '.') return 1;
    if (pos >= 2 && buffer[pos-2] == 'r' && buffer[pos-1] == 'D' && buffer[pos] == '.') return 1;
    if (pos >= 3 && buffer[pos-3] == 'M' && buffer[pos-2] == 'r' && buffer[pos-1] == 's' && buffer[pos] == '.') return 1;
    
    // Check for single letter abbreviations (A. B. C.)
    if (pos >= 1 && isalpha(buffer[pos-1]) && pos >= 2 && buffer[pos-2] == ' ') return 1;
    
    return 0;
}

int isDecimalNumber(char* buffer, int pos) {
    // Check if period is part of a decimal number
    if (pos > 0 && pos < strlen(buffer) - 1) {
        return (isdigit(buffer[pos-1]) && isdigit(buffer[pos+1]));
    }
    return 0;
}

int countSentences(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        return -1;
    }
    
    char buffer[1000];
    int sentenceCount = 0;
    int hasContent = 0;
    int lastWasTerminator = 0;
    
    // Read file line by line
    while (fgets(buffer, sizeof(buffer), file)) {
        int len = strlen(buffer);
        
        for (int i = 0; i < len; i++) {
            char c = buffer[i];
            
            // Track if we have any non-whitespace content
            if (!isspace(c)) {
                hasContent = 1;
            }
            
            if (isSentenceTerminator(c)) {
                // Skip if this is part of an abbreviation
                if (c == '.' && isAbbreviation(buffer, i)) {
                    continue;
                }
                
                // Skip if this is part of a decimal number
                if (c == '.' && isDecimalNumber(buffer, i)) {
                    continue;
                }
                
                // Only count if the last character wasn't a terminator
                // (handles multiple consecutive terminators)
                if (!lastWasTerminator) {
                    sentenceCount++;
                }
                lastWasTerminator = 1;
            } else if (!isspace(c)) {
                lastWasTerminator = 0;
            }
        }
    }
    
    fclose(file);
    
    // If file has content but no terminators, count as 1 sentence
    if (hasContent && sentenceCount == 0) {
        sentenceCount = 1;
    }
    
    return sentenceCount;
}

void createTestFile() {
    FILE* file = fopen("test_sentences.txt", "w");
    if (file == NULL) {
        printf("Error creating test file\n");
        return;
    }
    
    fprintf(file, "Hello world! How are you today?\n");
    fprintf(file, "Mr. Smith went to the store. He bought milk for $3.50.\n");
    fprintf(file, "What a beautiful day!!! Isn't it wonderful???\n");
    fprintf(file, "The temperature is 98.6 degrees. That's normal.\n");
    fprintf(file, "Dr. Johnson will see you now");  // No terminator
    
    fclose(file);
    printf("Test file 'test_sentences.txt' created successfully.\n");
}

void displayFileContent(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        return;
    }
    
    printf("File Content \n");
    char buffer[1000];
    while (fgets(buffer, sizeof(buffer), file)) {
        printf("%s", buffer);
    }

    fclose(file);
}

int main() {
    char filename[100];
    int choice;
    
    printf("Welcome to Sentence Counter\n");
    
    do {
        printf("Sentence Counter Menu\n");
        printf("1. Create test file\n");
        printf("2. Count sentences in file\n");
        printf("3. Display file content\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                createTestFile();
                break;
            case 2:
                printf("Enter filename: ");
                scanf("%s", filename);
                
                int count = countSentences(filename);
                if (count >= 0) {
                    printf("Number of sentences in '%s': %d\n", filename, count);
                }
                break;
            case 3:
                printf("Enter filename: ");
                scanf("%s", filename);
                displayFileContent(filename);
                break;
            case 4:
                printf("Exiting program\n");
                break;
            default:
                printf("Invalid choice, Please try again.\n");
        }
    } while(choice != 4);
    
    return 0;
} 