#ifndef BOWL_H
#define BOWL_H

const int MAX_BOWL_WIDTH = 9;
int BOWL_WIDTH = 3; // ±ØÐëÎªÆæÊý 
int bowl_centre_pos = IMG_W>>1;
int BOWL_MOVE_TIME_SPAN = 50;
int time_no_bowl_move = 0;
void init_bowl_value(){
	BOWL_WIDTH = 3; 
	bowl_centre_pos = IMG_W>>1;
	time_no_bowl_move = 0;
	BOWL_MOVE_TIME_SPAN = 50;
}
void move_bowl(){
	time_no_bowl_move += FLUSH_SPAN;
	if(time_no_bowl_move >= BOWL_MOVE_TIME_SPAN){
		time_no_bowl_move = 0;
		if(KEY_DOWN(VK_LEFT)) bowl_centre_pos--;
		if(KEY_DOWN('A')) bowl_centre_pos--;
		if(KEY_DOWN(VK_RIGHT)) bowl_centre_pos++;
		if(KEY_DOWN('D')) bowl_centre_pos++;
		
		int bowl_width_half = BOWL_WIDTH / 2;
		if(bowl_centre_pos-bowl_width_half < 1)
			bowl_centre_pos = 1+bowl_width_half;
		if(bowl_centre_pos+bowl_width_half > IMG_W)
			bowl_centre_pos = IMG_W-bowl_width_half;
	}
} 
void add_bowl_width(){
	if(BOWL_WIDTH+2 <= MAX_BOWL_WIDTH)
		BOWL_WIDTH += 2;
}

#endif // BOWL_H
