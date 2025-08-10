#include <stdio.h>

int main() {
    char name[50];
    int age;
    char section[10];

    printf("Enter your name: ");
    fgets(name, sizeof(name), stdin);

    printf("Enter your age: ");
    scanf("%d", &age);
    getchar(); 

    printf("Enter your section: ");
    fgets(section, sizeof(section), stdin);

    printf("\n--- User Information ---\n");
    printf("Name: %s", name);
    printf("Age: %d\n", age);
    printf("Section: %s", section);

    printf("\n--- Data Type Sizes ---\n");
    printf("Size of char: %zu bytes\n", sizeof(char));
    printf("Size of int: %zu bytes\n", sizeof(int));
    printf("Size of char array (name): %zu bytes\n", sizeof(name));
    printf("Size of char array (section): %zu bytes\n", sizeof(section));

    return 0;
}