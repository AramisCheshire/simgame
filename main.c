#include <stdio.h>
#include <stdlib.h>
struct inv_items{
	int apples;
	int bread;
	int wheat;
	int meat;
	int wood;
	int stone;
	int iron;
	int copper;
	int coal;
	int torches;
};

struct player{
	char *name;
	int health;
	int hunger;
	int food;
	int money;
	int respect;
	int location;
	struct inv_items inventory;
	int area;
	int strategy;
	int tactic;
	int gps;
};

struct tactical_map{
	int timestep;
	int map[10000];
	int height;
	int width;
};

struct event_horizon_area{
	int loc;
	int trees;
	int animals;
	int iron;
	int water;
	int players;
};



struct event_horizon_map{
	int timestep;
	int map[100];
	int height;
	int width;
	int delimiter;
};


void randomize_items(int *m,int length);
int foodcheck(struct player p);
void progress_player(struct player *p, struct tactical_map *m, struct event_horizon_area *e,int timesteps);
void forage(struct player *p, struct tactical_map *m, struct event_horizon_area *e);
void spawn(struct player *p);
void hunger(struct player *p);
int main(){
	//--------------------------load a savefile
	
	//initialise one player
	struct player p1;
	p1.name = "acropole";
	spawn(&p1);
	
	//load tactical map
	struct tactical_map map;
	map.timestep = 0;
	map.width = 100;
	map.height= 100;
	randomize_items(&map.map[0],10000);	



	//load event horizon map
	struct event_horizon_map eventhorizon;
	eventhorizon.timestep = map.timestep;
	eventhorizon.width=10;
	eventhorizon.height=10;

	struct event_horizon_area EHmap[100];
	//aim of this: collect stats on resources and player loc
	int mk=0;
	int o=0;
	int counter=0;
	int tc=0;

	for (Ex=0;Ex<10;Ex++){
		for (Ey=0;Ey<10;Ey++){
			tc=0;
			for (Mx=0,Mx<10,Mx++){
				for (My=0;My<10;My++){
					tc = (10*Ex + Ey) <---------------------------------how to transform warped line into map of cells
				}
			}
		}
	}


	for (int k =0;k<100;k++){
		EHmap[k].trees=0;
		EHmap[k].players=0;
	

		int Ex, Ey, Mx, My;






		for (int l=0;l<eventhorizon.height;l++){
			for(int o=0;o<eventhorizon.width;o++){

				if (k!=0 && k%9==0){
					o = o + 100;
				}
				
				mk = k*eventhorizon.width + l*map.width + o;// <------------------ this repeats values
				counter = counter+mk;
				if (map.map[mk]==1){
					EHmap[k].trees++;
				}
				if (mk==p1.location){
					printf("found player in area %i\n",k);	
					EHmap[k].players++;
					p1.area=k;
				}
			}
		}
		

		
	}	
	printf("counter is %i\n",counter);
	//-----------------------------progress time
	int t = map.timestep;
	int dT = 24;
	
	//progress player
	int simtime=0;

	for (simtime = 0;simtime<dT;simtime++){
		progress_player(&p1,&map,&EHmap[p1.area],simtime);
	}
	


	//----------------------------save savefile
	//for (int i;i<10000;i++){
	//	printf("%i",map.map[i]);
	//}

	printf("\nevent area stats:\n");
	for (int m=0;m<100;m++){
		printf("event area %i: %i trees",m,EHmap[m].trees);
		if (EHmap[m].players > 0){
			printf(", %i players",EHmap[m].players);
		}
		putchar('\n');
	}

	printf("printing player info:\n");
	printf("p1 stats are: food- %i, location - %i\n",p1.food,p1.area);
	map.timestep = t+simtime;
	return 0;
}


void randomize_items(int *m,int length){
	for (int j=0;j<length;j++){
		*(m+j) =0;
	}
	for (int i=0;i<length;i++){
		if ((i%250==0) || (i%260==0)){
			*(m+i) = 1;
		}
		else if (i%566==0){
			*(m+i)=0;
		}
	}	
}

int foodcheck(struct player p){
	int foodcapacity=0;
	foodcapacity = p.inventory.bread*3 + p.inventory.apples*1 + p.inventory.meat*10;
	return foodcapacity;
}

;
void progress_player(struct player *p, struct tactical_map *m, struct event_horizon_area *e,int t){
	//check if player has enough hunger to live
	hunger(p);	
	//check player's tactic
	forage(p,m,e);
	//check event horizon information
	


	//at some point call a function 'forage'
	
}


void forage(struct player *p, struct tactical_map *m, struct event_horizon_area *e){
	//first, check if there are trees in this area.
	int trees = e->trees;
	if (trees=0){
		//move to new area
		printf("moving to a new area\n");
		int direction= rand()%4;
	       	switch (direction){
			case 1: p->location = p->location + m->height;
			case 2: p->location = p->location - m->height;
			case 3: p->location = p->location + m->width;
			case 4: p->location = p->location - m->width;
		}	
	}

	else{
		;//printf("player %s is at location %i. Trees present, proceeding to forage\n",p->name,p->location);
	}


}


void hunger(struct player *p){
	int newhunger = p->hunger - 8;
	int targethunger = 100 - newhunger; //ie how many food points need to be spent
	int init_th = targethunger;
	while (targethunger >= 20 && p->food > 0){
		if (p->inventory.meat > 0){
			targethunger = targethunger - 10;
			newhunger = newhunger + 10;
			p->inventory.meat = p->inventory.meat - 1;
		}
		else if (p->inventory.bread > 0){
			targethunger = targethunger - 3;
			newhunger = newhunger +3;
			p->inventory.bread = p->inventory.bread -1;
		}	
		else if (p->inventory.apples >0){
			newhunger = newhunger+1;
			targethunger = targethunger -1;
			p->inventory.apples = p->inventory.apples - 1;
		}
	
		p->food = foodcheck(*p);
		
	}
	p->hunger = newhunger;
	//printf("player hunger is %i, foodpoints remaining %i, inventory: %i apples, %i bread, %i meat\n",p->hunger,p->food,p->inventory.apples,p->inventory.bread,p->inventory.meat);	
	if (newhunger <= 0){
		printf("player %s has died!\n",(p->name));
		spawn(p);	
	}		
}


void spawn(struct player *p){
	p->health = 100;
	p->hunger =100;
	p->money = 0;
	p->respect=0;
	p->location=5500;
	p->inventory.apples = 0;
	p->inventory.bread = 10;
	p->inventory.wheat = 0;
	p->inventory.meat = 0;
	p->inventory.wood = 0;
	p->inventory.stone = 0;
	p->inventory.iron = 0;
	p->inventory.copper=0;
	p->inventory.coal=0;
	p->inventory.torches=0;
	
	p->strategy=1; //'farmer'
	p->tactic=1; //'forage'
	p->gps=-1;

	p->food = foodcheck(*p);
}
