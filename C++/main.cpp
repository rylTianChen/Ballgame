#include<cstdio>

#include"entity/entity_headers.h"
#include"game/game_headers.h"

int main(int argc, char** argv){	
	init_game();
	
	while(true){
		// 窗口不在前台：既不读按键，也不推进游戏。
		// 这样在别的程序里按方向键不会影响游戏，切回来时接着玩，
		// 不会因为"离开一会儿"而被漏掉的球判负。
		// 想让它在后台继续跑（但不响应按键），删掉下面这 4 行即可。
		if(!console_in_foreground()){
			Sleep(FLUSH_SPAN);
			continue;
		}
		
		if(KEY_DOWN(VK_SPACE)){
			if(!game_started) start_game();
			else{
				if(!game_paused) pause_game();
				else continue_game();
			}
			while(KEY_DOWN(VK_SPACE)) Sleep(10); // 松手检测 
		}
		if(KEY_DOWN(VK_ESCAPE)) break; // 退出游戏 
		if(KEY_DOWN('I')) instructions();
		
		if(game_started && !game_paused){ // 运行游戏 
			game_over = handle_game();
			print_game();
		}
		if(game_over){
			if(game_started){
				game_started = false;
				final_estimate(true);
			}
		}
		Sleep(FLUSH_SPAN);
	}
	final_estimate(true); // 记录最高分 
	
	return 0;
}

