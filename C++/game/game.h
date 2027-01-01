#ifndef GAME_H
#define GAME_H

#include<ctime>

// 游戏相关变量 
char version[] = "Ballgame 4.0.1";
const int IMG_H = 25;
const int IMG_W = 35;
const int FLUSH_SPAN = 25;
bool game_started = false;
bool game_paused = false;
bool game_over = false; 
bool first_play = true;
int score = 0, level = 0;
bool boss_active = false;

extern void init_value();
void start_game(){
	game_started = true;
	game_paused = false; 
	game_over = false;
	first_play = false;
	init_value();
}
extern char spaces[];
void pause_game(){
	game_paused = true;
	gotoxy(0, 0);
	printf("%s 游戏暂停 分数：%d 等级：%d", version, score, level);
	printf("%s", spaces);
}
void continue_game(){
	game_paused = false; 
}

constexpr int MIN_MOVE_TIME_SPAN = 50;
constexpr int MIN_SUMMON_TIME_SPAN = 400;
extern int BOWL_MOVE_TIME_SPAN;
void improve_difficulty(){
constexpr int LEVEL_SPAN = 20;
	while((level+1)*LEVEL_SPAN <= score){
		level++;
		if(BALL_MOVE_TIME_SPAN-FLUSH_SPAN >= MIN_MOVE_TIME_SPAN){
			BALL_MOVE_TIME_SPAN -= FLUSH_SPAN;
		}if(BALL_SUMMON_TIME_SPAN-(FLUSH_SPAN<<3) >= MIN_SUMMON_TIME_SPAN){
			BALL_SUMMON_TIME_SPAN -= FLUSH_SPAN<<3;
		}if(BOMB_MOVE_TIME_SPAN-FLUSH_SPAN >= MIN_MOVE_TIME_SPAN){
			BOMB_MOVE_TIME_SPAN -= FLUSH_SPAN;
		}if(BOMB_SUMMON_TIME_SPAN-(FLUSH_SPAN<<3) >= MIN_SUMMON_TIME_SPAN){
			BOMB_SUMMON_TIME_SPAN -= FLUSH_SPAN<<3;
		}if(COIN_MOVE_TIME_SPAN-FLUSH_SPAN >= MIN_MOVE_TIME_SPAN){
			COIN_MOVE_TIME_SPAN -= FLUSH_SPAN;
		}if(COIN_SUMMON_TIME_SPAN-(FLUSH_SPAN<<3) >= MIN_SUMMON_TIME_SPAN){
			COIN_SUMMON_TIME_SPAN -= FLUSH_SPAN<<3;
		}if(LONG_MOVE_TIME_SPAN-FLUSH_SPAN >= MIN_MOVE_TIME_SPAN){
			LONG_MOVE_TIME_SPAN -= FLUSH_SPAN;
		}if(LONG_SUMMON_TIME_SPAN-(FLUSH_SPAN<<3) >= MIN_SUMMON_TIME_SPAN){
			LONG_SUMMON_TIME_SPAN -= FLUSH_SPAN<<3;
		}if(BOWL_MOVE_TIME_SPAN-(FLUSH_SPAN) >= MIN_MOVE_TIME_SPAN){
			BOWL_MOVE_TIME_SPAN -= FLUSH_SPAN;
		}
	}		
}

constexpr int BOSS_WAR_SPAN = 100;
int boss_war_level = 0;
void start_boss_war(){
	if((boss_war_level+1)*BOSS_WAR_SPAN <= score){
		boss_war_level++;
		
		// 开启boss战
		clear_entities();
		summon_boss(true);
		boss_active = true; 
	}
}
void end_boss_war(){
	boss_active = false;
}

extern void move_bowl();
extern void make_img();
bool handle_game(){
    bool end_game = false;
    
    if(!boss_active){ // 不在boss战阶段 
		bool summoned = false;
	    summoned |= summon_long(!summoned); // !summoned == true
	    summoned |= summon_coin(!summoned);
	    summoned |= summon_ball(!summoned);
	    // 球、金币、加长碗速度相同，同时生成可能画面叠加
		// 故不允许同时生成球、金币、加长碗 
	    
	    summon_bomb(true); // 炸弹速度更快，可以与其他实体同时生成 
	    
	    improve_difficulty();
	    start_boss_war(); 
	}else move_boss();
    move_bowl();
    end_game |= move_ball();
    end_game |= move_bomb();
    end_game |= move_coin();
    end_game |= move_long();
    
    make_img();
    
    return end_game;
}

extern int time_no_bowl_move;
extern void init_img();
extern void init_bowl_value();
void init_value(){// 还原数据
	clear_entities();
	init_ball_value();
	init_bomb_value();
	init_coin_value();
	init_long_value();
	init_bowl_value();
	
	score = 0, level = 0;
	boss_war_level = 0; 
	read_highest_score();
	
	init_img();
}

extern void print_img();
void init_game(){
	srand(time(0));
	hide_cursor();
	printf("%s 按下空格开始游戏\n", version);
	init_img();
	print_img();
	puts("按I查看说明");
	init_value(); 
}

extern char spaces[], line[]; 
void final_estimate(bool first_used){
	if(score > highest_score) highest_score = score;
	if(first_used) write_highest_score();
	
	gotoxy(0, 0);
	printf("%s 游戏结束 分数：%d 等级：%d", version, score, level);
	puts(spaces);
	
	gotoxy(IMG_W/2 - 6, 4); printf("%s", line);
	if(first_used) gotoxy(IMG_W/2 - 6, 5); printf("%s", spaces); 
	gotoxy(IMG_W/2 - 6, 5); printf("分数：%d", score);
	if(first_used) gotoxy(IMG_W/2 - 6, 6); printf("%s", spaces);
	gotoxy(IMG_W/2 - 6, 6); printf("最高分数：%d", highest_score);
	gotoxy(IMG_W/2 - 6, 7); printf("%s", line);
}

#endif // GAME_H
