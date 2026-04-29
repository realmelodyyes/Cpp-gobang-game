#include "menu.h"
#include "Player.h"
#include "AI.h"
#include "Chess.h"
#include "PCChessGame.h"
#include "PPchessGame.h"

Menu::Menu() 
{
    initGraphics();
    initHotAreas();
}

Menu::~Menu() 
{
    closegraph();
}

void Menu::run() 
{
    // 初始显示主菜单
    isShowingTutorial_ = false;  // 确保初始状态正确
    initGraphics(false);

    while (true)
    {
        // 处理鼠标输入
        if (MouseHit())
        {
            MOUSEMSG msg = GetMouseMsg();
            if (msg.uMsg == WM_LBUTTONUP)
            {
                if (isShowingTutorial_)
                {
                    if (checkTutorialReturnArea(msg.x, msg.y))
                    {
                        // 返回主菜单 - 修正顺序
                        closegraph();
                        isShowingTutorial_ = false;  // 先更新状态
                        initGraphics(false);        // 再加载图片
                    }
                }
                else
                {
                    int action = checkHotArea(msg.x, msg.y);
                    switch (action)
                    {
                    case 1: startPVPGame(); break;
                    case 2: startPVCGame(); break;
                    case 3: exitGame(); break;
                    case 4:
                        // 切换到教程
                        closegraph();
                        initGraphics(false);
                        loadimage(0, L"res/tip.png", 476.5, 1036);
                        isShowingTutorial_ = true;
                        break;
                    }
                }
            }
        }

        // ESC键处理
        if (_kbhit()) {
            int key = _getch();
            if (key == 27) {
                if (isShowingTutorial_) {
                    closegraph();
                    initGraphics(false);
                    isShowingTutorial_ = false;
                }
                else {
                    exitGame();
                }
            }
        }
    }
}

void Menu::initGraphics(bool initMusic)
{
    // 初始化图形窗口
    initgraph(476.5, 1036, EW_SHOWCONSOLE);

    // 根据当前状态加载图片
    if (isShowingTutorial_) {
        loadimage(0, L"res/tip.png", 476.5, 1036);
    }
    else {
        loadimage(0, L"res/menu.png", 476.5, 1036);
    }

    //播放背景音乐
    mciSendString(L"play res/bgm.mp3", 0, 0, 0);
}

void Menu::initHotAreas() 
{
    // 定义菜单图片上的热区

    // 双人对战热区
    hotAreas_.push_back({ 117, 381, 361, 447, 1 });

    // 人机对战热区
    hotAreas_.push_back({ 117, 500, 361, 566, 2 });

    // 退出游戏热区
    hotAreas_.push_back({ 117, 631, 361, 696, 3 });

    // 游戏教学热区
    hotAreas_.push_back({ 117, 754, 361, 827, 4 });

    // 教程图片中的返回按钮热区
    tutorialReturnArea_ = { 270, 725, 415, 760 };
}

int Menu::checkHotArea(int x, int y) const 
{
    for (const auto& area : hotAreas_) 
    {
        if (x >= area.x1 && x <= area.x2 && y >= area.y1 && y <= area.y2) 
        {
            return area.action;
        }
    }
    return 0; // 没有命中任何热区
}

void Menu::startPVPGame() const
{
    closegraph();
    Chess chess(19, 22, 348, 23.9);
    Player player1;
    Player player2;
    PPChessGame ppgame(&player1, &player2, &chess);
    ppgame.play();
}

void Menu::StartPVPGame()
{
    // 创建临时Menu实例
    Menu menu1;
    menu1.startPVPGame();  // 调用非静态版本
}

void Menu::startPVCGame() const
{
    closegraph();
    Chess chess(19, 22, 348, 23.9);
    Player player;
    AI ai;
    PCChessGame pcgame(&player, &ai, &chess);
    pcgame.play();
}

void Menu::StartPVCGame()
{
    // 创建临时Menu实例
    Menu menu2;
    menu2.startPVCGame();  // 调用非静态版本
}

void Menu::exitGame() const 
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

void Menu::showTutorial()
{
    isShowingTutorial_ = true; 
}

bool Menu::checkTutorialReturnArea(int x, int y) const
{
    // 检查坐标是否在返回热区内
    return (x >= tutorialReturnArea_.x1 &&
        x <= tutorialReturnArea_.x2 &&
        y >= tutorialReturnArea_.y1 &&
        y <= tutorialReturnArea_.y2);
}