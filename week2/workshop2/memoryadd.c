#include<stdio.h>
int main(){
int array [5], *ptr,i;
ptr = array;
printf("enter the elements of an array:");
for(i=0;i<5;i++){
    printf("enter the elements %d",i);
    scanf("%d",ptr +i);
    
}
printf("entered elements of an array:\n");
for (i=0;i<5;i++){
    printf("array [%d]:memory address[%d]:value :%d\n",i,ptr+i,*(ptr+i));
    scanf("%d",ptr +i);
}
}