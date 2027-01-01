#ifndef BOMB_H
#define BOMB_H

#include"entity.h"

int BOMB_SUMMON_TIME_SPAN = 2000;
int BOMB_SUMMON_PROBABILITY = 5;
int time_no_bomb_summon;
int BOMB_MOVE_TIME_SPAN = 100;
int time_no_bomb_move;

// 初始化
void init_bomb_value(){
	time_no_bomb_summon = 0;
	time_no_bomb_move = 0;
	BOMB_MOVE_TIME_SPAN = 100;
	BOMB_SUMMON_TIME_SPAN = 2000;
	BOMB_SUMMON_PROBABILITY = 5;
}
 
// 生成 
Entity make_bomb(int x, int y){
	Entity new_bomb;
	if(x > 0) new_bomb.x = x;
	else{
		new_bomb.x = rand() % IMG_W;
		if(new_bomb.x == 0) new_bomb.x = IMG_W;
	}
	new_bomb.y = y>0 ? y : 0;
	new_bomb.is_alive = true;
	new_bomb.type = BOMB_TYPE;
	return new_bomb;
}
extern bool boss_active;
bool summon_bomb(bool do_summon, int summon_x = -1, int summon_y = -1){
	bool bomb_summoned = false;
	
	if(!boss_active){
		time_no_bomb_summon += FLUSH_SPAN;
		if(time_no_bomb_summon >= BOMB_SUMMON_TIME_SPAN){
			bool do_bomb_summon = rand()%BOMB_SUMMON_PROBABILITY == 0;
			if(do_bomb_summon && do_summon){
				bomb_summoned = try_summon(make_bomb(summon_x, summon_y));
			}else bomb_summoned = false;
			time_no_bomb_summon = 0;
		}
	}else{
		bool do_bomb_summon = rand()%BOMB_SUMMON_PROBABILITY == 0;
		if(do_bomb_summon && do_summon){
			bomb_summoned = try_summon(make_bomb(summon_x, summon_y));
		}else bomb_summoned = false;
	}
	
	return bomb_summoned;
}
bool move_bomb(){
	bool end_game = false;
	time_no_bomb_move += FLUSH_SPAN;
	if(time_no_bomb_move >= BOMB_MOVE_TIME_SPAN){
		time_no_bomb_move = 0;
		for(Entity &bomb : entities){
			if(!bomb.is_alive) continue;
			if(bomb.type != BOMB_TYPE) continue;
			bomb.y++;
			int x = bomb.x;
			if(bomb.y == IMG_H){
				int bowl_width_half = BOWL_WIDTH / 2;
				if(x >= bowl_centre_pos-bowl_width_half && 
				   x <= bowl_centre_pos+bowl_width_half){
					end_game = true;
					bomb.is_alive = false;
					entity_cnt--;
				}
			}
			if(bomb.y > IMG_H){
				bomb.is_alive = false;
				entity_cnt--;
			}
		}
	}
	return end_game;
}

#endif // BOMB_H
