#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int size;

    do {
        printf("Enter a number between 1 and 50: ");
        scanf("%d", &size);
        if (size < 1 || size > 50) {
            printf("Invalid input. Please try again.\n");
        }
    } while (size < 1 || size > 50);

    int *numbers = (int *)malloc(size * sizeof(int));
    if (numbers == NULL) {
        printf("Memory allocation failed.\n");
        return 1; 
    }

    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        numbers[i] = rand() % 100; 
        printf("numbers[%d] = %d\n", i, numbers[i]);
    }

    free(numbers);

    return 0; 
}