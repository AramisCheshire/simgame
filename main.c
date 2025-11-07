#include <stdio.h>
#include <stdlib.h>
#define AREAW 10
#define AREAH 10
#define MAPW 100
#define MAPH 100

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
int hunger(struct player *p);
int findarea(int loc);
int cornercheck(int area);
int main(){
	//--------------------------load a savefile
	
	//initialise one player
	struct player p1;
	p1.name = "acropole";
	spawn(&p1);
	//printf("checking area consistency: p1 area is %i\n",findarea(p1.location));
	
	//load tactical map
	struct tactical_map map;
	map.timestep = 0;
	map.width = 100; //ie when it wraps around
	map.height= 100;
	randomize_items(&map.map[0],10000);	



	//load event horizon map
	struct event_horizon_map eventhorizon;
	eventhorizon.timestep = map.timestep;
	eventhorizon.width=10;
	eventhorizon.height=10;

	struct event_horizon_area EHmap[100];
	struct event_horizon_area *e = &EHmap[0];
	//aim of this: collect stats on resources and player loc
	int mk=0;
	int o=0;
	int counter=0;
	int areacorner = 0;
	int tc=0;
	int pc=0;

	int k=0;
	for (int Ex=0;Ex<10;Ex++){
		for (int Ey=0;Ey<10;Ey++){
			areacorner=AREAH*MAPW*Ex + AREAW*Ey; //coords of top left corner of big area
			for (int Mx=0;Mx<10;Mx++){
				for (int My=0;My<10;My++){
					mk = areacorner + MAPW*Mx + My; //coords of the area
					//printf("area corner coord is %i, specific location is %i\n",areacorner,mk);
					if (map.map[mk] == 1) {
						EHmap[k].trees++;
					}
					if (mk==p1.location){
						printf("found player in area %i\n",k);
						EHmap[k].players++;
					}
				}
			}
			k++;
		}
	}
//-----------------------------progress time
	int t = map.timestep;
	int dT = 240;
	
	//progress player
	int simtime=0;

	for (simtime = 0;simtime<dT;simtime++){
		progress_player(&p1,&map,e,simtime);
	}	
	printf("\nevent area stats:\n");
	for (int m=0;m<100;m++){
		printf("event area %i: %i trees",m,EHmap[m].trees);
		if (EHmap[m].players > 0){
			printf(", %i players",EHmap[m].players);
		}
		putchar('\n');
	}

	printf("printing player info:\n");
	printf("p1 stats are: food- %i, apples- %i, wood - %i, location - %i\n",p1.food,p1.inventory.apples, p1.inventory.wood, p1.area);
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
	if (hunger(p)==0){
		(e+(p->area))->players--;
		spawn(p);
		(e+(p->area))->players++;
	}
	//check player's tactic
	forage(p,m,e);
	}
	


void forage(struct player *p, struct tactical_map *m, struct event_horizon_area *e){
	int oa = p->area;
	e = e + oa;
	//first, check if there are trees in this area.
	int trees = e->trees;
	if (trees<=0){
		//move to new area
		int direction= rand()%3;
	       	switch (direction){
			case 0: 	
					p->location = p->location - (AREAH*MAPW) - rand()%5;
					break;
			case 1: 
					p->location = p->location + AREAH*MAPW + rand()%5;
					break;
			case 2: 
					p->location = p->location - AREAW- rand()%5;
					break;
			case 3: 
					p->location = p->location + AREAW+ rand()%5;
					break;
		}
		e->players--;
		p->area = findarea(p->location);
		e = e - oa + p->area;
		e->players++;
		//printf("chose direction %i, moving to location %i in area %i\n",direction,p->location, p->area);	
	}

	else{
		//printf("player %s is at location %i. Trees present, proceeding to forage\n",p->name,p->location);
		e->trees--;  //<------------------------change to remove specific trees in area
		p->inventory.apples = p->inventory.apples + 3;
		p->inventory.wood++;
	}


}


int hunger(struct player *p){
	int life=1;
	p->food = foodcheck(*p);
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
		life=0;
		//spawn(p);	
	}		
	
	return life; 	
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
	p->area = findarea(p->location);
	p->food = foodcheck(*p);
}

int findarea(int loc){
	int r=loc%MAPW;
	int hr = (loc-r)/MAPW;
	int ha = hr%AREAH;
	int wa = r%AREAW;
	int areacoord = loc - wa - (ha*MAPW);
	int arear = areacoord%MAPW;
	int arearh = (areacoord - arear)/MAPW;
	int final = (MAPW/AREAW)*(arearh/AREAH) + arear/AREAW;
	return final;	
}


int cornercheck(int a){
	int bw = MAPW/AREAW;
	int bh = MAPH/AREAH;
	int lastrow = (bw-1)*bh;
	int border=0;
	//workout location of corners from wrap and map length
	if (a<bw){
		border=1;
	}
	if (a>=lastrow){
		border =2 ;
	}
	if (a%bw==0){
		border=3;
	}
	if (a%(bw-1)==0){
		border=4;
	}
	return border;
}


int movementcheck(int loc, int newloc){
	int area=findarea(loc);
	int newarea=findarea(newloc);
	int status = cornercheck(area);


}

