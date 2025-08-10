#include <stdio.h>

int main() {
    char charac[50];
    int integer ;
    float ;
    
    printf("Enter a char type: ");
    fgets(charac, sizeof(char), stdin);
    
    printf("Enter integer type: ");
    scanf("%d", &integer);
    getchar();
    
    printf("Enter float number : ");
    fgets(section, sizeof(section), stdin);
    
    printf("Your char: %s", name);
    printf("Your integer: %d\n", age);
    printf("Your floating number: %.2f\n", section);

    return 0;
}