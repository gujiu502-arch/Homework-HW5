#include <stdio.h>

void bubbleSort(int *array, int size);
void swap(int *element1Ptr, int *element2Ptr);

int main(void)
{
    int data[] = {2, 6, 4, 8, 10, 12, 89, 68, 45, 37};
    const int size = (int)(sizeof data / sizeof data[0]);

    printf("Data items in original order\n");
    for (int i = 0; i < size; ++i)
        printf("%4d", data[i]);
    printf("\n");

    bubbleSort(data, size);

    printf("Data items in ascending order\n");
    for (int i = 0; i < size; ++i)
        printf("%4d", data[i]);
    printf("\n");
    return 0;
}

void bubbleSort(int *array, int size)
{
    for (int pass = 0; pass < size - 1; ++pass)
        for (int j = 0; j < size - pass - 1; ++j)
            if (array[j] > array[j + 1])
                swap(&array[j], &array[j + 1]);
}

void swap(int *element1Ptr, int *element2Ptr)
{
    int hold = *element1Ptr;
    *element1Ptr = *element2Ptr;
    *element2Ptr = hold;
}
