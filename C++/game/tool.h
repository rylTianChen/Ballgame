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
bool KEY_DOWN(auto vk){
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
