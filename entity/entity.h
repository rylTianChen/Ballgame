#ifndef ENTITY_H
#define ENTITY_H

extern const int IMG_W;
extern const int IMG_H;
extern const int FLUSH_SPAN;
extern int score;

// 实体结构体 
constexpr int NONE_TYPE = -10;
constexpr int BALL_TYPE = 101;
constexpr int BOMB_TYPE = 102;
constexpr int COIN_TYPE = 103;
constexpr int LONG_TYPE = 104;
constexpr int BOSS_TYPE = 105;
struct Entity{
	int type;
	int x, y; // 实体坐标 
	bool is_alive;
};

// 实体相关 
constexpr int MAX_ENTITY_NUM = 10;
int entity_cnt = 0;
Entity entities[MAX_ENTITY_NUM+10];
int entity_list_pos;
bool try_summon(Entity entity){
	if(entity_cnt >= MAX_ENTITY_NUM) return false;
	
	while(entities[entity_list_pos].is_alive){
		entity_list_pos++;
		if(entity_list_pos > MAX_ENTITY_NUM) entity_list_pos = 1;
	}
	
	entities[entity_list_pos] = entity;
	entity_cnt++;
	return true;
}
void clear_entities(){
	entity_cnt = 0;
	entity_list_pos = 1;
	for(Entity &entity : entities){
		entity.x = entity.y = 0;
		entity.is_alive = false;
		entity.type = NONE_TYPE;
	}
} 

#endif // ENTITY_H
