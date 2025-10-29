#include <stdio.h>
int main(){

	int n = 5699;
	int wrap=100;
	printf("location %i in wrap %i\n",n,wrap);
	int r = n%wrap;
	printf("distance from left is %i\n",r);
	int h = (n-r)/wrap;
	printf("distance down is %i\n",h);
	int hw=10;
	int ww=10;
	int ha,wa;
	
	ha = h%hw;
	wa = (r)%ww;
	printf("moduli in height and width are %i, %i\n",ha,wa);
	int areacoord = n-wa - (ha*wrap);
	int arear = areacoord%wrap;
	int arearh = (areacoord - arear)/wrap;
	int final = (wrap/ww)*(arearh/hw) + arear/ww ;

	

	//int final = hw*(arear) +((areacoord- arear)/wrap);
	//int final = areacoord/(ww*hw);	
	printf("final is %i, area coord is: %i, arear is %i\n",final,areacoord,arear);
	//printf("calculation steps: areacoords = %i - %i - (%i*%i)\nfinal = areacoord/(%i*%i)\n",n,wa,ha,wrap,ww,hw);	
	/*int wrap= 6;
	int maph = 9;
	int areaw=2;
	int areah=3;

	int mk=0;

	for (int Ex=0;Ex<maph/areah;Ex++){
		for (int Ey=0;Ey<wrap/areaw;Ey++){
			for (int Mx = 0;Mx < areah;Mx++){
				for (int My=0;My < areaw;My++){
					mk = areah*wrap*Ex + areaw*Ey + Mx*wrap + My;
					printf("at combo %i, %i, %i, %i mk is %i\n",Ex,Ey,Mx,My,mk);	
				}
				
			}

		
		}
	}

	*/

	/*
	int counter;
	for (int i=0;i<10000;i++){
		counter = counter + i;
	}

	printf("sum of 0....9999 is %i\n",counter);
	*/
	return 0;
}
