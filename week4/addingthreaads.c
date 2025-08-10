#include<stdio.h>
#include<unistd.h>
#include<pthread.h>
#define size 10
int array[size]={1,2,3,4,5,6,7,8,9,10};
int sum1=0,sum2=0;
void *fun1(void *p){
	int i;
	for(i=0;i<size;i++){
		sum1=sum1+array[i];
		printf("thread 1 is adding:d partial sum:%\n",array[i],sum1);
		sleep(1);
		
	}
}
void *fun2(void *p){
	int i;
	for(i=5;i<size;i++){
		sum2=sum2+array[i];
		printf("thread 2 is adding:d partial sum:%\n",array[i],sum2);
		sleep(1);
	}
}
int main(){
	pthread_t thread1,thread2;
	pthread_create(&thread1,NULL,fun1,NULL);
	pthread_create(&thread2,NULL,fun2,NULL);
	pthread_join(thread1,NULL);
	pthread_join(thread2,NULL);
	printf("TOTAL SUM:%d",sum1+sum2);
	return 0;

}