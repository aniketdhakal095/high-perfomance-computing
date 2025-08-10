#include<stdio.h>
#include<stdbool.h>
int main(){
	int counter =0;
	bool done =false;
	while(!done){
		counter++;
		if(counter>1000000000){
			done=true;
		}
	}
	printf("busy waiting finished ! counter reached:%\n",counter);
}