#include<stdio.h>
int main(){
    FILE *fptr;
    fptr=fopen("fprintf.txt","w");
    char name = 'srijan';
    int age = 23;
    if(fptr!=NULL){
        printf("File open sucessfully");
    }
    else{
        printf("Error opening the file");
    }
    fprintf(fptr,"Name=%s  Age = %d",name,age);
    fclose(fptr);
    return 0;
}