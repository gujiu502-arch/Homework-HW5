#include <iostream>

void cubeByReference(int &number);

int main()
{
    int number = 5;
    std::cout << "The original value of number is " << number << '\n';
    cubeByReference(number);
    std::cout << "The new value of number is " << number << '\n';
    return 0;
}

void cubeByReference(int &number)
{
    number = number * number * number;
}
