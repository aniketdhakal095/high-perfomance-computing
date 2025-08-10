#include<stdio.h>
#include<pthread.h>

#include<windows.h>
int shared=10;
void *first(void *p){
	int x=shared;
	x=x+1;
	sleep(1);
	shared=x;
	printf(	"value of shared after increment :%d\n",shared);
}
void *second(void *p){
	int y=shared;
	y=y-1;
	sleep(1);
	shared=y;
	printf("thr value of shared after decrement :%d\n",shared);
}
int main(){
	pthread_t thread1,thread2;
	pthread_create(&thread1,NULL,first,NULL);
	pthread_create(&thread2,NULL,first,NULL);
    pthread_join(thread1,NULL);
    pthread_join(thread2,NULL);
    printf("the final value of shared :%d",shared);
    return 0;
}