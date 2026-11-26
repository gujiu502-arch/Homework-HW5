#include <stdio.h>
#include <stdlib.h>

enum { ROLLS = 36000, MIN_SUM = 2, MAX_SUM = 12 };

int main(void)
{
    int frequency[MAX_SUM + 1] = {0};
    srand(20261127u);

    for (int roll = 0; roll < ROLLS; ++roll) {
        int die1 = rand() % 6 + 1;
        int die2 = rand() % 6 + 1;
        ++frequency[die1 + die2];
    }

    puts("Sum  Observed  Expected  Observed %  Expected %");
    for (int sum = MIN_SUM; sum <= MAX_SUM; ++sum) {
        int outcomes = sum <= 7 ? sum - 1 : 13 - sum;
        double expected = (double)ROLLS * outcomes / 36.0;
        printf("%3d  %8d  %8.1f  %10.2f%%  %10.2f%%\n",
               sum, frequency[sum], expected,
               100.0 * frequency[sum] / ROLLS,
               100.0 * outcomes / 36.0);
    }
    printf("Total rolls: %d\n", ROLLS);
    return 0;
}
