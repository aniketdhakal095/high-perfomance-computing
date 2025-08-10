#include <stdio.h>

int main() {
    char name[50];
    int age;
    float section; 

    printf("Enter your name: ");
    fgets(name, sizeof(name), stdin);

    printf("Enter your age: ");
    scanf("%d", &age);
    getchar(); 

    printf("Enter your section (as a floating-point number): ");
    scanf("%f", &section);

    printf("\n--- User Information ---\n");
    printf("Your name: %s", name);
    printf("Your age: %d\n", age);
    printf("Your section: %.2f\n", section); 

    return 0; 
}