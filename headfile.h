#pragma once
#include <stdio.h>
#include<locale.h>
#include<windows.h>
#include<wchar.h>
#include<stdbool.h>
#include<time.h>
#include<stdlib.h>
#define WALL L'墙'
#define BODY L'■'
#define FOOD L'*'  
#define POS_X 24
#define POS_Y 8
#define KEY_PRESS(VK) ((GetAsyncKeyState(VK) & 0x8000) ? 1 : 0)

typedef struct SnakeNode
{
	int x;
	int y;
	struct SnakeNode* next;
	struct SnakeNode* front;
}SnakeNode;

typedef struct Snake
{
	SnakeNode* phead;
	SnakeNode* prear;
	SnakeNode* pfood;
	enum DIRECTION dir;
	enum GAME_STATUS game_status;
	int score;
	int food_weight;
	int sleep_time;
}Snake;


// Use the Windows CONSOLE_CURSOR_INFO structure for cursor control
typedef CONSOLE_CURSOR_INFO Console_Cursor_Info;

enum DIRECTION
{
	UP = 1,
	DOWN,
	LEFT,
	RIGHT
};

enum GAME_STATUS
{
	OK,
	KILL_BY_WALL,
	KILL_BY_SELF,
	END
};

void SetPos(short x, short y);//定位地图
void CreatMap(void);//创建地图的函数
void HideCursor(void);//隐藏光标
void CreateWelcome(void);//创建欢迎界面
void CreateHelp(void);//
void CreateInstructionPage(void);//创建说明界面
void InitSnake(Snake* p);//初始化蛇身
void InitGame(Snake* p);//初始化游戏
void CreateFood(Snake* p);//创建食物
void HeadAppear(Snake* p);//蛇头出现
void TailDisappear(Snake* p);//蛇尾消失
int NextIsFood(Snake* p);//如果下一个是食物 
void KillByWall(Snake* p);//撞墙而死
void KillBySelf(Snake* p);//撞自己而死
void Pause(void);//暂停
void RunGame(Snake* p);//跑游戏










