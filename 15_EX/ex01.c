// Exercise 1: 4x4 random array, min/max/mean/stddev
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main() {
    int array[4][4];
    int n, m, smallest, largest, sum = 0;
    double mean, std_dev = 0.0;
    
    // Get range from user
    printf("Enter minimum value (N): ");
    scanf("%d", &n);
    printf("Enter maximum value (M): ");
    scanf("%d", &m);
    
    // Seed random number generator
    srand(time(NULL));
    
    // Fill array with random numbers
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            array[i][j] = rand() % (m - n + 1) + n;
            sum += array[i][j];
        }
    }
    
    // Initialize smallest and largest
    smallest = largest = array[0][0];
    
    // Find smallest and largest
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            if(array[i][j] < smallest) smallest = array[i][j];
            if(array[i][j] > largest) largest = array[i][j];
        }
    }
    
    // Calculate mean
    mean = (double)sum / 16;
    
    // Calculate standard deviation
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            std_dev += pow(array[i][j] - mean, 2);
        }
    }
    std_dev = sqrt(std_dev / 16);
    
    // Display formatted output
    printf("@@@@*******@@@@@\n");
    printf("Lowest: %d     Highest: %d\n", smallest, largest);
    printf("Mean: %.0f       St.Dev  %.0f\n", mean, std_dev);
    printf("*****@@@@@@*******\n");
    
    return 0;
} 