#ifndef BOSS_H
#define BOSS_H

int BOSS_MOVE_TIME_SPAN = 400;
int time_no_boss_move;
int BOSS_SAFETY_HEIGHT = 5;
int BOSS_TELEPORT_PROBABILITY = 2;

// Éú³É
Entity make_boss(int x){
	Entity new_boss;
	if(x > 0) new_boss.x = x;
	else{
		new_boss.x = rand() % IMG_W;
		if(new_boss.x == 0) new_boss.x = IMG_W;
	}
	new_boss.y = 0;
	new_boss.is_alive = true;
	new_boss.type = BOSS_TYPE;
	return new_boss;
}
bool summon_boss(bool do_summon, int summon_x = -1){
	bool boss_summoned = try_summon(make_boss(summon_x));
	return boss_summoned;
}

// ÒÆ¶¯
extern void end_boss_war();
void move_boss(){
	time_no_boss_move += FLUSH_SPAN;
	if(time_no_boss_move >= BOSS_MOVE_TIME_SPAN){
		time_no_boss_move = 0;
		for(Entity &boss : entities){
			if(boss.type == BOSS_TYPE){
				boss.y++;
				if(boss.y > IMG_H){
					boss.is_alive = false;
					entity_cnt--;
					end_boss_war();
				}
				
				if(boss.y+BOSS_SAFETY_HEIGHT <= IMG_H){
					if(rand() % BOSS_TELEPORT_PROBABILITY == 0){
 						boss.x = rand() % IMG_W;
						if(boss.x == 0) boss.x = IMG_W;
					} // Ë²ÒÆ 
					for(int i=0; i<BOMB_SUMMON_PROBABILITY*4; i++){
						summon_bomb(true, boss.x, boss.y); // ÈÓÕ¨µ¯ 
					}
				}
			}
		}
	}
} 

#endif // BOSS_H
