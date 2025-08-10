#include <stdio.h>
#include <string.h>

struct Employee {
    char name[50];
    int age;
    float salary;
};

int main() {
    struct Employee employees[3];  

    for (int i = 0; i < 3; i++) {
        printf("Enter details for Employee %d:\n", i + 1);
        
        printf("Name: ");
        scanf(" %[^\n]%*c", employees[i].name);  
        
        printf("Age: ");
        scanf("%d", &employees[i].age);
        
        printf("Salary: ");
        scanf("%f", &employees[i].salary);

        printf("\n");
    }

    printf("Employee Details:\n");
    for (int i = 0; i < 3; i++) {
        printf("Employee %d:\n", i + 1);
        printf("Name: %s\n", employees[i].name);
        printf("Age: %d\n", employees[i].age);
        printf("Salary: %.2f\n", employees[i].salary);
        printf("\n");
    }

    return 0;
}
