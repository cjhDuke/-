#ifndef GUIMANAGER_H
#define GUIMANAGER_H

#undef UNICODE
#undef _UNICODE
#define _CRT_SECURE_NO_WARNINGS
#include <graphics.h>
#include <conio.h>
#include <bits/stdc++.h>
#include "LibraryManager.h"
#include "UserManager.h"
#define is_window_active() (IsWindow(GetHWnd()))

using namespace std;

class GUIManager
{
public:
    void run();

private:
    // 定义窗口尺寸
    const int W = 950;
    const int H = 650;
    // 鼠标事件
    MOUSEMSG m;
    // 记录每一帧的滚轮数值
    int g_wheelDelta = 0;
    void processMsg();
    string getIn(const char *message);
    bool smallButton(int x, int y, int w, int h, const char *text, COLORREF bg);
    bool button(int x, int y, int w, int h, const char *text);
    void drawHeader(const char *t);
    void showBookListWindow(LibraryManager &lib, const char *title, int mode, string user, bool isAdmin);
    void showSearchResult(LibraryManager &lib, string key, string user);
    void showUserAdminWindow(UserManager &usermanager, LibraryManager &lib);
    bool showChangePasswordWindow(UserManager &usermanager, string role, string username);
};

#include "GUIManager.cpp"

#endif