#include<stdio.h>
#include<pthread.h>
#include<windows.h>

void *fun1(void *p){
	while(1){
		printf("thread1 is running ...\n");
		sleep(1);
		pthread_testcancel();
	}
}
void *fun2(void *p){
	while(1){
		printf("thread2 is running ...\n");
		sleep(1);
		pthread_testcancel();
	}
}
int main(){
	pthread_t thread1,thread2;
	pthread_create(&thread1,NULL,fun1,NULL);
	pthread_create(&thread2,NULL,fun2,NULL);
	sleep(3);
	printf("requesting to cancel thread2...\n");
	pthread_cancel(thread2);
	pthread_join(thread2,NULL);
	printf("thread2 canceled..\n");
	sleep(3);
	printf("requesting to cancel thread1..\n");
	pthread_cancel(thread1);
	pthread_join(thread1,NULL);
	printf("thread1 is canceled... ");
	return 0;
}