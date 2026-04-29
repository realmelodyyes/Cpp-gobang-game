#pragma once
#include <iostream>
#include <graphics.h>
#include<vector>
#include <conio.h>
#include<math.h>
#include<mmsystem.h>
#pragma comment (lib,"winmm.lib")

#include"menu.h"

using namespace std;

typedef enum
{
	CHESS_BLACK = 1, //黑棋
	CHESS_WHITE = -1, //白棋
	CHESS_NULL = 0,  //空位
}chess_kind_t;

struct ChessPos//表示落子位置
{
	int row;
	int col;

	ChessPos(int row, int col) //构造函数
	{
		this->row = row;
		this->col = col;
	}
	
	ChessPos() //默认构造函数
	{
		this->row = 0;
		this->col = 0;
	}
};

class Chess
{
public:
	Chess(int gradeSize, int marginX, int marginY, float chessSize);//19，43，696，47.8

	//初始化棋盘:加载棋盘图片，设置棋盘大小，设置棋盘背景颜色等
	void init();

	//落子位置是否正确
	//有效点击返回真，无效点击返回假
	//如果是有效点击，pos指向落子位置（行、列）
	bool clickBoard(int x, int y, ChessPos* pos);

	//下棋
	//pos表示落子位置，kind表示棋子颜色
	void chessDown(ChessPos* pos, chess_kind_t kind);

	//获取棋盘大小(13\15\19)
	int getGradeSize();

	//获取指定位置的棋子颜色
	int getChessData(ChessPos* pos);
	int getChessData(int row, int col);

	void setChessData(int row, int col, int val);

	//判断人机对战是否结束
	bool checkOver();

	//判断双人对战是否结束
	bool checkOverr();

	//判断是否有五子连珠
	bool checkWin();//对局结束，返回true，否则返回false

	struct HotArea 
	{
		int x1, y1, x2, y2;
		int action; // 1=悔棋 2=重玩 3=返回主菜单
	};

	void initGameHotAreas(); // 初始化游戏中的热区

	bool checkGameHotAreas(int x, int y, int& action);

	bool handlePVPGameMenuClick(int x, int y);

	void restartPVPGame();

	bool handlePVCGameMenuClick(int x, int y);

	bool handlePVCGameMenuClickk(int x, int y);

	void restartPVCGame();

	void initEndHotAreas(); // 初始化结束界面的热区

	void saveMove(const ChessPos& pos); // 记录每一步棋

	void exit() const;

	//储存当前棋局的棋子分布数据 
	// 例：chessData[3][5] 表示棋盘第三行第五列的落子情况 0：空白 1：黑子 -1：白子
	vector<vector<int>> chessData;

	//表示现在该谁落子
	bool playerFlag;//true:黑子 false:白子

	//储存棋盘
	void updateChessMap(ChessPos* pos, chess_kind_t kind);

	ChessPos lastPos; //上次落子位置

	vector<HotArea> endHotAreas_;

	vector<HotArea> gameHotAreas_;

	vector<ChessPos> moveHistory; // 记录下棋历史
private:
	IMAGE chessBlackImg; //黑棋图片
	IMAGE chessWhiteImg; //白棋图片
	IMAGE chessChessImg;//棋盘图片

	int gradeSize; //棋盘大小(19)
	int margin_x; //棋盘左上角x坐标 左侧边界
	int margin_y; //棋盘左上角y坐标 上侧边界
	float chessSize; //棋子大小 棋盘小方格的大小

	
};

