#include "PCchessGame.h"

PCChessGame::PCChessGame(Player* player, AI* ai, Chess* chess)
{
	this->player = player;
	this->ai = ai;
	this->chess = chess;

	player->init(chess);
	ai->init(chess);
	//初始化棋盘
	chess->init();
}

//人机对战
void PCChessGame::play() 
{
    bool restartGame = true;

    while (restartGame) 
    {
        restartGame = false;

        initgraph(476.5, 1036, EW_SHOWCONSOLE);

        // 显示难度选择界面
        bool isEasyMode = showDifficultySelection();

        // 根据选择设置AI函数
        ai->setAIMode(isEasyMode);

        closegraph();
        initgraph(476.5, 1036, EW_SHOWCONSOLE);
        loadimage(0, L"res/chess.png", 476.5, 1036);

        chess->init(); 
        ai->init(chess); //重新初始化AI

        bool gameRunning = true;
        while (gameRunning) 
        {
            // 处理菜单点击
            if (MouseHit()) 
            {
                MOUSEMSG msg = GetMouseMsg();
                if (msg.uMsg == WM_LBUTTONUP) 
                {
                    bool menuResult = isEasyMode ?
                        chess->handlePVCGameMenuClick(msg.x, msg.y) :
                        chess->handlePVCGameMenuClickk(msg.x, msg.y);

                    if (menuResult) 
                    {
                        // 如果返回true，表示需要重新开始游戏或返回主菜单
                        gameRunning = false;
                        restartGame = (msg.x >= 15 && msg.x <= 210 && msg.y >= 835 && msg.y <= 900);
                    }
                }
            }

            if (!gameRunning) break;

            // 玩家走棋
            player->go();
            if (chess->checkOver()) 
            {
                chess->init();
                continue;
            }

            // AI走棋
            ai->go();
            if (chess->checkOver()) 
            {
                chess->init();
                continue;
            }
        }

        // 关闭当前图形窗口
        closegraph();
    }
} 

bool PCChessGame::showDifficultySelection()
{
    
    loadimage(0, L"res/dif.png", 476.5, 1036);

    RECT easyRect = { 83, 575, 200, 636 };
    RECT hardRect = { 272,575, 388, 636 };

    MOUSEMSG msg;
    while (true) 
    {
        msg = GetMouseMsg();

        if (msg.uMsg == WM_LBUTTONDOWN) 
        {
            if (msg.x >= easyRect.left && msg.x <= easyRect.right &&
                msg.y >= easyRect.top && msg.y <= easyRect.bottom) 
            {
                closegraph();  // 关闭难度选择窗口
                return true;
            }
            else if (msg.x >= hardRect.left && msg.x <= hardRect.right &&
                msg.y >= hardRect.top && msg.y <= hardRect.bottom) 
            {
                closegraph();  // 关闭难度选择窗口
                return false;
            }
        }
    }
}