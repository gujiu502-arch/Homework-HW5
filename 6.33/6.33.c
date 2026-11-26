#include <stdio.h>

int binarySearch(const int array[], int start, int end, int key);

int main(void)
{
    const int values[] = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};
    const int size = (int)(sizeof values / sizeof values[0]);
    int key;

    printf("Enter an integer to search: ");
    if (scanf("%d", &key) != 1) {
        fputs("Invalid input.\n", stderr);
        return 1;
    }

    int index = binarySearch(values, 0, size - 1, key);
    if (index >= 0)
        printf("%d found at index %d.\n", key, index);
    else
        printf("%d was not found.\n", key);
    return 0;
}

int binarySearch(const int array[], int start, int end, int key)
{
    if (start > end)
        return -1;

    int middle = start + (end - start) / 2;
    if (array[middle] == key)
        return middle;
    if (key < array[middle])
        return binarySearch(array, start, middle - 1, key);
    return binarySearch(array, middle + 1, end, key);
}
