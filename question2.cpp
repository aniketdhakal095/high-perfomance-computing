#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    char name[50];
    int age;

    if (argc == 3) {
        snprintf(name, sizeof(name), "%s", argv[1]); 
        age = atoi(argv[2]); 
    } else {
        printf("Enter your name: ");
        scanf("%49s", name); 

        printf("Enter your age: ");
        scanf("%d", &age); 
    }

    printf("Hello %s, you are %d years old.\n", name, age);

    return 0; 
}