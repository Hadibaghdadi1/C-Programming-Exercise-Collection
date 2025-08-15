// Exercise 9: Complex number struct operations
#include <stdio.h>

// Define structure for complex numbers
struct complex {
    double real;
    double imaginary;
};

int main() {
    // (a) Declare structure variables x1, x2 and x3
    struct complex x1, x2, x3;
    
    // (b) Initialize x1 and x2 with specified values
    x1.real = 1.1;
    x1.imaginary = 2.2;
    x2.real = 3.3;
    x2.imaginary = 4.4;
    
    printf("Initial values:\n");
    printf("x1 = %.1f + %.1fi\n", x1.real, x1.imaginary);
    printf("x2 = %.1f + %.1fi\n", x2.real, x2.imaginary);
    printf("x3 = uninitialized\n");
    
    // (c) Copy members of x2 into x1
    printf("Copying x2 into x1\n");
    x1.real = x2.real;
    x1.imaginary = x2.imaginary;
    
    // This can also be done in one statement:
    // x1 = x2;  // Structure assignment is allowed in C
    
    printf("After copying x2 to x1:\n");
    printf("x1 = %.1f + %.1fi\n", x1.real, x1.imaginary);
    printf("x2 = %.1f + %.1fi\n", x2.real, x2.imaginary);
    
    printf("Answer to part (c): This can be done in ONE statement using structure assignment: x1 = x2;\n");
    printf("This is because C allows direct assignment of structures.\n");
    
    // (d) Add corresponding members of x1 and x2, store in x3
    printf("Adding x1 and x2, storing result in x3\n");
    x3.real = x1.real + x2.real;
    x3.imaginary = x1.imaginary + x2.imaginary;
    
    printf("x1 + x2 = x3\n");
    printf("(%.1f + %.1fi) + (%.1f + %.1fi) = (%.1f + %.1fi)\n",
           x1.real, x1.imaginary, x2.real, x2.imaginary, x3.real, x3.imaginary);
    
    // Display all final values
    printf("Final values of all structure members:\n");
    printf("x1: real = %.1f, imaginary = %.1f\n", x1.real, x1.imaginary);
    printf("x2: real = %.1f, imaginary = %.1f\n", x2.real, x2.imaginary);
    printf("x3: real = %.1f, imaginary = %.1f\n", x3.real, x3.imaginary);
    
    // Additional demonstration: Alternative initialization method
    printf("Alternative initialization method\n");
    struct complex y1 = {1.1, 2.2};
    struct complex y2 = {3.3, 4.4};
    struct complex y3 = {0.0, 0.0};  // Explicit initialization
    
    printf("Using initialization during declaration:\n");
    printf("y1 = {%.1f, %.1f}\n", y1.real, y1.imaginary);
    printf("y2 = {%.1f, %.1f}\n", y2.real, y2.imaginary);
    printf("y3 = {%.1f, %.1f}\n", y3.real, y3.imaginary);
    
    return 0;
} 