#include <graphics.h>
#include <ctime>

char board_date[3][3] =
{
	{ '-', '-', '-' },
	{ '-', '-', '-' },
	{ '-', '-', '-' },
};

struct vector2
{
	int x;
	int y;
};

//检测玩家是否获胜
bool CheckWin(char c)
{
	if (board_date[0][0] == c && board_date[0][1] == c && board_date[0][2] == c)
		return true;
	if (board_date[1][0] == c && board_date[1][1] == c && board_date[1][2] == c)
		return true;
	if (board_date[2][0] == c && board_date[2][1] == c && board_date[2][2] == c)
		return true;
	if (board_date[0][0] == c && board_date[1][0] == c && board_date[2][0] == c)
		return true;
	if (board_date[0][1] == c && board_date[1][1] == c && board_date[2][1] == c)
		return true;
	if (board_date[0][2] == c && board_date[1][2] == c && board_date[2][2] == c)
		return true;
	if (board_date[0][0] == c && board_date[1][1] == c && board_date[2][2] == c)
		return true;
	if (board_date[0][2] == c && board_date[1][1] == c && board_date[2][0] == c)
		return true;

	return false;
}

//检测是否为平局
bool CheckDraw()
{
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			if (board_date[i][j] == '-')
			{
				return false;
			}
		}
	}
	
	return true;
}

//检测特殊格子是否满了
bool CheckFull()
{
	if (board_date[0][0] == '-' || 
		board_date[0][2] == '-' || 
		board_date[1][1] == '-' || 
		board_date[2][0] == '-' || 
		board_date[2][2] == '-')
		return false;

	return true;
}

//绘制棋盘网络
void DrawBoard()
{
	line(0, 200, 600, 200);
	line(0, 400, 600, 400);
	line(200, 0, 200, 600);
	line(400, 0, 400, 600);
}

//绘制棋子
void DrawPiece()
{
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			switch (board_date[i][j])
			{
			case 'O':
				circle(200 * j + 100, 200 * i + 100, 100);
				break;
			case 'X':
				line(200 * j, 200 * i, 200 * (j + 1), 200 * (i + 1));
				line(200 * (j + 1), 200 * i, 200 * j, 200 * (i + 1));
				break;
			case '-':
				break;
			}
		}
	}
}

//绘制提示信息
void DrawTips()
{
	static TCHAR str[64];
	_stprintf_s(str, _T("注：请点击鼠标左键来下棋！"));

	settextcolor(RGB(225, 175, 45));
	outtextxy(0, 0, str);
}

//检测是否存在两个相连棋子
void CheckTowPiece(vector2* vec, char c)
{
	if (board_date[0][0] == c && board_date[0][1] == c && board_date[0][2] == '-')
	{
		vec->y = 0;
		vec->x = 2;
	}
	else if (board_date[0][0] == c && board_date[0][2] == c && board_date[0][1] == '-')
	{
		vec->y = 0;
		vec->x = 1;
	}
	else if (board_date[0][0] == c && board_date[1][0] == c && board_date[2][0] == '-')
	{
		vec->y = 2;
		vec->x = 0;
	}
	else if (board_date[0][0] == c && board_date[2][0] == c && board_date[1][0] == '-')
	{
		vec->y = 1;
		vec->x = 0;
	}
	else if (board_date[0][0] == c && board_date[1][1] == c && board_date[2][2] == '-')
	{
		vec->y = 2;
		vec->x = 2;
	}
	else if (board_date[0][0] == c && board_date[2][2] == c && board_date[1][1] == '-')
	{
		vec->y = 1;
		vec->x = 1;
	}
	else if (board_date[0][1] == c && board_date[0][2] == c && board_date[0][0] == '-')
	{
		vec->y = 0;
		vec->x = 0;
	}
	else if (board_date[0][1] == c && board_date[1][1] == c && board_date[2][1] == '-')
	{
		vec->y = 2;
		vec->x = 1;
	}
	else if (board_date[0][1] == c && board_date[2][1] == c && board_date[1][1] == '-')
	{
		vec->y = 1;
		vec->x = 1;
	}
	else if (board_date[0][2] == c && board_date[1][1] == c && board_date[2][0] == '-')
	{
		vec->y = 2;
		vec->x = 0;
	}
	else if (board_date[0][2] == c && board_date[2][0] == c && board_date[1][1] == '-')
	{
		vec->y = 1;
		vec->x = 1;
	}
	else if (board_date[0][2] == c && board_date[1][2] == c && board_date[2][2] == '-')
	{
		vec->y = 2;
		vec->x = 2;
	}
	else if (board_date[0][2] == c && board_date[2][2] == c && board_date[1][2] == '-')
	{
		vec->y = 1;
		vec->x = 2;
	}
	else if (board_date[1][0] == c && board_date[2][0] == c && board_date[0][0] == '-')
	{
		vec->y = 0;
		vec->x = 0;
	}
	else if (board_date[1][0] == c && board_date[1][1] == c && board_date[1][2] == '-')
	{
		vec->y = 1;
		vec->x = 2;
	}
	else if (board_date[1][0] == c && board_date[1][2] == c && board_date[1][1] == '-')
	{
		vec->y = 1;
		vec->x = 1;
	}
	else if (board_date[2][0] == c && board_date[1][1] == c && board_date[0][2] == '-')
	{
		vec->y = 0;
		vec->x = 2;
	}
	else if (board_date[2][0] == c && board_date[2][1] == c && board_date[2][2] == '-')
	{
		vec->y = 2;
		vec->x = 2;
	}
	else if (board_date[2][0] == c && board_date[2][2] == c && board_date[2][1] == '-')
	{
		vec->y = 2;
		vec->x = 1;
	}
	else if (board_date[1][2] == c && board_date[1][1] == c && board_date[1][0] == '-')
	{
		vec->y = 1;
		vec->x = 0;
	}
	else if (board_date[1][2] == c && board_date[2][2] == c && board_date[0][2] == '-')
	{
		vec->y = 0;
		vec->x = 2;
	}
	else if (board_date[2][1] == c && board_date[1][1] == c && board_date[0][1] == '-')
	{
		vec->y = 0;
		vec->x = 1;
	}
	else if (board_date[2][1] == c && board_date[2][2] == c && board_date[2][0] == '-')
	{
		vec->y = 2;
		vec->x = 0;
	}
	else if (board_date[1][1] == c && board_date[2][2] == c && board_date[0][0] == '-')
	{
		vec->y = 0;
		vec->x = 0;
	}
	else if (c == 'X')
	{
		CheckTowPiece(vec, 'O');
	}
	else
	{
		vec->y = -1;
		vec->x = -1;
	}
}

//检测特殊情况
void CheckSpecialCase(vector2* vec, char c)
{
	if (board_date[0][0] == c || board_date[0][2] == c || board_date[2][0] == c || board_date[2][2] == c)
	{
		do
		{
			if (CheckFull())
				break;

			switch (rand() % 6)
			{
			case 0:
				vec->y = 1;
				vec->x = 1;
				break;
			case 1:
				vec->y = 2;
				vec->x = 2;
				break;
			case 2:
				vec->y = 0;
				vec->x = 0;
				break;
			case 3:
				vec->y = 0;
				vec->x = 2;
				break;
			case 4:
				vec->y = 2;
				vec->x = 0;
				break;
			case 5:
				vec->y = 2;
				vec->x = 2;
				break;
			}

		} while (board_date[vec->y][vec->x] != '-');

	}
	else if (board_date[1][1] == c)
	{
		do
		{
			switch (rand() % 2)
			{
			case 0:
				vec->y = 0;
				break;
			case 1:
				vec->y = 2;
				break;
			}

			switch (rand() % 2)
			{
			case 0:
				vec->x = 0;
				break;
			case 1:
				vec->x = 2;
				break;
			}

		} while (board_date[vec->y][vec->x] != '-');

	}
	else if (c == 'X')
	{
		CheckSpecialCase(vec, 'O');
	}
	else
	{
		vec->y = -1;
		vec->x = -1;
	}

}

//AI判断下棋位置
void AILogic()
{
	vector2 vec;
	CheckTowPiece(&vec, 'X');
	if (vec.y != -1)
	{
		board_date[vec.y][vec.x] = 'X';
	}
	else
	{
		CheckSpecialCase(&vec, 'X');
		if (vec.y != -1)
		{
			board_date[vec.y][vec.x] = 'X';
		}
		else
		{
			for (int i = 0; i < 3; i++)
			{
				for (int j = 0; j < 3; j++)
				{
					if (board_date[i][j] == '-')
					{
						board_date[i][j] = 'X';
						return;
					}
				}
			}
		}
	}
}

int main()
{
	initgraph(600, 600);
	
	bool running = true;
	bool is_player = true;

	ExMessage msg;

	BeginBatchDraw();

	while (running)
	{
		srand(time(0));
		DWORD start_time = GetTickCount();

		if (is_player)
		{
			while (peekmessage(&msg))
			{
				//检测鼠标输入
				if (msg.message == WM_LBUTTONDOWN)
				{
					//计算落子位置
					int x = msg.x;
					int y = msg.y;

					int index_x = x / 200;
					int index_y = y / 200;

					//尝试落子
					if (board_date[index_y][index_x] == '-')
					{
						board_date[index_y][index_x] = 'O';
						is_player = false;
					}
				}
			}
		}
		else
		{
			AILogic();
			is_player = true;
		}

		cleardevice();

		DrawBoard();
		DrawPiece();
		DrawTips();

		FlushBatchDraw();

		if (CheckWin('O'))
		{
			MessageBox(GetHWnd(), _T("玩家获胜"), _T("游戏结束"), MB_OK);
			break;
		}
		else if (CheckWin('X'))
		{
			MessageBox(GetHWnd(), _T("AI获胜"), _T("游戏结束"), MB_OK);
			break;
		}
		else if (CheckDraw())
		{
			MessageBox(GetHWnd(), _T("平局"), _T("游戏结束"), MB_OK);
			break;
		}

		DWORD end_time = GetTickCount();
		DWORD delta_time = end_time - start_time;

		if (delta_time < 1000 / 60)
		{
			Sleep(1000 / 60 - delta_time);
		}

	}

	EndBatchDraw();

}