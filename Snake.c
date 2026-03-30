#include"headfile.h"
void SetPos(short x, short y)
{
	HANDLE houtput = NULL;
	houtput = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD pos = { x,y };
	SetConsoleCursorPosition(houtput, pos);
}

void CreatMap()
{
	//setlocale(LC_ALL, "");
	SetPos(0, 0);
	for (short i = 0; i < 58; i += 2)
	{
		wprintf(L"%lc", WALL);
	}
	SetPos(0, 26);
	for (short i = 0; i < 58; i += 2)
	{ 
		wprintf(L"%lc", WALL);
	}
	for (short i = 0; i < 26; i++)
	{
		SetPos(0, i);
		wprintf(L"%lc", WALL);
		SetPos(56, i);
		wprintf(L"%lc", WALL);
	}
	SetPos(0, 28);
}

void HideCursor()
{
	HANDLE houtput = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursor_info = { 0 };
	if (GetConsoleCursorInfo(houtput, &cursor_info)) {
		cursor_info.bVisible = FALSE;
		SetConsoleCursorInfo(houtput, &cursor_info);
	}

}

void CreateWelcome()
{
	SetPos(16, 12);
	printf("欢迎来到贪吃蛇小游戏！");
	SetPos(0, 28);
}

void CreateHelp(void)
{
	SetPos(64, 13);
	printf("  不允许碰墙，不允许碰蛇身。");
	SetPos(66, 14);
	printf("请使用↑↓←→键来控制蛇的移动");
	SetPos(70, 16);
	printf("F1为加速，F2为减速");
	SetPos(60, 18);
	printf("加速食物分值会变大，减速食物分值会变小");
	SetPos(65, 20);
	printf("ESC退出游戏，space暂停游戏");
}

void CreateInstructionPage()
{
	SetPos(15, 10);
	printf("请使用↑↓←→来控制蛇的移动。");
	SetPos(19, 12);
	printf("F1为加速，F2为减速。");
	SetPos(15, 14);
	printf("ESC退出游戏，space暂停游戏");
	SetPos(0, 28);
}

void InitSnake(Snake* p)
{
	SetPos(32, 5);
	SnakeNode* temp = NULL;
	for (int i = 0; i < 5; i++)
	{
		temp = (SnakeNode*)malloc(sizeof(SnakeNode));
		if (temp == NULL) {
			perror("InitSnake()::malloc()");
			return;
		}
		temp->next = NULL;
		temp->front = NULL;
		temp->x = POS_X;
		temp->y = POS_Y;
		if (p->phead == NULL)
		{
			p->phead = temp;
			p->prear = temp;
		}
		else {
			  temp->next=p->phead;
			  p->phead->front = temp;
			  p->phead = temp;
		}
	}
	temp = p->phead;
	while (temp)
	{
		SetPos(temp->x, temp->y);
		wprintf(L"%lc", BODY);
		temp = temp->next;
	}
	p->dir = RIGHT;
	p->score = 0;
	p->game_status = OK;
	p->food_weight = 20;
	p->sleep_time = 250;
	SetPos(0 , 28);
}

void CreateFood(Snake*p)
{
	//srand((unsigned int)time(NULL));
	int x, y;
again:
	x = (rand() % 27 + 1) * 2;
	y = rand() % 25 + 1;
	SnakeNode* temp = p->phead;
	while (temp)
	{
		if (x == temp->x && y == temp->y)
		{
			goto again;
		}
		temp = temp->next;
	}
	SnakeNode* pFood = (SnakeNode*)malloc(sizeof(SnakeNode));
	if (pFood == NULL)
	{
		perror("CreatFood()::malloc()");
		return;
	}
	pFood->front = pFood->next = NULL;
	pFood->x = x;
	pFood->y = y;
	p->pfood = pFood;
	SetPos(pFood->x, pFood->y);
	wprintf(L"%lc", FOOD);
	SetPos(0, 28);
}

void InitGame(Snake* p)
{
	system("mode con cols=105 lines=35");
	system("title 贪吃蛇");
	HideCursor();
	CreateWelcome();
	system("pause");
	system("cls");

	CreateInstructionPage();
	system("pause");
	system("cls");

	CreatMap();
	CreateHelp();
	InitSnake(p);
	CreateFood(p);

	SetPos(0, 28);
	//system("echo ---------------------请按任意键开始游戏--------------&pause>nul");
}

void HeadAppear(Snake*p)
{
	SnakeNode* Newhead = malloc(sizeof(SnakeNode));
	if (Newhead == NULL)
	{
		perror("Newhead()::malloc()");
		return;
	}

	if (p->dir == UP) 
	{
		Newhead->x = p->phead->x;
		Newhead->y = p->phead->y - 1;
	}
	else if (p->dir == DOWN)
	{
		Newhead->x = p->phead->x;
		Newhead->y = p->phead->y+1;
	}
	else if (p->dir == LEFT)
	{
		Newhead->x = p->phead->x-2;
		Newhead->y = p->phead->y;
	}
	else if (p->dir == RIGHT)
	{
		Newhead->x = p->phead->x+2;
		Newhead->y = p->phead->y;
	}
	Newhead->front = NULL;
	Newhead->next = p->phead;
	p->phead->front = Newhead;
	p->phead = Newhead;

	SetPos(Newhead->x, Newhead->y);
	wprintf(L"%lc", BODY);
}

void TailDisappear(Snake* p)
{
	SnakeNode* tail = p->prear;
	SetPos(p->prear->x, p->prear->y);
	printf(" ");
	p->prear = p->prear->front;
	p->prear->next = NULL;
	free(tail);
}

int NextIsFood(Snake*p)
{
	if (p->dir == UP && p->phead->x == p->pfood->x && p->phead->y - 1 == p->pfood->y)
		return 1;
	else if (p->dir == DOWN && p->phead->x == p->pfood->x && p->phead->y + 1 == p->pfood->y)
		return 1;
	else if (p->dir == LEFT && p->phead->x-2 == p->pfood->x && p->phead->y  == p->pfood->y)
		return 1;
	else if (p->dir == RIGHT && p->phead->x+2 == p->pfood->x && p->phead->y == p->pfood->y)
		return 1;
	return 0;
}

void KillByWall(Snake* p)
{
	if (p->phead->x == 0 || p->phead->x == 56 || p->phead->y == 0 || p->phead->y == 26)
	{
		p->game_status = KILL_BY_WALL;
			SetPos(68, 5);
		printf("死了呗");
		SetPos(62, 7);
		printf("--------你的得分是：%3d---------", p->score);
		SetPos(p->phead->x, p->phead->y);
		wprintf(L"%lc", L'×');
	}

}
void KillBySelf(Snake*p)
{
	SnakeNode* temp = p->phead->next;
	while (temp)
	{
		if (temp->x == p->phead->x && temp->y == p->phead->y)
		{
			p->game_status = KILL_BY_SELF;
			SetPos(68, 5);
			printf("死了呗");
			SetPos(62, 7);
			printf("---------你的得分是：%3d--------", p->score);
			SetPos(p->phead->x, p->phead->y);
			wprintf(L"%lc", L'×');
			break;
		}
		temp = temp->next;
	}
}

void Pause()
{
	while (1)
	{
		Sleep(300);
		if (KEY_PRESS(VK_SPACE))
		{
			SetPos(0, 28);
			printf("                                                     ");
			break;
		}
	}
}

void RunGame(Snake*p)
{
	SetPos(0,28);
	//printf("                          ");
	do {
		SetPos(62, 7);
		printf("当前的得分是：%3d", p->score);
		SetPos(78, 7);
		printf("当前的食物的得分是:%2d", p->food_weight);
		if (KEY_PRESS(VK_UP) && p->dir != DOWN)
		{
			p->dir = UP;
		}
		else if (KEY_PRESS(VK_DOWN) && p->dir != UP)
		{
			p->dir = DOWN;
		}
		else if (KEY_PRESS(VK_LEFT) && p->dir != RIGHT)
		{
			p->dir = LEFT;
		}
		else if (KEY_PRESS(VK_RIGHT) && p->dir != LEFT)
		{
			p->dir = RIGHT;
		}
		else if (KEY_PRESS(VK_SPACE))
		{
			SetPos(0, 28);
			printf("------------------请按空格继续游戏-----------------");
			Pause();
		}
		else if (KEY_PRESS(VK_F1))
		{
			if (p->sleep_time > 50)
			{
				p->sleep_time -= 50;
				p->food_weight += 5;
			}
		}
		else if (KEY_PRESS(VK_F2))
		{
			if (p->sleep_time < 400)
			{
				p->sleep_time += 50;
				p->food_weight -= 5;
			}
		}

		if (NextIsFood(p))
		{
			free(p->pfood);
			HeadAppear(p);
			CreateFood(p);
			p->score += p->food_weight;
		}
		else {
			TailDisappear(p);
			HeadAppear(p);
		}

		KillBySelf(p);
		KillByWall(p);
		Sleep(p->sleep_time);

	} while (p->game_status == OK);
	SetPos(0, 28);
}
