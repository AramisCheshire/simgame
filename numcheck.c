#include <stdio.h>
int main(){
	int counter;
	for (int i=0;i<10000;i++){
		counter = counter + i;
	}

	printf("sum of 0....9999 is %i\n",counter);
	return 0;
}
