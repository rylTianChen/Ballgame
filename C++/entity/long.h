#ifndef LONG_H
#define LONG_H

#include"entity.h"


int LONG_SUMMON_TIME_SPAN = 2000;
int LONG_SUMMON_PROBABILITY = 15;
int time_no_long_summon = 0;
int LONG_MOVE_TIME_SPAN = 200;
int time_no_long_move = 0;

// 初始化
void init_long_value(){
	time_no_long_summon = 0;
	time_no_long_move = 0;
	LONG_MOVE_TIME_SPAN = 200;
	LONG_SUMMON_TIME_SPAN = 2000;
	LONG_SUMMON_PROBABILITY = 15;
}
 
// 生成 
Entity make_long(int x){
	Entity new_long;
	if(x > 0) new_long.x = x;
	else{
		new_long.x = rand() % IMG_W;
		if(new_long.x == 0) new_long.x = IMG_W;
	}
	new_long.y = 0;
	new_long.is_alive = true;
	new_long.type = LONG_TYPE;
	return new_long;
} 
bool summon_long(bool do_summon, int summon_x = -1){
	bool long_summoned = false;
	
	time_no_long_summon += FLUSH_SPAN;
	if(time_no_long_summon >= LONG_SUMMON_TIME_SPAN){
		time_no_long_summon = 0;
		bool do_long_summon = rand() % LONG_SUMMON_PROBABILITY == 0;
		if(do_summon && do_long_summon){
			long_summoned = try_summon(make_long(summon_x));
		}else long_summoned = false;
	}
	
	return long_summoned;
}

// 移动 
extern void add_bowl_width();
bool move_long(){
	time_no_long_move += FLUSH_SPAN;
	if(time_no_long_move >= LONG_MOVE_TIME_SPAN){
		time_no_long_move = 0;
		for(Entity &longer : entities){
			if(!longer.is_alive) continue;
			if(longer.type != LONG_TYPE) continue;
			longer.y++;
			int x = longer.x;
			if(longer.y == IMG_H){
				int bowl_width_half = BOWL_WIDTH / 2;
				if(x >= bowl_centre_pos-bowl_width_half && 
				   x <= bowl_centre_pos+bowl_width_half){
				   	add_bowl_width();
				   	longer.is_alive = false;
				   	entity_cnt--;
				}
			}
			if(longer.y > IMG_H){
				longer.is_alive = false;
				entity_cnt--;
			}
		}
	}
	return false; // 不会停止游戏 
}

#endif // LONG_H
