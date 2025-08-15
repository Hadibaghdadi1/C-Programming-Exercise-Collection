// Exercise 6: Pointer arithmetic and array address calculations
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char c_array[10];
    int i_array[10];
    double d_array[10];
    char *c_p;
    int *i_p;
    double *d_p;

    c_p = c_array;
    i_p = i_array;
    d_p = d_array;

    printf("Start addresses of arrays: c_p = %p, i_p = %p and d_p = %p\n", c_array, i_array, d_array);
    
    // Print addresses of element 5
    printf("Addresses of element 5: c_array[5] = %p, i_array[5] = %p, d_array[5] = %p\n", 
           &c_array[5], &i_array[5], &d_array[5]);
    
    c_p++;
    i_p++;
    d_p++;
    
    printf("Addresses after incrementing: c_p = %p, i_p = %p and d_p = %p\n", c_p, i_p, d_p);
    
    // Calculate and display address differences
    printf("\nAddress calculations:\n");
    printf("c_array[5]-c_array[0]= %ld bytes\n", (char*)&c_array[5] - (char*)&c_array[0]);
    printf("i_array[5]-i_array[0]= %ld bytes\n", (char*)&i_array[5] - (char*)&i_array[0]);
    printf("d_array[5]-d_array[0]= %ld bytes\n", (char*)&d_array[5] - (char*)&d_array[0]);
    
    printf("Data type sizes:\n");
    printf("sizeof(char) = %ld bytes\n", sizeof(char));
    printf("sizeof(int) = %ld bytes\n", sizeof(int));
    printf("sizeof(double) = %ld bytes\n", sizeof(double));
    
    getchar();
    return 0;
} 