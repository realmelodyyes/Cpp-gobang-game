#pragma once
#include"Chess.h"
#include"player.h"
#include "AI.h"
class PCChessGame
{
public:
	PCChessGame(Player* player, AI* ai, Chess* chess);//构造函数
	void play();//开始对局
private:
	Player* player; //棋手
	AI* ai; //AI
	Chess* chess; //棋盘

	bool showDifficultySelection();
};

