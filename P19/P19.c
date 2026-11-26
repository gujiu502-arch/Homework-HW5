#include <stdio.h>

int main(void)
{
    int b[] = {10, 20, 30, 40};
    int *bPtr = b;
    const int size = (int)(sizeof b / sizeof b[0]);

    printf("Array subscript notation\n");
    for (int i = 0; i < size; ++i)
        printf("b[%d] = %d\n", i, b[i]);

    printf("\nPointer/offset notation where the pointer is the array name\n");
    for (int offset = 0; offset < size; ++offset)
        printf("*(b + %d) = %d\n", offset, *(b + offset));

    printf("\nPointer subscript notation\n");
    for (int i = 0; i < size; ++i)
        printf("bPtr[%d] = %d\n", i, bPtr[i]);

    printf("\nPointer/offset notation\n");
    for (int offset = 0; offset < size; ++offset)
        printf("*(bPtr + %d) = %d\n", offset, *(bPtr + offset));
    return 0;
}
