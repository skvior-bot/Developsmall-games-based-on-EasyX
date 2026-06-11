#include <iostream>
#include <graphics.h>
#include <conio.h>
#include <ctime>
#include <tuple>
#include <cmath>

const int board_width = 1000;
const int board_heigth = 600;
const int width = 50;
const int heigth = 30;
const int ratio = board_width / width;

enum eDirection
{
	UP = 0,
	DOWN,
	LEFT,
	RIGHT,
	STOP
};
enum eDifficulty
{
	easy = 0,	//AI行动逻辑单一	AI会在玩家有一定长度时生成（4）
	normal,		//AI行动逻辑加强 AI会在玩家有一定长度时生成（2）
	hard		//AI数量会在玩家分数到一定程度是增加 AI会开局生成
};

eDifficulty difficulty = normal;	//游戏难度
std::string running = "player";		//看当前谁在行动
bool is_end = false;
int board_date[width][heigth] = {0}; //看棋盘各个位置的元素
ExMessage msg;

//玩家
eDirection player_dir = STOP;
int player_x;
int player_y;
int player_tail_x[width * heigth], player_tail_y[width * heigth];
int player_tail_length = 0;
const int score_max = 100000;
int score = 0;
int score_base = 100; //得分基数(一次加多少分)

//ai
int ai_num = 0;	//ai的数量
eDirection ai_dir = STOP;
int ai_x;
int ai_y;
int ai_tail_x[width * heigth], ai_tail_y[width * heigth];
int ai_tail_length = 0;

//item
const int item_max_num = 3;	//道具最大数量
int item_num = 0; //道具数量
int item_x[item_max_num], item_y[item_max_num];

//生成单格物品（蛇头，道具）
void CreatObjects(int* x_point, int* y_point)
{
	while (1)
	{
		srand(time(0));	//随机数
		*x_point = rand() % width;	//0-49
		*y_point = rand() % heigth;	//0-29

		if (board_date[*x_point][*y_point] != 0)
			continue;
		
		board_date[*x_point][*y_point] = 1;
		break;
	}

}

//根据头部的方向 改变尾部的坐标（上：y-1 下：y+1 左：x-1 右：x+1 ）
std::tuple<int, int> ChangeTailforDir(eDirection dir)
{
	int temp_x = 0, temp_y = 0;
	switch (dir)
	{
	case UP:
		temp_y++;
		break;
	case DOWN:
		temp_y--;
		break;
	case LEFT:
		temp_x++;
		break;
	case RIGHT:
		temp_x--;
		break;
	default:
		break;
	}

	return std::make_tuple(temp_x, temp_y);
}

//生成蛇尾
void CreatTail(int* x_point, int* y_point, eDirection* dir_point, int tail_x[], int tail_y[], int* tail_length_point)
{
	while (1)
	{
		//防止越界
		if ((*y_point == 0 || board_date[*x_point][*y_point - 1] != 0) &&
			(*y_point == heigth - 1 || board_date[*x_point][*y_point + 1] != 0) &&
			(*x_point == 0 || board_date[*x_point - 1][*y_point] != 0) &&
			(*x_point == width - 1 || board_date[*x_point + 1][*y_point] != 0))
		{
			board_date[*x_point][*y_point] = 0;
			CreatObjects(x_point, y_point);
			continue;
		}

		//选择头部方向
		(*tail_length_point)++;
		srand(time(0));
		*dir_point = eDirection(rand() % 4);

		std::tuple<int, int> temp = ChangeTailforDir(*dir_point);
		tail_x[0] = *x_point + std::get<0>(temp);
		tail_y[0] = *y_point + std::get<1>(temp);
		board_date[tail_x[0]][tail_y[0]] = 1;

		break;
	}

}

//生成蛇（随机坐标）
void CreatSnack(int* x_point, int* y_point, eDirection* dir_point, int tail_x[], int tail_y[], int* tail_length_point)
{
	//头
	CreatObjects(x_point, y_point);

	//尾巴
	CreatTail(x_point, y_point, dir_point, tail_x, tail_y, tail_length_point);
}

//生成玩家
void CreatPlayer()
{
	//头
	player_x = width / 2 - 1;
	player_y = heigth / 2 - 1;
	board_date[player_x][player_y] = 1;

	//身体
	player_tail_length++;
	player_tail_x[0] = width / 2 - 1;
	player_tail_y[0] = heigth / 2;
	board_date[player_tail_x[0]][player_tail_y[0]] = 1;

}

//生成AI
void CreatAI()
{
	CreatSnack(&ai_x, &ai_y, &ai_dir, ai_tail_x, ai_tail_y, &ai_tail_length);
	ai_num++;
}

//生成道具
void CreatItems(int index)
{
	CreatObjects(&item_x[index], &item_y[index]);
	board_date[item_x[index]][item_y[index]] = 2;	//道具数字
	item_num++;
}

//道具生成逻辑
void CreatItemsLogic()
{
	if(item_num == 0)
		CreatItems(item_num);

	if (score > score_max / 2 && item_num == 1)
		CreatItems(item_num);

}

//计算前一格的坐标 过界需要特殊处理（ 0 上 29 下 0 左 49 右 ）
std::tuple<int, int> FrontPosition(int x, int y, eDirection dir)
{
	int front_x = x;
	int front_y = y;
	switch (dir)
	{
	case UP:
		if (front_y == 0)
			front_y = heigth - 1;
		else
			front_y--;
		break;
	case DOWN:
		if (front_y == heigth - 1)
			front_y = 0;
		else
			front_y++;
		break;
	case LEFT:
		if (front_x == 0)
			front_x = width - 1;
		else
			front_x--;
		break;
	case RIGHT:
		if (front_x == width - 1)
			front_x = 0;
		else
			front_x++;
		break;
	default:
		break;
	}

	return std::make_tuple(front_x, front_y);
}

//计算两个物品之间的相对距离（格子数）	需要考虑穿墙
std::tuple<int, int, int> CalculateAbsDistance(int x1, int y1, int x2, int y2)
{
	int abs_x = abs(x1 - x2);
	int abs_y = abs(y1 - y2);

	if (abs_x > width / 2)
		abs_x = width - abs_x;

	if (abs_y > heigth / 2)
		abs_y = heigth - abs_y;

	return std::make_tuple(abs_x + abs_y, abs_x, abs_y);
}

//算出离AI最近的道具位置
std::tuple<int, std::tuple<int, int, int>> NearestItemPosition()
{
	std::tuple<int, int, int> abs = CalculateAbsDistance(ai_x, ai_y, item_x[0], item_y[0]);
	int index = 0;
	for (int i = 1; i < item_num; i++)
	{
		std::tuple<int, int, int> temp = CalculateAbsDistance(ai_x, ai_y, item_x[i], item_y[i]);
		if (std::get<0>(abs) > std::get<0>(temp))
		{
			index = i;
			abs = temp;
		}

	}

	return std::make_tuple(index, abs);
}

//交换两个数
void Swap(int* x_point, int* y_point)
{
	int temp = *x_point;
	*x_point = *y_point;
	*y_point = temp;
}
void Swap(eDirection* x_point, eDirection* y_point)
{
	eDirection temp = *x_point;
	*x_point = *y_point;
	*y_point = temp;
}
void Swap(std::tuple<int, int>* x_point, std::tuple<int, int>* y_point)
{
	std::tuple<int, int> temp = *x_point;
	*x_point = *y_point;
	*y_point = temp;
}

//检测两个方向是否反向
bool IsReverse(eDirection dir ,eDirection oth_dir)
{
	if (dir == UP && oth_dir == DOWN)
		return true;
	if (dir == DOWN && oth_dir == UP)
		return true;
	if (dir == LEFT && oth_dir == RIGHT)
		return true;
	if (dir == RIGHT && oth_dir == LEFT)
		return true;

	return false;
}

//跟踪 避让障碍物 方向不能反向输入(上不能下 下不能上 左右同理)
void FollowObjects(int target_x, int target_y)
{
	//计算移动后的相对距离
	std::tuple<int, int> ai_front[4];	//坐标
	eDirection mov_dir[4];				//方向
	int mov_dis[4];					//距离
	for (int i = 0; i < 4; i++)
	{
		ai_front[i] = FrontPosition(ai_x, ai_y, eDirection(i));
		mov_dir[i] = eDirection(i);
		mov_dis[i] = std::get<0>(CalculateAbsDistance(std::get<0>(ai_front[i]), std::get<1>(ai_front[i]), target_x, target_y));
	}

	//距离从小到大排序
	for (int i = 0; i < 3; i++)
	{
		for (int k = i + 1; k < 4; k++)
		{
			if (mov_dis[i] > mov_dis[k])
			{
				Swap(&ai_front[i], &ai_front[k]);
				Swap(&mov_dir[i], &mov_dir[k]);
				Swap(&mov_dis[i], &mov_dis[k]);
			}

		}

	}

	//选择距离最小的方向 满足该位置无其他物品（除了道具） 方向无反向输入
	for (int i = 0; i < 4; i++)
	{
		//检测该位置是否有障碍物
		if (board_date[std::get<0>(ai_front[i])][std::get<1>(ai_front[i])] == 1)
			continue;
		else
		{
			//检测是否反向
			if (IsReverse(ai_dir, mov_dir[i]))
				continue;

			ai_dir = mov_dir[i];
			break;
		}

	}

}

//AI逻辑判断（确定移动方向）
void AiLogic()
{
	running = "ai";

	//确定是否是暂停状态
	if (player_dir == STOP)
	{
		ai_dir = STOP;
		return;
	}

	//确定是否需要生成AI
	if (ai_num == 0)
	{
		switch (difficulty)
		{
		case easy:
			if (player_tail_length == 5)
				CreatAI();
			else
				return;
			break;
		case normal:
			if (player_tail_length == 3)
				CreatAI();
			else
				return;
			break;
		case hard:
			if (player_tail_length == 2)
				CreatAI();
			else
				return;
			break;
		default:
			break;
		}

	}

	//判断AI到玩家与道具之间距离
	std::tuple<int, int> player_front = FrontPosition(player_x, player_y, player_dir);
	int player_front_x = std::get<0>(player_front);
	int player_front_y = std::get<1>(player_front);
	std::tuple<int, int, int> player_abs = CalculateAbsDistance(ai_x, ai_y, player_front_x, player_front_y);

	std::tuple<int, std::tuple<int, int, int>> item = NearestItemPosition();
	int index = std::get<0>(item);
	std::tuple<int, int, int> item_abs = std::get<1>(item);

	//决定方向 根据难度选择策略 跟踪道具 跟踪玩家
	switch (difficulty)
	{
	case easy:
		FollowObjects(item_x[index], item_y[index]);
		break;
	case normal:
		if (std::get<0>(player_abs) <= 1)
			FollowObjects(player_front_x, player_front_y);
		else
			FollowObjects(item_x[index], item_y[index]);
		break;
	case hard:
		if (std::get<0>(player_abs) <= 1)
			FollowObjects(player_front_x, player_front_y);
		else
			FollowObjects(item_x[index], item_y[index]);
		break;
	}

}

//检测输入
void CheckInput()
{
	if (_kbhit())
	{
		switch (_getch())
		{
		case 'w':
		case 72:
			if (player_dir != DOWN)
				player_dir = UP;
			break;
		case 's':
		case 80:
			if (player_dir != UP && player_dir != STOP)
				player_dir = DOWN;
			break;
		case 'a':
		case 75:
			if (player_dir != RIGHT)
				player_dir = LEFT;
			break;
		case 'd':
		case 77:
			if (player_dir != LEFT)
				player_dir = RIGHT;
			break;
		case 27:
			is_end = true;
			break;
		default:
			break;
		}

	}

}

//移动
void Move(int* x_point, int* y_point, eDirection dir, int tail_x[], int tail_y[], int tail_length)
{
	//尾巴
	if (dir != STOP)
	{
		int prev_x1 = tail_x[0];
		int prev_y1 = tail_y[0];
		int prev_x2 = 0;
		int prev_y2 = 0;

		tail_x[0] = *x_point;
		tail_y[0] = *y_point;
		for (int i = 1; i < tail_length; i++)
		{
			prev_x2 = tail_x[i];
			prev_y2 = tail_y[i];
			tail_x[i] = prev_x1;
			tail_y[i] = prev_y1;
			prev_x1 = prev_x2;
			prev_y1 = prev_y2;
		}

		//清除尾巴残留的数据
		board_date[prev_x1][prev_y1] = 0;

	}

	//头
	switch (dir)
	{
	case UP:
		(*y_point)--;
		break;
	case DOWN:
		(*y_point)++;
		break;
	case LEFT:
		(*x_point)--;
		break;
	case RIGHT:
		(*x_point)++;
		break;
	default:
		break;
	}
	board_date[*x_point][*y_point] = 1;


}

//超过边界
void OverBoundary(int* x_point, int* y_point)
{
	if (*x_point < 0)
		*x_point = width - 1;
	else if (*x_point >= width)
		*x_point = 0;
	else if (*y_point < 0)
		*y_point = heigth - 1;
	else if (*y_point >= heigth)
		*y_point = 0;
}

//得分
void GetScore(int x, int y)
{
	if (player_x != ai_x || player_y != ai_y)
	{
		if (x == player_x && y == player_y)
		{
			score += score_base;
			score_base *= 2;
		}
		else
		{
			score_base = 100;
		}

	}

}

//拾取道具
void GetItems(int x, int y, eDirection dir, int tail_x[], int tail_y[], int* tail_length_point)
{
	for (int i = 0; i < item_num; i++)
	{
		if (x == item_x[i] && y == item_y[i])
		{
			//头部数字
			board_date[x][y] = 1;

			//得分
			GetScore(x, y);

			//长尾巴
			(*tail_length_point)++;
			std::tuple<int, int> temp = ChangeTailforDir(dir);
			tail_x[*tail_length_point - 1] = tail_x[*tail_length_point - 2] + std::get<0>(temp);
			tail_y[*tail_length_point - 1] = tail_y[*tail_length_point - 2] + std::get<1>(temp);
			board_date[tail_x[*tail_length_point - 1]][tail_y[*tail_length_point - 1]] = 1;

			//重新生成道具
			item_num--;
			CreatItems(i);

			return;
		}

	}

}

//检测分数是否满足胜利条件
bool CheckScore()
{
	if (score >= score_max)
		return true;

	return false;
}

//吃完道具长出来的身体刚好撞到其他人的头
bool IsSpecialCollision()
{
	if (running == "player")
	{
		if (player_tail_x[player_tail_length - 1] == ai_x
			&& player_tail_y[player_tail_length - 1] == ai_y)
			return true;

	}
	else
	{
		if (ai_tail_x[ai_tail_length - 1] == player_x
			&& ai_tail_y[ai_tail_length - 1] == player_y)
			return true;

	}

	return false;
}

//碰撞检测
bool IsCollision(int x, int y, int tail_x[], int tail_y[], int tail_length)
{
	//与自己身体发生碰撞
	for (int i = 0; i < tail_length; i++)
	{
		if (x == tail_x[i] && y == tail_y[i])
			return true;

	}

	//与他人发生碰撞
	//头部
	if (player_x == ai_x && player_y == ai_y)
		return true;

	//身体
	if (x == player_x && y == player_y)
	{
		for (int i = 0; i < ai_tail_length; i++)
		{
			if (player_x == ai_tail_x[i] && player_y == ai_tail_y[i])
				return true;

		}	

	}
	else if (x == ai_x && y == ai_y)
	{
		for (int i = 0; i < player_tail_length; i++)
		{
			if (ai_x == player_tail_x[i] && ai_y == player_tail_y[i])
				return true;

		}

	}

	return false;
}

//游戏是否结束
bool IsGameOver(int x, int y, int tail_x[], int tail_y[], int tail_length)
{
	//分数满足条件
	if (running == "player" && CheckScore())
		return true;

	//吃完道具长出来的身体刚好撞到其他人的头
	if (IsSpecialCollision())
		return true;

	//检测碰撞
	if (IsCollision(x, y, tail_x, tail_y, tail_length))
	{
		if (running == "player")
			running = "ai";
		else
			running = "player";

		return true;
	}

	return false;
}

//显示游戏结束时的信息
void ShowLastMessage()
{
	if (running == "player")
		MessageBox(GetHWnd(), _T("你赢了"), _T("游戏结束"), MB_OK);
	else
		MessageBox(GetHWnd(), _T("你输了"), _T("游戏结束"), MB_OK);
	
}

//大致运行逻辑
void Logic(int* x_point, int* y_point, eDirection dir, int tail_x[], int tail_y[], int* tail_length_point)
{
	//移动
	Move(x_point, y_point, dir, tail_x, tail_y, *tail_length_point);

	//超过边界
	OverBoundary(x_point, y_point);

	//得到道具
	GetItems(*x_point, *y_point, dir, tail_x, tail_y, tail_length_point);

	//游戏结束条件判定
	if (IsGameOver(*x_point, *y_point, tail_x, tail_y, *tail_length_point))
	{
		is_end = true;
		ShowLastMessage();
		return;
	}

}

//绘制开始背景
void DrawStartBackgroud()
{
	setfillcolor(RGB(96, 96, 96));
	solidrectangle(0, 0, board_width, board_heigth);
}

//设置字体类型
void SetFontType(LOGFONT font, int font_height, std::tuple<int, int, int> color)
{
	setbkmode(TRANSPARENT);
	font.lfHeight = font_height;
	settextcolor(RGB(std::get<0>(color), std::get<1>(color), std::get<2>(color)));
	_tcscpy_s(font.lfFaceName, _T("黑体"));
	font.lfQuality = ANTIALIASED_QUALITY;
	settextstyle(&font);
}

//绘制标题
void DrawTitle()
{
	LOGFONT title;
	gettextstyle(&title);
	std::tuple<int, int, int> title_color = { 255, 255, 255 };
	SetFontType(title, 90, title_color);
	outtextxy(350, 50, _T("贪吃蛇"));
}

//绘制开始按钮
void DrawStartButton(std::tuple<int, int, int> button_color)
{
	LOGFONT Button;
	gettextstyle(&Button);
	SetFontType(Button, 34, button_color);
	setfillcolor(RGB(64, 64, 64));
	solidroundrect(250, 350, 400, 450, 50, 50);
	outtextxy(258, 385, _T("开始游戏"));
}

//绘制退出按钮
void DrawExitButton(std::tuple<int, int, int> button_color)
{
	LOGFONT Button;
	gettextstyle(&Button);
	SetFontType(Button, 34, button_color);
	setfillcolor(RGB(64, 64, 64));
	solidroundrect(600, 350, 750, 450, 50, 50);
	outtextxy(608, 385, _T("退出游戏"));
}

//绘制开始界面
void DrawStartScreen()
{
	DrawStartBackgroud();
	DrawTitle();
	std::tuple<int, int, int> button_color = { 224, 224, 224 };
	DrawStartButton(button_color);
	DrawExitButton(button_color);
}

//绘制难度选择菜单
void DrawDifficultyMenu()
{


}

//在开难度选择菜单运行
void RunInDifficultyMenu()
{


}

//在开始界面运行
void RunInStartScreen()
{
	while (1)
	{
		peekmessage(&msg);
		if (msg.message == WM_MOUSEMOVE)
		{
			std::tuple<int, int, int> start_button_color = { 224, 224, 224 };
			std::tuple<int, int, int> exit_button_color = { 224, 224, 224 };
			if ((msg.x >= 250 && msg.x <= 400) && (msg.y >= 350 && msg.y <= 450))
				start_button_color = { 255, 102, 102 };

			if ((msg.x >= 600 && msg.x <= 750) && (msg.y >= 350 && msg.y <= 450))
				exit_button_color = { 255, 102, 102 };

			DrawStartButton(start_button_color);
			DrawExitButton(exit_button_color);
			
		}

		if (msg.message == WM_LBUTTONDOWN)
		{
			//开始按钮
			if ((msg.x >= 250 && msg.x <= 400) && (msg.y >= 350 && msg.y <= 450))
			{
				DrawDifficultyMenu();
				RunInDifficultyMenu();
				return;
			}

			//退出按钮
			if ((msg.x >= 600 && msg.x <= 750) && (msg.y >= 350 && msg.y <= 450))
			{
				is_end = true;
				return;
			}

		}

	}

}

//绘制背景
void DrawBackgroud()
{
	setfillcolor(RGB(64, 64, 64));
	solidrectangle(0, 0, board_width, board_heigth);
}

//绘制棋盘 50*30
void DrawBoard()
{
	setlinecolor(RGB(96, 96, 96));

	for (int i = 20; i < board_width; i += ratio)
		line(i, 0, i, board_heigth);

	for (int i = 20; i < board_heigth; i += ratio)
		line(0, i, board_width, i);
}

//绘制游戏运行时的各种信息
void DrawTips()
{
	//得分
	TCHAR str[64];
	_stprintf_s(str, _T("得分: %d / %d"), score, score_max);
	setbkmode(TRANSPARENT);
	settextcolor(RGB(225, 175, 45));
	settextstyle(18, 0, _T("Consolas"));
	outtextxy(0, 0, str);

	//操作提示
	_stprintf_s(str, _T("注: 按ESC退出游戏"));
	outtextxy(board_width - 7 * ratio, 0, str);

}

//绘制身体
void DrawBody(int i, int x, int y, int tail_x[], int tail_y[])
{
	if (tail_x[i] == x)
	{
		if (tail_x[i] == tail_x[i + 1])
		{
			solidrectangle((tail_x[i] + 0.3) * ratio, (tail_y[i] + 0) * ratio,
				(tail_x[i] + 0.7) * ratio, (tail_y[i] + 1) * ratio);
		}
		else if (tail_y[i] == tail_y[i + 1])
		{
			//前一个的朝向
			if (tail_y[i] > y)
			{
				solidrectangle((tail_x[i] + 0.3) * ratio, (tail_y[i] + 0) * ratio,
					(tail_x[i] + 0.7) * ratio, (tail_y[i] + 0.7) * ratio);
			}
			else if (tail_y[i] < y)
			{
				solidrectangle((tail_x[i] + 0.3) * ratio, (tail_y[i] + 0.3) * ratio,
					(tail_x[i] + 0.7) * ratio, (tail_y[i] + 1) * ratio);
			}

			//后一个的朝向
			if (tail_x[i] > tail_x[i + 1])
			{
				solidrectangle((tail_x[i] + 0) * ratio, (tail_y[i] + 0.3) * ratio,
					(tail_x[i] + 0.7) * ratio, (tail_y[i] + 0.7) * ratio);
			}
			else if (tail_x[i] < tail_x[i + 1])
			{
				solidrectangle((tail_x[i] + 0.3) * ratio, (tail_y[i] + 0.3) * ratio,
					(tail_x[i] + 1) * ratio, (tail_y[i] + 0.7) * ratio);
			}

		}

	}
	else if (tail_y[i] == y)
	{
		if (tail_y[i] == tail_y[i + 1])
		{
			solidrectangle((tail_x[i] + 0) * ratio, (tail_y[i] + 0.3) * ratio,
				(tail_x[i] + 1) * ratio, (tail_y[i] + 0.7) * ratio);
		}
		else if (tail_x[i] == tail_x[i + 1])
		{
			//前一个的朝向
			if (tail_x[i] > x)
			{
				solidrectangle((tail_x[i] + 0) * ratio, (tail_y[i] + 0.3) * ratio,
					(tail_x[i] + 0.7) * ratio, (tail_y[i] + 0.7) * ratio);
			}
			else if (tail_x[i] < x)
			{
				solidrectangle((tail_x[i] + 0.3) * ratio, (tail_y[i] + 0.3) * ratio,
					(tail_x[i] + 1) * ratio, (tail_y[i] + 0.7) * ratio);
			}

			//后一个的朝向
			if (tail_y[i] > tail_y[i + 1])
			{
				solidrectangle((tail_x[i] + 0.3) * ratio, (tail_y[i] + 0) * ratio,
					(tail_x[i] + 0.7) * ratio, (tail_y[i] + 0.7) * ratio);
			}
			else if (tail_y[i] < tail_y[i + 1])
			{
				solidrectangle((tail_x[i] + 0.3) * ratio, (tail_y[i] + 0.3) * ratio,
					(tail_x[i] + 0.7) * ratio, (tail_y[i] + 1) * ratio);
			}

		}
	}

}

//绘制蛇
void DrawSnack(int x, int y, int tail_x[], int tail_y[], int tail_length, eDirection dir)
{
	//头部
	if(x == player_x && y == player_y)
		setfillcolor(RGB(204, 255, 255));
	else if(x == ai_x && y == ai_y)
		setfillcolor(RGB(205, 102, 102));
	solidcircle((x + 0.5) * ratio, (y + 0.5) * ratio, ratio / 2);

	//眼睛
	setfillcolor(RGB(32, 32, 32));
	if (dir == UP)
	{
		fillcircle((x + 0.3) * ratio, (y + 0.35) * ratio, 2);
		fillcircle((x + 0.7) * ratio, (y + 0.35) * ratio, 2);
	}
	else if (dir == DOWN)
	{
		fillcircle((x + 0.3) * ratio, (y + 0.65) * ratio, 2);
		fillcircle((x + 0.7) * ratio, (y + 0.65) * ratio, 2);
	}
	else if (dir == LEFT)
	{
		fillcircle((x + 0.35) * ratio, (y + 0.3) * ratio, 2);
		fillcircle((x + 0.35) * ratio, (y + 0.7) * ratio, 2);
	}
	else if (dir == RIGHT)
	{
		fillcircle((x + 0.65) * ratio, (y + 0.3) * ratio, 2);
		fillcircle((x + 0.65) * ratio, (y + 0.7) * ratio, 2);
	}
	else if (dir == STOP)
	{
		fillcircle((x + 0.3) * ratio, (y + 0.35) * ratio, 2);
		fillcircle((x + 0.7) * ratio, (y + 0.35) * ratio, 2);
	}

	//身体
	if (x == player_x && y == player_y)
		setfillcolor(RGB(204, 255, 255));
	else if (x == ai_x && y == ai_y)
		setfillcolor(RGB(205, 102, 102));

	for (int i = 0; i < tail_length; i++)
	{
		if (i == 0 && tail_length != 1)
			DrawBody(i, x, y, tail_x, tail_y);
		else if (i != tail_length - 1)
			DrawBody(i, tail_x[i - 1], tail_y[i - 1], tail_x, tail_y);
		else
		{
			int temp_x = x;
			int temp_y = y;
			if (tail_length != 1)
			{
				temp_x = tail_x[i - 1];
				temp_y = tail_y[i - 1];
			}

			if (tail_x[i] == temp_x)
				solidrectangle((tail_x[i] + 0.3) * ratio, (tail_y[i] + 0) * ratio,
					(tail_x[i] + 0.7) * ratio, (tail_y[i] + 1) * ratio);
			else if (tail_y[i] == temp_y)
				solidrectangle((tail_x[i] + 0) * ratio, (tail_y[i] + 0.3) * ratio,
					(tail_x[i] + 1) * ratio, (tail_y[i] + 0.7) * ratio);

		}

	}

}

//绘制道具
void DrawItems()
{
	for (int i = 0; i < item_num; i++)
	{
		POINT pts[] =
		{
			{(item_x[i] + 0) * ratio, (item_y[i] + 0.5) * ratio},
			{(item_x[i] + 0.5) * ratio, (item_y[i] + 0) * ratio},
			{(item_x[i] + 1) * ratio, (item_y[i] + 0.5) * ratio},
			{(item_x[i] + 0.5) * ratio, (item_y[i] + 1) * ratio}

		};

		setpolyfillmode(WINDING);
		setfillcolor(RGB(255, 178, 102));
		solidpolygon(pts, 4);
	}

}


int main()
{
	initgraph(board_width, board_heigth);

	DrawStartScreen();
	RunInStartScreen();

	BeginBatchDraw();

	CreatPlayer();

	while (!is_end)
	{
		DWORD start_time = GetTickCount();	//补帧 初始

		CheckInput();

		running = "player";
		Logic(&player_x, &player_y, player_dir, player_tail_x, player_tail_y, &player_tail_length);

		CreatItemsLogic();

		AiLogic();
		Logic(&ai_x, &ai_y, ai_dir, ai_tail_x, ai_tail_y, &ai_tail_length);

		cleardevice();	//清屏

		DrawBackgroud();
		DrawBoard();
		DrawTips();

		DrawSnack(player_x, player_y, player_tail_x, player_tail_y, player_tail_length, player_dir);
		for (int i = 0; i < ai_num; i++)
			DrawSnack(ai_x, ai_y, ai_tail_x, ai_tail_y, ai_tail_length, ai_dir);

		DrawItems();

		FlushBatchDraw();

		//补帧
		DWORD end_time = GetTickCount();
		DWORD delta_time = end_time - start_time;

		if (delta_time < 1000 / 60)
			Sleep((1000 / 60 - delta_time) * 8);

	}

	EndBatchDraw();

	return 0;
}
