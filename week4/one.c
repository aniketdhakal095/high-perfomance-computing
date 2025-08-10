#include<stdio.h>
#include<pthread.h>
char ch='A';
void *print(void *p){
	pthread_exit((void*)&ch);
	
}
int main(){
char*ptr;
pthread_t thread1;
pthread_create(&thread1,NULL,print,NULL);
pthread_join(thread1,&ptr);
printf("the value of ch using pthread_exit:%c",*ptr);
return 0;
}