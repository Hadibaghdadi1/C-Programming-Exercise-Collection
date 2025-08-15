// Exercise 5: Recursive binary conversion pb(n)
#include <stdio.h>

int pb(int n) {
    if (n == 0)
        return 0;
    else
        return (n % 2) + 10 * pb(n / 2);
}

int main() {
    int testValues[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 15, 16, 255};
    int numTests = sizeof(testValues) / sizeof(testValues[0]);
    
    printf("Testing mystery function pb(n):\n");
    printf("n pb(n) Binary of n\n");

    for(int i = 0; i < numTests; i++) {
        int result = pb(testValues[i]);
        printf("%d %d ", testValues[i], result);
        
        // Display binary representation
        if(testValues[i] == 0) {
            printf("0");
        } else {
            int temp = testValues[i];
            char binary[32];
            int index = 0;
            while(temp > 0) {
                binary[index++] = (temp % 2) + '0';
                temp /= 2;
            }
            for(int j = index - 1; j >= 0; j--) {
                printf("%c", binary[j]);
            }
        }
        printf("\n");
    }
    
    return 0;
} 