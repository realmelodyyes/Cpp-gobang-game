#pragma once
#ifndef MENU_H
#define MENU_H
#include <graphics.h>
#include <string>
#include <vector>
#include <iostream>
#include <conio.h>

// 菜单热区结构体
struct MenuHotArea 
{
    int x1, y1; // 左上角坐标
    int x2, y2; // 右下角坐标
    int action; // 1-双人对战 2-人机对战 3-游戏教学 4-退出游戏
};

class Chess;

class Menu 
{
public:
    Menu();
    ~Menu();

    void run(); // 运行主菜单

    static void StartPVCGame();  // 只保留静态版本
    static void StartPVPGame();

private:
    // 初始化函数
    void initGraphics(bool initMusic = true);
    void initHotAreas();

    // 热区检测
    int checkHotArea(int x, int y) const;

    // 游戏模式函数
    void showTutorial() ;
    bool checkTutorialReturnArea(int x, int y) const;
    void startPVPGame() const;

	void startPVCGame() const; 

    void exitGame() const;

    // 热区定义
    std::vector<MenuHotArea> hotAreas_;

    bool isShowingTutorial_ = false;

    IMAGE tutorialImage_;// 教程图片

    struct // 返回按钮热区坐标
    {
        int x1, y1, x2, y2;         
    } tutorialReturnArea_;
};

#endif // MENU_H
