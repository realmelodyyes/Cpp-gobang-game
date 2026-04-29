#pragma once
#include"Chess.h"

class AI
{
public:
	void init(Chess* chess);//初始化AI
	void go();
	void setAIMode(bool isEasy);
	vector<vector<int>> scoreMap;
	void calculateScore();
	ChessPos think();
	ChessPos thinkNormal();
	ChessPos findImmediateWin(int chessType);
	int calculateDensityScore(int row, int col);
	ChessPos prioritizeCenter(const vector<ChessPos>& positions);
	ChessPos findRandomEmpty();
	bool easyMode; // 添加难度模式标志
private:
	Chess* chess;
	
}; 
