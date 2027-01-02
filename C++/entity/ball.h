#ifndef BALL_H
#define BALL_H

#include"entity.h"
#include<random>

int BALL_SUMMON_TIME_SPAN = 2000;
int time_no_ball_summon = 0;
int BALL_MOVE_TIME_SPAN = 200;
int time_no_ball_move = 0;
int BALL_SCORE = 5;

extern int bowl_centre_pos;
extern int BOWL_WIDTH;

// 初始化
void init_ball_value(){
	time_no_ball_summon = 0;
	time_no_ball_move = 0;
	BALL_MOVE_TIME_SPAN = 200;
	BALL_SUMMON_TIME_SPAN = 2000;
} 

// 生成 
Entity make_ball(int x){
	Entity new_ball;
	if(x > 0) new_ball.x = x;
	else{
		new_ball.x = rand() % IMG_W;
		if(new_ball.x == 0) new_ball.x = IMG_W;
	}
	new_ball.y = 0;
	new_ball.is_alive = true;
	new_ball.type = BALL_TYPE;
	return new_ball;
}
bool summon_ball(bool do_summon, int summon_x = -1){
	bool ball_summoned = false;
	
	time_no_ball_summon += FLUSH_SPAN;
	if(time_no_ball_summon >= BALL_SUMMON_TIME_SPAN){
		if(do_summon) ball_summoned = try_summon(make_ball(summon_x));
		time_no_ball_summon = 0;
	}
	
	return ball_summoned;
}

// 移动 
bool move_ball(){
	bool end_game = false;
	time_no_ball_move += FLUSH_SPAN;
	if(time_no_ball_move >= BALL_MOVE_TIME_SPAN){
		time_no_ball_move = 0;
		for(Entity &ball : entities){
			if(!ball.is_alive) continue;
			if(ball.type != BALL_TYPE) continue;
			ball.y++;
			int x = ball.x;
			if(ball.y == IMG_H){
				int bowl_width_half = BOWL_WIDTH / 2;
				if(x >= bowl_centre_pos-bowl_width_half && 
				   x <= bowl_centre_pos+bowl_width_half){
					score += BALL_SCORE;
					ball.is_alive = false;
					entity_cnt--;
				}
			}
			if(ball.y > IMG_H){
				ball.is_alive = false;
				entity_cnt--;
				end_game = true;
			}
		}
	}
	return end_game;
}

#endif // BALL_H
