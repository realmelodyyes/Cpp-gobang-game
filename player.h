#pragma once
#include"Chess.h"

class Player
{
public:
	void init(Chess* chess);
	void go();
	bool goo(bool currentPlayer);
private:
	Chess* chess;
};

