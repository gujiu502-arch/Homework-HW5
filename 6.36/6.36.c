#include <stdio.h>

void stringReverse(const char string[]);

int main(void)
{
    const char text[] = "Recursive string reverse";
    printf("Original string: %s\n", text);
    printf("Reversed string: ");
    stringReverse(text);
    putchar('\n');
    return 0;
}

void stringReverse(const char string[])
{
    if (*string == '\0')
        return;
    stringReverse(string + 1);
    putchar((unsigned char)*string);
}
