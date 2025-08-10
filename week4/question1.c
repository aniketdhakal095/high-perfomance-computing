#include<stdio.h>
#include<pthread.h>
int sum;
void *total(void *p){
	int i;
	for (i=1;i<=100;i++){
		sum=sum+i;
	}
	pthread_exit((void*)&sum);
}
int main(){
	int *ptr;
	pthread_t thread1;
	pthread_create(&thread1,NULL,total,NULL);
	pthread_join(thread1,(void**)&ptr);
	printf("the sum of returned pthread_exit is:%d",*ptr);
	return 0;
}