#include <stdlib.h>
#include <stdio.h>
int main(){

	for (int i =0;i<20;i++){
		printf("some number: %i\n",rand()%(1+rand()%5));
	}


	return 0;
}
