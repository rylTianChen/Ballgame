#ifndef COIN_H
#define COIN_H

#include"entity.h"

int COIN_SUMMON_TIME_SPAN = 2000;
int COIN_SUMMON_PROBABILITY = 10;
int time_no_coin_summon = 0;
int COIN_MOVE_TIME_SPAN = 200;
int time_no_coin_move = 0; 
int COIN_SCORE = 10;

// 初始化
void init_coin_value(){
	time_no_coin_summon = 0;
	time_no_coin_move = 0;
	COIN_MOVE_TIME_SPAN = 200;
	COIN_SUMMON_TIME_SPAN = 2000;
	COIN_SUMMON_PROBABILITY = 10;
}
 
// 生成 
Entity make_coin(int x){
	Entity new_coin;
	if(x > 0) new_coin.x = x;
	else{
		new_coin.x = rand() % IMG_W;
		if(new_coin.x == 0) new_coin.x = IMG_W;
	}
	new_coin.y = 0;
	new_coin.is_alive = true;
	new_coin.type = COIN_TYPE;
	return new_coin;
}
bool summon_coin(bool do_summon, int summon_x = -1){
	bool coin_summoned = false;
	
	time_no_coin_summon += FLUSH_SPAN;
	if(time_no_coin_summon >= COIN_SUMMON_TIME_SPAN){
		bool do_coin_summon = rand() % COIN_SUMMON_PROBABILITY == 0;
		if(do_summon && do_coin_summon){
			coin_summoned = try_summon(make_coin(summon_x));
		}else coin_summoned = false;
		time_no_coin_summon = 0;
	}
	
	return coin_summoned;
}

// 移动 
bool move_coin(){
	time_no_coin_move += FLUSH_SPAN;
	if(time_no_coin_move >= COIN_MOVE_TIME_SPAN){
		time_no_coin_move = 0;
		for(Entity &coin : entities){
			if(!coin.is_alive) continue;
			if(coin.type != COIN_TYPE) continue;
			coin.y++;
			int x = coin.x;
			if(coin.y == IMG_H){
				int bowl_width_half = BOWL_WIDTH / 2;
				if(x >= bowl_centre_pos-bowl_width_half && 
				   x <= bowl_centre_pos+bowl_width_half){
				   	score += COIN_SCORE;
				   	coin.is_alive = false;
				   	entity_cnt--;
				}
			}
			if(coin.y > IMG_H){
				coin.is_alive = false;
				entity_cnt--;
			}
		}
	}
	return false; // 不会停止游戏 
}

#endif // COIN_H
