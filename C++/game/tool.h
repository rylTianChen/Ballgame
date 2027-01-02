#ifndef TOOL_H
#define TOOL_H

#include<windows.h>

// 控制台相关函数
void hide_cursor() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    GetConsoleCursorInfo(hOut, &cci);
    cci.bVisible = FALSE;   // 隐藏光标
    SetConsoleCursorInfo(hOut, &cci);
} 
void gotoxy(int x, int y) {
    COORD pos = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

// 控制台是否在前台
// GetAsyncKeyState 读的是"全局"按键状态：控制台被别的窗口盖住时，
// 你在别的程序里按方向键，游戏照样会响应。这里读控制台自己的焦点事件
// （FOCUS_EVENT）判断前后台，不在前台就直接视为"没按键"。
bool console_in_foreground(){
	static bool inited = false;
	static bool focused = true;            // 启动时先当作在前台
	HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
	if(hIn == INVALID_HANDLE_VALUE) return focused;

	if(!inited){                           // 打开窗口事件，才会收到 FOCUS_EVENT
		inited = true;
		DWORD mode = 0;
		if(GetConsoleMode(hIn, &mode))
			SetConsoleMode(hIn, mode | ENABLE_WINDOW_INPUT);
	}

	DWORD cnt = 0;
	if(!GetNumberOfConsoleInputEvents(hIn, &cnt) || cnt == 0) return focused;

	INPUT_RECORD rec[32];                  // 队列里的记录只用来取焦点，读完即丢
	DWORD got = 0;
	while(cnt > 0){
		DWORD want = (cnt > 32) ? 32 : cnt;
		if(!ReadConsoleInput(hIn, rec, want, &got)) break;
		for(DWORD i = 0; i < got; i++){
			if(rec[i].EventType == FOCUS_EVENT){
				focused = (rec[i].Event.FocusEvent.bSetFocus != 0);
			}
		}
		cnt = (cnt > got) ? (cnt - got) : 0;
	}
	return focused;
}

bool KEY_DOWN(auto vk){
	if(!console_in_foreground()) return false;   // 不在前台：不算按下
	return (GetAsyncKeyState(vk) & 0x8000) ? true : false;
} 

// 历史最高分相关变量、函数
int highest_score = 0;
char HIGHSCORE_FILE[] = "save/highscore.dat"; // 存档文件名 
char SCORE_MAGIC[4] = {'B', 'G', 'H', 'S'}; // 魔数 
constexpr int CRYPTO_KEY = 0x5A3C9E17; // 密钥 
void read_highest_score(){
	CreateDirectoryA("save", NULL);
	
	FILE *fp = fopen(HIGHSCORE_FILE, "rb"); // 二进制读入
	if(fp == NULL) return; // 文件不存在 
	
	char magic[4]; // 读取到的魔数 
	int enc; // 密文
	highest_score = 0;
	if(fread(magic, sizeof(char), 4, fp) == 4 && // 读取魔数成功
	   memcmp(magic, SCORE_MAGIC, 4) == 0 && // 魔数匹配
	   fread(&enc, sizeof(int), 1, fp) == 1){ // 分数读取成功 
		highest_score = enc ^ CRYPTO_KEY;
	}
	
	fclose(fp);
}
void write_highest_score(){
	CreateDirectoryA("save", NULL);
	FILE *fp = fopen(HIGHSCORE_FILE, "wb");
	if(fp == NULL) return;
	
	fwrite(SCORE_MAGIC, sizeof(char), 4, fp); // 写入魔数
	int enc = highest_score ^ CRYPTO_KEY; // 计算密文
	fwrite(&enc, sizeof(int), 1, fp); // 写入加密分数
	
	fclose(fp); 
}

#endif // TOOL_H

