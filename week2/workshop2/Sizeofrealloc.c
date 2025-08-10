#include<stdio.h>
#include<stdlib.h>
int main(){
int size,i;
printf("enter the size:");
scanf("%d",&size);
int ptr =(int)calloc(size,sizeof(int));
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
int new_size;
printf("enter new size:");
scanf("%d",&new_size);
ptr=(int*)realloc (ptr,new_size*sizeof(int));
printf("enter the new elements:");
for(i=size;i<new_size;i++){
    printf("enter the elements %d",i);
    scanf("%d",ptr +i);
    
}
printf("the updated element of array :");

free(ptr);
return 0;
}