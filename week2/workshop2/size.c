#include<stdio.h>
#include<stdlib.h>
int main(){
int size,i;
printf("enter the size:");
scanf("%d",&size);
int ptr =(int)malloc(size*sizeof(int));
printf("enter elements of array :\n");
for(i=0;i<size;i++){
    printf("enter the elements %d",i);
    scanf("%d",ptr +i);
    
}
printf("entered elements of an array:\n");
for (i=0;i<size;i++){
    printf("array [%d]:memory address[%d]:value :%d\n",i,ptr+i,*(ptr+i));
    scanf("%d",ptr +i);
}
free(ptr);
return 0;
}