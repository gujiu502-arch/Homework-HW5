#include <stdio.h>

int main(void)
{
    int a = 7;
    int *aPtr = &a;

    printf("The address of a is %p\n", (void *)&a);
    printf("The value of aPtr is %p\n", (void *)aPtr);
    printf("\nThe value of a is %d\n", a);
    printf("The value of *aPtr is %d\n", *aPtr);
    printf("\nShowing that * and & are complements of each other\n");
    printf("&*aPtr = %p\n", (void *)&*aPtr);
    printf("*&aPtr = %p\n", (void *)*&aPtr);
    return 0;
}
