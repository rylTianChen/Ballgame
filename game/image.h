#ifndef IMAGE_H
#define IMAGE_H

#include<cstring>

char img[IMG_H+10][IMG_W+10];
char spaces[] = "          "; // 10个 
char line[] = "------------"; // 12个 

void init_img(){
	// 清空旧数据
	memset(img, ' ', sizeof(img));
	 
	// 生成边框
	memset(img[0], '#', IMG_W+2); // 顶部边框
	img[0][IMG_W+2] = 0;
	for(int i=1; i<=IMG_H; i++){ // 左右边框
		img[i][0] = img[i][IMG_W+1] = '#';
		img[i][IMG_W+2] = 0;
	}
	memset(img[IMG_H+1], '#', IMG_W+2); // 底部边框
	img[IMG_H+1][IMG_W+2] = 0;
	
	// 绘制碗
	// 此处需要保证数据合法 
	int bowl_width_half = BOWL_WIDTH / 2;
	for(int i = -bowl_width_half; i <= bowl_width_half; i++){
		img[IMG_H][bowl_centre_pos + i] = 'v';
	}
} 
void make_img(){
	init_img(); // 生成边框和碗
	 
	int x, y, type;
	bool is_alive;
	for(Entity entity : entities){
		x = entity.x, y = entity.y;
		is_alive = entity.is_alive;
		type = entity.type;
		if(type == BALL_TYPE){
			if(is_alive && y<=IMG_H) img[y][x] = 'o';
		}else if(type == BOMB_TYPE){
			if(is_alive && y<=IMG_H) img[y][x] = '*';
		}else if(type == COIN_TYPE){
			if(is_alive && y<=IMG_H) img[y][x] = '$';
		}else if(type == LONG_TYPE){
			if(is_alive && y<=IMG_H) img[y][x] = '=';
		}else if(type == BOSS_TYPE){
			if(is_alive && y<=IMG_H) img[y][x] = '@';
		}
	} 
}
void print_img(){
	for(int i=0; i<=IMG_H+1; i++){
		puts(img[i]);
	}
}

void print_game(){
	gotoxy(0, 0);
	if(!boss_active){
		printf("%s 分数: %d 等级：%d %s\n", version, score, level, spaces);
	}else{
		printf("%s boss战 分数：%d 等级：%d %s\n", version, score, level, spaces);
	}
	print_img();
}
extern const int MAX_BOWL_WIDTH;
void instructions(){
    system("cls");
    
    printf("===== %s =====\n", version);
    puts("");
    printf("[实体]\n");
    printf("  o   球      接到 +%d 分，未接到立即结束游戏\n", BALL_SCORE);
    printf("  $   金币    接到 +%d 分\n", COIN_SCORE);
    printf("  =   加长碗  接到碗变宽 2 格，最长 %d 格\n", MAX_BOWL_WIDTH);
    printf("  *   炸弹    接到立即结束游戏\n");
    printf("  @   boss    祝你好运\n");
    puts("");
    printf("[操作]\n");
    printf("  ←  →   左右移动碗\n");
    printf("  A   D    左右移动碗\n");
    printf("  空格     开始 / 暂停 / 继续\n");
    printf("  ESC      退出游戏\n");
    puts("");
    printf("[boss战]\n");
    printf("  分数达到 %d 的倍数，触发boss战\n", BOSS_WAR_SPAN);
    printf("  躲避boss投下的炸弹，等待boss自然掉落\n"); 
    printf("  boss战结束后，继续正常游戏进程\n");
    puts("");
    puts("");
    printf("  按 K 返回游戏\n");
    
    while(true){
        if(KEY_DOWN('K')) break;
        Sleep(FLUSH_SPAN);
    }
    
    system("cls");
	if(!game_started){
		if(first_play){
			printf("%s 按下空格开始游戏\n", version);
			print_img();
		}
		else if(game_over){
			printf("%s 游戏结束 分数：%d 等级：%d\n", version, score, level);
			print_img();
			final_estimate(false);
		}
		// 没有其他情况 
	}else if(game_started){
		if(game_paused){
			printf("%s 游戏暂停 分数：%d 等级：%d\n", version, score, level);
			print_img();
		}
		else{
			printf("%s 分数：%d 等级：%d\n", version, score, level);
			print_img();
		}
	}
	gotoxy(0, IMG_H+3);
	printf("按I查看说明");
}

#endif // IMAGE_H
