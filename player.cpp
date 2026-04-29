#include "player.h"

//初始化棋盘
void Player::init(Chess* chess)
{
	this->chess = chess;
}

//人机走棋
void Player::go()
{
    ChessPos pos;
    MOUSEMSG msg;

    while (true)
    {
        msg = GetMouseMsg();

        if (msg.uMsg == WM_LBUTTONDOWN)
        {
            // 使用PVP专用的菜单点击处理函数
            bool shouldExit = chess->handlePVCGameMenuClick(msg.x, msg.y);
            if (shouldExit) // 只有当返回true（主菜单）时才退出
            {
                return;
            }

            // 检查棋盘点击
            if (chess->clickBoard(msg.x, msg.y, &pos))
            {
                break;
            }
        }
    }

    chess->chessDown(&pos, CHESS_BLACK);
}

//双人走棋
bool Player::goo(bool currentPlayer)
{
    ChessPos pos;
    MOUSEMSG msg;

    while (true)
    {
        msg = GetMouseMsg();

        if (msg.uMsg == WM_LBUTTONDOWN)
        {
            bool shouldExit = chess->handlePVPGameMenuClick(msg.x, msg.y);
            if (shouldExit) // 返回 true 表示需要重新开始或返回主菜单
            {
                return true;
            }

            // 检查棋盘点击
            if (chess->clickBoard(msg.x, msg.y, &pos))
            {
                break;
            }
        }
    }

    chess_kind_t pieceColor = currentPlayer ? CHESS_WHITE : CHESS_BLACK;
    chess->chessDown(&pos, pieceColor);
    return false;
    // 返回: 
    // - true: 需要重新开始或返回主菜单
    // - false: 正常落子
}
