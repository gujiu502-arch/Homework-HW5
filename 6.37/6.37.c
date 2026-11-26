#include <stdio.h>

int recursiveMaximum(const int array[], int size);

int main(void)
{
    const int values[] = {17, 4, 29, 11, 83, 6, 42};
    const int size = (int)(sizeof values / sizeof values[0]);

    printf("Array:");
    for (int i = 0; i < size; ++i)
        printf(" %d", values[i]);
    printf("\nMaximum value: %d\n", recursiveMaximum(values, size));
    return 0;
}

int recursiveMaximum(const int array[], int size)
{
    if (size == 1)
        return array[0];

    int maximumOfRest = recursiveMaximum(array + 1, size - 1);
    return array[0] > maximumOfRest ? array[0] : maximumOfRest;
}
