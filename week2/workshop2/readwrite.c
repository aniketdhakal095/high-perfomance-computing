#include<stdio.h>
#include<stdlib.h>
int main(){
FILE *fptr;
fptr=fopen("fputc.txt","w");
char ch='a';
if(fptr!=NULL){
	printf("file opened sucessfully");
	}else{
		printf("error opening file");
	}
	fputc(ch,fptr);
	fclose(fptr);

return 0;
}