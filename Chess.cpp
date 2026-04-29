#include "Chess.h"

//透明背景
void putimagePNG(int x, int y, IMAGE* picture) //x为载入图片的X坐标，y为Y坐标
{
	// 变量初始化
	DWORD* dst = GetImageBuffer();    // GetImageBuffer()函数，用于获取绘图设备的显存指针，EASYX自带
	DWORD* draw = GetImageBuffer();
	DWORD* src = GetImageBuffer(picture); //获取picture的显存指针
	int picture_width = picture->getwidth(); //获取picture的宽度，EASYX自带
	int picture_height = picture->getheight(); //获取picture的高度，EASYX自带
	int graphWidth = getwidth();       //获取绘图区的宽度，EASYX自带
	int graphHeight = getheight();     //获取绘图区的高度，EASYX自带
	int dstX = 0;    //在显存里像素的角标

	// 实现透明贴图 公式： Cp=αp*FP+(1-αp)*BP ， 贝叶斯定理来进行点颜色的概率计算
	for (int iy = 0; iy < picture_height; iy++)
	{
		for (int ix = 0; ix < picture_width; ix++)
		{
			int srcX = ix + iy * picture_width; //在显存里像素的角标
			int sa = ((src[srcX] & 0xff000000) >> 24); //0xAArrggbb;AA是透明度
			int sr = ((src[srcX] & 0xff0000) >> 16); //获取RGB里的R
			int sg = ((src[srcX] & 0xff00) >> 8);   //G
			int sb = src[srcX] & 0xff;              //B
			if (ix >= 0 && ix <= graphWidth && iy >= 0 && iy <= graphHeight && dstX <= graphWidth * graphHeight)
			{
				dstX = (ix + x) + (iy + y) * graphWidth; //在显存里像素的角标
				int dr = ((dst[dstX] & 0xff0000) >> 16);
				int dg = ((dst[dstX] & 0xff00) >> 8);
				int db = dst[dstX] & 0xff;
				draw[dstX] = ((sr * sa / 255 + dr * (255 - sa) / 255) << 16)  //公式： Cp=αp*FP+(1-αp)*BP  ； αp=sa/255 , FP=sr , BP=dr
					| ((sg * sa / 255 + dg * (255 - sa) / 255) << 8)         //αp=sa/255 , FP=sg , BP=dg
					| (sb * sa / 255 + db * (255 - sa) / 255);              //αp=sa/255 , FP=sb , BP=db
			}
		}
	}
}

Chess::Chess(int gradeSize, int marginX, int marginY, float chessSize)
{
	this->gradeSize = gradeSize;
	this->margin_x = marginX;
	this->margin_y = marginY;
	this->chessSize = chessSize;
}

//棋盘初始化
void Chess::init()
{
	// 初始化图形窗口
	initgraph(476.5, 1036, EW_SHOWCONSOLE);
	initGameHotAreas();
	//显示棋盘图片
	loadimage(0, L"res/chess.png", 476.5, 1036);

	//加载黑白子图片
	loadimage(&chessBlackImg, L"res/black.png", chessSize, chessSize);
	loadimage(&chessWhiteImg, L"res/white.png", chessSize, chessSize);

	//棋盘清零
	chessData.clear();
	for (int i = 0; i < gradeSize; i++)
	{
		vector<int> vec;
		for (int j = 0; j < gradeSize; j++)
		{
			vec.push_back(0);
		}
		chessData.push_back(vec);
	}
	playerFlag = true;
}

//落子点判断
bool Chess::clickBoard(int x, int y, ChessPos* pos)
{
	//求出落子左上角的点坐标
	int col = (x - margin_x)/chessSize;
	int row = (y - margin_y)/chessSize;
	int leftTopPosX = margin_x + col * chessSize;
	int leftTopPosY = margin_y + row * chessSize;

	//棋子到左上角的点的距离是否小于某一数值
	int offset = chessSize * 0.4;

	int len;
	bool ret = false;
	
	do
	{
		//左上角判断
		len = sqrt((x - leftTopPosX) * (x - leftTopPosX) + (y - leftTopPosY) * (y - leftTopPosY));
		if (len < offset)
		{
			pos->row = row;
			pos->col = col;
			if (chessData[pos->row][pos->col] == 0)
			{
				ret = true;
			}
			break;
		}

		//右上角判断
		int x2 = leftTopPosX + chessSize;
		int y2 = leftTopPosY;
		len = sqrt((x - x2) * (x - x2) + (y - y2) * (y - y2));
		if (len < offset)
		{
			pos->row = row;
			pos->col = col+1;
			if (chessData[pos->row][pos->col] == 0)
			{
				ret = true;
			}
			break;
		}

		//左下角判断
		int x3 = leftTopPosX;
		int y3 = leftTopPosY + chessSize;
		len = sqrt((x - x3) * (x - x3) + (y - y3) * (y - y3));
		if (len < offset)
		{
			pos->row = row+1;
			pos->col = col;
			if (chessData[pos->row][pos->col] == 0)
			{
				ret = true;
			}
			break;
		}

		//右下角判断
		int x4 = leftTopPosX + chessSize;
		int y4 = leftTopPosY + chessSize;
		len = sqrt((x - x4) * (x - x4) + (y - y4) * (y - y4));
		if (len < offset)
		{
			pos->row = row+1;
			pos->col = col+1;
			if (chessData[pos->row][pos->col] == 0)
			{
				ret = true;
			}
			break;
		}

	} while (0);
	
	return ret;
	
}

//落子操作
void Chess::chessDown(ChessPos* pos, chess_kind_t kind)
{
	mciSendString(L"play res/put.WAV", 0, 0, 0);

	int x = pos->col * chessSize + margin_x - 0.5 * chessSize;
	int y = pos->row * chessSize + margin_y - 0.5 * chessSize;

	updateChessMap(pos, kind);
	lastPos = *pos;
	moveHistory.push_back(*pos); // 记录这一步棋

	playerFlag = !playerFlag;

	if (kind == CHESS_WHITE) {
		putimagePNG(x, y, &chessWhiteImg);
	}
	else {
		putimagePNG(x, y, &chessBlackImg);
	}
}

int Chess::getGradeSize()
{
	return gradeSize;
}

int Chess::getChessData(ChessPos* pos)
{
	return chessData[pos->row][pos->col];
}

int Chess::getChessData(int row, int col)
{
	return chessData[row][col];
}

void Chess::setChessData(int row, int col, int val) 
{
	if (row >= 0 && row < gradeSize && col >= 0 && col < gradeSize) 
	{
		chessData[row][col] = val; // 直接修改棋盘数据
	}
}

//人机对战结束界面
bool Chess::checkOver()
{
	if (checkWin())
	{
		Sleep(150);

		// 播放音效并加载结局图片
		if (playerFlag == false)
		{
			mciSendString(L"play res/win.mp3", 0, 0, 0);
			loadimage(0, L"res/win.png", 476.5, 1036);
		}
		else
		{
			mciSendString(L"play res/los.mp3", 0, 0, 0);
			loadimage(0, L"res/los.png", 476.5, 1036);
		}

		// 定义结局界面的热区
		struct HotArea {
			int x1, y1, x2, y2;
			int action; // 1=主菜单 2=再玩一局 3=退出游戏
		};

		std::vector<HotArea> endHotAreas = 
		{
			{160, 250, 320, 310, 1}, // 主菜单
			{15, 835, 210, 900, 2}, // 再玩一局
			{260, 835, 450, 900, 3}   // 退出游戏
		};

		// 结局界面循环
		while (true)
		{
			// 处理鼠标输入
			if (MouseHit())
			{
				MOUSEMSG msg = GetMouseMsg();
				if (msg.uMsg == WM_LBUTTONUP)
				{
					// 检查点击了哪个热区
					for (const auto& area : endHotAreas)
					{
						if (msg.x >= area.x1 && msg.x <= area.x2 &&
							msg.y >= area.y1 && msg.y <= area.y2)
						{
							switch (area.action)
							{
							case 1: // 主菜单
							 {
								closegraph();
								Menu menu;
								menu.run();
								return true;
							 }

							case 2: // 再玩一局
							{
								closegraph();
								Menu::StartPVCGame();
								return true;
							}

							case 3: // 退出游戏
							{
								exit();
								return true;
							}
							}
						}
					}
				}
			}

			// 仍然保留回车键退出(可选)
			if (GetKeyState(VK_RETURN) & 0x8000)
			{
				break;
			}

			Sleep(10); // 避免CPU占用过高
		}

		return true;
	}

	return false;
}

// 双人对战结束界面
bool Chess::checkOverr()
{
	if (checkWin())
	{
		Sleep(150); // 短暂延迟让玩家看到最后一步

		// 根据当前玩家显示不同的胜利信息
		if (playerFlag == false)
		{
			mciSendString(L"play res/win.mp3", 0, 0, 0);
			loadimage(0, L"res/black_win.png", 476.5, 1036);  // 黑方胜利图片
		}
		else
		{
			mciSendString(L"play res/win.mp3", 0, 0, 0);
			loadimage(0, L"res/white_win.png", 476.5, 1036); // 白方胜利图片
		}

		// 定义结局界面的热区
		struct HotArea {
			int x1, y1, x2, y2;
			int action; // 1=主菜单 2=再玩一局 3=退出游戏
		};

		std::vector<HotArea> endHotAreas = {
			{160, 250, 320, 310, 1}, // 主菜单
			{15, 835, 210, 900, 2},  // 再玩一局
			{260, 835, 450, 900, 3}  // 退出游戏
		};

		// 结局界面循环
		while (true)
		{
			// 处理鼠标输入
			if (MouseHit())
			{
				MOUSEMSG msg = GetMouseMsg();
				if (msg.uMsg == WM_LBUTTONUP)
				{
					// 检查点击了哪个热区
					for (const auto& area : endHotAreas)
					{
						if (msg.x >= area.x1 && msg.x <= area.x2 &&
							msg.y >= area.y1 && msg.y <= area.y2)
						{
							switch (area.action)
							{
							case 1: // 主菜单
							{
								closegraph();
								Menu menu;
								menu.run();
								return true;
							}

							case 2: // 再玩一局
							{
								closegraph();
								Menu::StartPVPGame();
								return true;
							}

							case 3: // 退出游戏
							{
								exit();
								return true;
							}
							}
						}
					}
				}
			}

			// 保留回车键退出功能
			if (GetKeyState(VK_RETURN) & 0x8000)
			{
				break;
			}

			Sleep(10); // 避免CPU占用过高
		}

		return true; // 游戏结束
	}

	return false; // 游戏继续
}

//游戏结束判断
bool Chess::checkWin()
{
	int row = lastPos.row;
	int col = lastPos.col;

	//判断横向是否有5个相同的棋子
	for (int i = 0; i < 5; i++)
	{
		if(col - i>=0 && col - i + 4 <gradeSize &&
			chessData[row][col-i] == chessData[row][col-i+1] &&
			chessData[row][col-i] == chessData[row][col-i+2] &&
			chessData[row][col-i] == chessData[row][col-i+3] &&
			chessData[row][col-i] == chessData[row][col-i+4])
		{
			return true;
		}
	}

	//判断纵向是否有5个相同的棋子
	for (int i = 0; i < 5; i++)
	{
		if(row - i>=0 && row - i + 4 <gradeSize &&
			chessData[row-i][col] == chessData[row-i+1][col] &&
			chessData[row-i][col] == chessData[row-i+2][col] &&
			chessData[row-i][col] == chessData[row-i+3][col] &&
			chessData[row-i][col] == chessData[row-i+4][col])
		{
			return true;
		}
	}

	//判断斜向"/"是否有5个相同的棋子
	for (int i = 0; i < 5; i++)
	{
		if(row + i - 4>=0 && row + i <gradeSize && col - i>=0 && col - i + 4 <gradeSize &&
			chessData[row + i][col - i] == chessData[row + i - 1][col - i + 1] &&
			chessData[row + i][col - i] == chessData[row + i - 2][col - i + 2] &&
			chessData[row + i][col - i] == chessData[row + i - 3][col - i + 3] &&
			chessData[row + i][col - i] == chessData[row + i - 4][col - i + 4])
		{
			return true;
		}
	}

	//判断斜向"\"是否有5个相同的棋子
	for (int i = 0; i < 5; i++)
	{
		if(row - i>=0 && row - i + 4 <gradeSize && col - i + 4 <gradeSize && col - i >=0 &&
			chessData[row - i][col - i] == chessData[row - i + 1][col - i + 1] &&
			chessData[row - i][col - i] == chessData[row - i + 2][col - i + 2] &&
			chessData[row - i][col - i] == chessData[row - i + 3][col - i + 3] &&
			chessData[row - i][col - i] == chessData[row - i + 4][col - i + 4])
		{
			return true;
		}
	}
	return false;
}

void Chess::initGameHotAreas()
{
	gameHotAreas_ = 
	{
		{300, 850, 390, 895, 1},  // 重玩按钮位置
		{160, 255, 320, 310, 2}    // 返回主菜单按钮位置
	};
}

void Chess::initEndHotAreas()
{
	endHotAreas_ = 
	{
			{160, 250, 320, 310, 1}, // 主菜单
			{15, 835, 210, 900, 2}, // 再玩一局
			{260, 835, 450, 900, 3}  // 退出
	};
}

void Chess::saveMove(const ChessPos& pos)
{
	moveHistory.push_back(pos);
}

bool Chess::checkGameHotAreas(int x, int y, int& action)
{
	for (const auto& area : gameHotAreas_)
	{
		if (x >= area.x1 && x <= area.x2 &&
			y >= area.y1 && y <= area.y2)
		{
			action = area.action;
			return true;
		}
	}
	return false;
}

// 双人对战(PVP)功能实现
bool Chess::handlePVPGameMenuClick(int x, int y)
{
	int action = 0;
	if (checkGameHotAreas(x, y, action))
	{
		switch (action) {
		case 1: // 重玩
			restartPVPGame();
			return true; // 返回true表示需要重新开始游戏
		case 2: // 主菜单
			closegraph();
			initgraph(476.5, 1036, EW_SHOWCONSOLE);
			Menu menu;
			menu.run();
			return true; // 返回主菜单
		}
	}
	return false;
}

void Chess::restartPVPGame()
{

	// 清空棋盘和历史
	for (auto& row : chessData) {
		std::fill(row.begin(), row.end(), 0);
	}
	moveHistory.clear();
	playerFlag = true; // 黑棋先行
	lastPos = ChessPos();

	// 重绘棋盘
	cleardevice();
	loadimage(0, L"res/chess.png", 476.5, 1036);
}

// 人机对战(PVC)功能实现
bool Chess::handlePVCGameMenuClick(int x, int y)//简单模式
{
	int action = 0;
	if (checkGameHotAreas(x, y, action))
	{
		Sleep(150); // 短暂延迟

		switch (action) 
		{
		case 1: // 重玩
			restartPVCGame();
			return false;
		case 2: // 主菜单
			closegraph();
			initgraph(476.5, 1036, EW_SHOWCONSOLE);
			Menu menu;
			menu.run();
			return true; // 返回主菜单
		}
	}
	return false;
}

bool Chess::handlePVCGameMenuClickk(int x, int y)//困难模式
{
	int action = 0;
	if (checkGameHotAreas(x, y, action))
	{
		Sleep(150); // 短暂延迟

		switch (action) 
		{
		case 1: // 重玩
			restartPVCGame();
			return false;
		case 2: // 主菜单
			closegraph();
			initgraph(476.5, 1036, EW_SHOWCONSOLE);
			Menu menu;
			menu.run();
			return true; // 返回主菜单
		}
	}
	return false;
}

void Chess::restartPVCGame()
{
	// 1. 清空棋盘数据
	for (auto& row : chessData) 
	{
		std::fill(row.begin(), row.end(), 0);
	}

	// 2. 清空历史记录
	moveHistory.clear();

	// 3. 重置玩家标志(玩家先手)
	playerFlag = true; // 黑棋先行

	// 4. 重置最后一步位置
	lastPos = ChessPos();

	// 5. 重绘棋盘
	cleardevice();
	loadimage(0, L"res/chess.png", 476.5, 1036);

	// 6. 重新加载棋子图片
	loadimage(&chessBlackImg, L"res/black.png", chessSize, chessSize);
	loadimage(&chessWhiteImg, L"res/white.png", chessSize, chessSize);
}

void Chess::updateChessMap(ChessPos* pos, chess_kind_t kind)
{
	chessData[pos->row][pos->col] = kind;
}

// 退出游戏函数
void Chess::exit() const
{
	closegraph();
	initgraph(476.5, 1036, EW_SHOWCONSOLE);
	loadimage(0, L"res/exit.png", 476.5, 1036);

	Sleep(2000);

	// 停止背景音乐
	mciSendString(L"stop res/bgm.mp3", 0, 0, 0);
	mciSendString(L"close res/bgm.mp3", 0, 0, 0);

	// 关闭图形窗口并退出
	closegraph();
	std::exit(EXIT_SUCCESS);
}