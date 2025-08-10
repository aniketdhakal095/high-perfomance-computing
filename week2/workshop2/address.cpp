#include<stdio.h>
int main(){
    int a=10,*ptr,*ptr1;
    ptr=&a;
    ptr1=ptr;
    
    printf("Value of a : %d\n",a);
    printf("Memory address of a : %x\n",&a);
    printf("Memory storage of ptr : %x\n",&ptr);
    printf("Memory storage of ptr1 : %x\n",&ptr1);
    printf("Value of ptr aka memory address of a : %d\n",ptr);
    printf("Value of ptr1 aka memory address of a : %d\n",ptr1);
    printf("Value of a : %d\n",*ptr);
    printf("Value of a : %d\n",*ptr1);
    return 0;
}