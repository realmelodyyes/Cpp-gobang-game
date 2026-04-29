#include "PPchessGame.h"

PPChessGame::PPChessGame(Player* player1, Player* player2, Chess* chess)
{
    this->player1 = player1;
    this->player2 = player2;
    this->chess = chess;

    // 初始化两个棋手和棋盘
    player1->init(chess);
    player2->init(chess);
    chess->init();
}

// 双人对战
void PPChessGame::play()
{
    bool currentPlayer = false; // false=黑棋(玩家1), true=白棋(玩家2)
    bool needRestart = false;

    while (true)
    {
        if (needRestart) 
        {
            chess->init();
            currentPlayer = false;
            needRestart = false;
            continue;
        }

        bool shouldRestart;
        if (!currentPlayer) 
        {
            shouldRestart = player1->goo(currentPlayer);
        }
        else 
        {
            shouldRestart = player2->goo(currentPlayer);
        }

        if (shouldRestart) 
        {
            needRestart = true;
            continue;
        }

        // 检查游戏是否结束
        if (chess->checkOverr()) 
        {
            needRestart = true;
        }
        else 
        {
            // 只有在正常落子后才切换玩家
            if (!shouldRestart) 
            {
                currentPlayer = !currentPlayer;
            }
        }
    }
}