// Exercise 7: Pointer arithmetic with array and pointer questions
#include <stdio.h>

int main(void) {
    int a[] = {1, 20, 4, 50, 16, 2, 50, 82};
    int *p = &a[1], *q = &a[5];
    
    printf("Array contents:\n");
    printf("Index: ");
    for(int i = 0; i < 8; i++) {
        printf("%2d ", i);
    }
    printf("\nValue: ");
    for(int i = 0; i < 8; i++) {
        printf("%2d ", a[i]);
    }

    printf("Pointer positions:\n");
    printf("p points to a[1] = %d (address: %p)\n", *p, (void*)p);
    printf("q points to a[5] = %d (address: %p)\n", *q, (void*)q);

    // (a) What is the value of *(p+3)?
    printf("(a) *(p+3):\n");
    printf("p points to a[1], so p+3 points to a[1+3] = a[4]\n");
    printf("*(p+3) = a[4] = %d\n", *(p+3));

    // (b) What is the value of *(q-3)?
    printf("(b) *(q-3):\n");
    printf("q points to a[5], so q-3 points to a[5-3] = a[2]\n");
    printf("*(q-3) = a[2] = %d\n", *(q-3));

    // (c) What is the value of q-p?
    printf("(c) q-p:\n");
    printf("q points to a[5], p points to a[1]\n");
    printf("q-p = 5-1 = %ld\n", q-p);

    // (d) Is the condition p<q true or false?
    printf("(d) p<q:\n");
    printf("p address: %p\n", (void*)p);
    printf("q address: %p\n", (void*)q);
    printf("p<q is %s\n", (p<q) ? "true" : "false");

    // (e) Is the condition *p<*q true or false?
    printf("(e) *p<*q:\n");
    printf("*p = %d\n", *p);
    printf("*q = %d\n", *q);
    printf("*p<*q is %s\n", (*p<*q) ? "true" : "false");

    return 0;
} 