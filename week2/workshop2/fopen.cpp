#include<stdio.h>
int main(){
    FILE *fptr;
    fptr=fopen("fputc.txt","w");
    char ch = 'a';
    if(fptr!=NULL){
        printf("File open sucessfully");
    }
    else{
        printf("Error opening the file");
    }
    fputc(ch,fptr);
    fclose(fptr);
    return 0;
}

