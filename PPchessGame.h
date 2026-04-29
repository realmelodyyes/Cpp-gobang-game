#pragma once
#include "Chess.h"
#include "player.h"

class PPChessGame
{
public:
    PPChessGame(Player* player1, Player* player2, Chess* chess); // 构造函数
    void play(); // 开始对局
private:
    Player* player1; // 棋手1
    Player* player2; // 棋手2
    Chess* chess;    // 棋盘
};

