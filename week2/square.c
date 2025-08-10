#include <stdio.h>
#include <stdlib.h>

int square(int num) {
    return num * num;
}
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <number>\n", argv[0]);
        return 1; 
    }
    int number = atoi(argv[1]);
    printf("The square of %d is %d\n", number, square(number));
    return 0;
}
