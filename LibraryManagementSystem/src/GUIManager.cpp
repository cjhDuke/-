
#include "GUIManager.h"
// 鼠标状态捕捉
void GUIManager::processMsg()
{
    m.uMsg = 0;
    g_wheelDelta = 0;
    while (MouseHit())
    {
        MOUSEMSG temp = GetMouseMsg();
        // 如果检测到滚轮，累计或记录值，因为滚轮事件可能在MouseMove中间被覆盖，所以要单独摘出来
        if (temp.uMsg == WM_MOUSEWHEEL)
        {
            g_wheelDelta = temp.wheel;
        }
        m = temp; // 更新状态
    }
}

// 弹出一个对话框让用户输入文字
string GUIManager::getIn(const char *message)
{
    char buf[100] = {0};
    InputBox(buf, 100, message); // 弹出对话框输入文字
    return string(buf);
}

// 小按钮
bool GUIManager::smallButton(int x, int y, int w, int h, const char *text, COLORREF bg)
{
    bool hover = (m.x >= x && m.x <= x + w && m.y >= y && m.y <= y + h);            // 鼠标是否在按钮范围内
    setfillcolor(hover ? WHITE : bg);                                               // 设置填充颜色
    setlinecolor(BLACK);                                                            // 设置边框颜色
    fillroundrect(x, y, x + w, y + h, 5, 5);                                        // 画一个带圆角的矩形
    setbkmode(TRANSPARENT);                                                         // 设置背景模式,不设置会有色块
    settextcolor(hover ? bg : WHITE);                                               // 设置文字颜色
    settextstyle(16, 0, "微软雅黑");                                                // 设置文字样式
    outtextxy(x + (w - textwidth(text)) / 2, y + (h - textheight(text)) / 2, text); // 使按钮文字居中
    return (hover && m.uMsg == WM_LBUTTONUP);
}

// 大菜单按钮
bool GUIManager::button(int x, int y, int w, int h, const char *text)
{
    bool hover = (m.x >= x && m.x <= x + w && m.y >= y && m.y <= y + h);            // 鼠标是否在按钮范围内
    setfillcolor(hover ? RGB(110, 160, 245) : RGB(70, 130, 180));                   // 设置填充颜色
    setlinecolor(BLACK);                                                            // 设置边框颜色
    fillroundrect(x, y, x + w, y + h, 8, 8);                                        // 画一个带圆角的矩形
    setbkmode(TRANSPARENT);                                                         // 设置背景模式
    settextcolor(WHITE);                                                            // 设置文字颜色
    settextstyle(22, 0, "微软雅黑");                                                // 设置文字样式
    outtextxy(x + (w - textwidth(text)) / 2, y + (h - textheight(text)) / 2, text); // 使按钮文字居中
    return (hover && m.uMsg == WM_LBUTTONUP);
}

// 绘制标题
void GUIManager::drawHeader(const char *t)
{
    setbkcolor(WHITE);
    cleardevice(); // 暴力清屏，用背景色填满
    settextcolor(BLACK);
    settextstyle(35, 0, "黑体");
    outtextxy((W - textwidth(t)) / 2, 30, t);
}

// ================== 1. 核心：交互式图书列表窗口 ==================
// mode: 0-查看/管理, 1-借阅, 2-归还, 3-个人记录
void GUIManager::showBookListWindow(LibraryManager &lib, const char *title, int mode, string user, bool isAdmin)
{
    int scrollIndex = 0;      // 当前从第几个开始显示
    const int PAGE_SIZE = 10; // 一页能显示多少本书

    while (true)
    {
        if (!is_window_active())
            exit(0);
        processMsg();

        setbkcolor(WHITE);
        cleardevice();

        // 获取最新数据
        vector<Book> allBooks;
        lib.tree.getAllBooks(allBooks);

        vector<Book> displayBooks;
        // 需要展示个人借阅的需特殊判断
        if (mode == 2 || mode == 3)
        {
            for (auto &book : allBooks)
            {
                if (book.getBorrower() == user)
                {
                    displayBooks.push_back(book);
                }
            }
        }
        else
        {
            displayBooks = allBooks;
        }

        // 处理滚轮逻辑
        if (g_wheelDelta != 0)
        {
            if (g_wheelDelta != 0)
            {
                // 滚轮向上滚动，显示索引减小
                if (g_wheelDelta > 0)
                {
                    scrollIndex--;
                }

                // 滚轮向下滚动，显示索引增加
                else
                {
                    scrollIndex++;
                }
            }
        }

        // 边界检查
        int totalBooks = displayBooks.size();

        // 数据太少不需要滚动
        if (totalBooks <= PAGE_SIZE)
        {
            scrollIndex = 0;
        }
        else
        {
            if (scrollIndex < 0)
            {
                scrollIndex = 0;
            }
            if (scrollIndex > totalBooks - PAGE_SIZE)
            {
                scrollIndex = totalBooks - PAGE_SIZE;
            }
        }

        // 设置文本框相关内容
        settextcolor(RGB(70, 130, 180));
        settextstyle(30, 0, "黑体");
        outtextxy((W - textwidth(title)) / 2, 20, title);

        // 管理员添加按钮
        if (isAdmin && mode == 0)
        {
            if (smallButton(50, 70, 120, 30, "+ 新书入库", RGB(0, 180, 0)))
            {
                string newId = getIn("请输入新书ID:");
                if (!newId.empty())
                {
                    int id = stoi(newId);
                    string bookname = getIn("书名:");
                    string author = getIn("作者:");
                    string date = getIn("日期:");
                    if (lib.addBook(id, bookname, author, date))
                    {
                        MessageBox(GetHWnd(), "入库成功", "提示", MB_OK); // 弹出一个带按钮的小窗口,GetHWnd用于指定父窗口
                    }
                    else
                    {
                        MessageBox(GetHWnd(), "ID已存在,入库失败。", "错误", MB_OK);
                    }
                }
            }
        }

        // 设置图表头
        settextcolor(BLACK);
        settextstyle(18, 0, "微软雅黑");
        int sY = 110;
        outtextxy(30, sY, "ID");
        outtextxy(100, sY, "书名");
        outtextxy(280, sY, "作者");
        outtextxy(450, sY, "日期");
        outtextxy(580, sY, "状态");
        outtextxy(680, sY, "借阅人");
        outtextxy(820, sY, "操作");
        line(30, sY + 25, W - 30, sY + 25);

        if (displayBooks.empty())
        {
            settextcolor(LIGHTGRAY);
            settextstyle(24, 0, "黑体");
            outtextxy(W / 2 - 50, sY + 100, "暂无数据");
        }
        else
        {
            // 从scrollIndex开始，只画PAGE_SIZE个
            int count = 0;
            for (size_t i = scrollIndex; i < displayBooks.size(); i++)
            {
                if (count >= PAGE_SIZE)
                    break;
                int cY = sY + 35 + count * 40;

                // 展示书本基本信息
                Book &book = displayBooks[i];
                char idStr[20];
                sprintf(idStr, "%d", book.getId());

                settextcolor(BLACK);
                settextstyle(18, 0, "微软雅黑");
                outtextxy(30, cY, idStr);
                outtextxy(100, cY, book.getName().c_str());
                outtextxy(280, cY, book.getAuthor().c_str());
                outtextxy(450, cY, book.getPublishDate().c_str());

                if (book.getIsBorrowed())
                {
                    settextcolor(RED);
                    outtextxy(580, cY, "借出");
                    outtextxy(680, cY, book.getBorrower().c_str());

                    // 学生还书
                    if (!isAdmin && mode == 2 && book.getBorrower() == user)
                    {
                        if (smallButton(820, cY, 60, 25, "归还", RGB(220, 100, 100)))
                        {
                            lib.returnBook(book.getId(), user);
                            MessageBox(GetHWnd(), "归还成功", "提示", MB_OK);
                        }
                    }
                    // 管理员下架
                    if (isAdmin)
                    {
                        if (smallButton(820, cY, 60, 25, "下架", RED))
                        {
                            if (MessageBox(GetHWnd(), "确认下架这本书吗", "警告", MB_OK))
                            {
                                lib.removeBook(book.getId());
                            }
                        }
                    }
                }
                else
                {
                    settextcolor(RGB(0, 128, 0));
                    outtextxy(580, cY, "在馆");

                    // 学生借书
                    if (!isAdmin && mode == 1)
                    {
                        if (smallButton(820, cY, 60, 25, "借阅", RGB(50, 150, 250)))
                        {
                            lib.borrowBook(book.getId(), user);
                            MessageBox(GetHWnd(), "借阅成功", "提示", MB_OK);
                        }
                    }
                    // 管理员下架
                    if (isAdmin)
                    {
                        if (smallButton(820, cY, 60, 25, "下架", RED))
                        {
                            if (MessageBox(GetHWnd(), "确认下架这本书吗", "警告", MB_OK))
                            {
                                lib.removeBook(book.getId());
                            }
                        }
                    }
                }
                count++;
            }
        }
        if (button(W / 2 - 50, H - 60, 100, 40, "返回"))
            break;
        FlushBatchDraw(); // 批量画图
    }
}

// 搜索结果窗口
void GUIManager::showSearchResult(LibraryManager &lib, string key, string user)
{

    int scrollIndex = 0;
    const int PAGE_SIZE = 10;

    while (true)
    {
        if (!is_window_active())
            exit(0);
        processMsg();
        setbkcolor(WHITE);
        cleardevice();
        drawHeader("搜索结果(点击借阅)");

        vector<Book> allBooks, displayBooks;
        lib.tree.getAllBooks(allBooks);
        // 按照关键字搜索图书，搜到就加入待展示列表
        for (auto &book : allBooks)
        {
            if (book.getName().find(key) != string::npos || book.getAuthor().find(key) != string::npos)
            {
                displayBooks.push_back(book);
            }
        }

        if (g_wheelDelta != 0)
        {
            if (g_wheelDelta != 0)
            {
                // 滚轮向上滚动，显示索引减小
                if (g_wheelDelta > 0)
                {
                    scrollIndex--;
                }

                // 滚轮向下滚动，显示索引增加
                else
                {
                    scrollIndex++;
                }
            }
        }

        int totalBooks = displayBooks.size();

        // 数据太少不需要滚动
        if (totalBooks <= PAGE_SIZE)
        {
            scrollIndex = 0;
        }
        else
        {
            if (scrollIndex < 0)
            {
                scrollIndex = 0;
            }
            if (scrollIndex > totalBooks - PAGE_SIZE)
            {
                scrollIndex = totalBooks - PAGE_SIZE;
            }
        }

        // 绘制表头
        settextstyle(18, 0, "微软雅黑");
        settextcolor(BLACK);
        int sY = 110;
        outtextxy(30, sY, "ID");
        outtextxy(100, sY, "书名");
        outtextxy(280, sY, "作者");
        outtextxy(450, sY, "日期");
        outtextxy(580, sY, "状态");
        outtextxy(680, sY, "借阅人");
        outtextxy(820, sY, "操作");
        line(30, sY + 25, W - 30, sY + 25);

        int count = 0;
        for (size_t i = scrollIndex; i < displayBooks.size(); i++)
        {
            if (count >= PAGE_SIZE)
                break;

            Book &book = displayBooks[i];
            int cY = sY + 35 + count * 40;
            char idStr[20];
            sprintf(idStr, "%d", book.getId()); // id是整型不能用outtextxy,需先转换类型

            settextcolor(BLACK);
            outtextxy(30, cY, idStr);
            outtextxy(100, cY, book.getName().c_str());
            outtextxy(280, cY, book.getAuthor().c_str());
            outtextxy(450, cY, book.getPublishDate().c_str());

            if (book.getIsBorrowed())
            {
                settextcolor(RED);
                outtextxy(580, cY, "借出");
                outtextxy(680, cY, book.getBorrower().c_str());

                if (book.getBorrower() == user)
                {
                    if (smallButton(820, cY, 60, 25, "归还", RGB(220, 100, 100)))
                    {
                        lib.returnBook(book.getId(), user);
                        MessageBox(GetHWnd(), "归还成功", "提示", MB_OK);
                    }
                }
            }
            else
            {
                settextcolor(RGB(0, 128, 0));
                outtextxy(580, cY, "在馆");
                if (smallButton(820, cY, 60, 25, "借阅", RGB(50, 150, 250)))
                {
                    lib.borrowBook(book.getId(), user);
                    MessageBox(GetHWnd(), "借阅成功", "提示", MB_OK);
                }
            }
            count++;
        }
        if (button(W / 2 - 50, H - 60, 100, 40, "返回"))
            break;
        FlushBatchDraw();
    }
}

// 用户管理交互窗口
void GUIManager::showUserAdminWindow(UserManager &usermanager, LibraryManager &lib)
{
    int scrollIndex = 0;
    const int PAGE_SIZE = 10;

    while (true)
    {
        if (!is_window_active())
            exit(0);
        processMsg();
        setbkcolor(WHITE);
        cleardevice();

        settextcolor(BLACK);
        settextstyle(30, 0, "黑体");
        outtextxy((W - textwidth("用户管理系统")) / 2, 30, "用户管理系统");

        // 添加用户按钮
        if (smallButton(50, 80, 120, 30, "+ 添加新用户", RGB(0, 180, 0)))
        {
            string username = getIn("新用户名:");
            string password = getIn("用户密码");
            if (!username.empty() && !password.empty())
            {
                if (usermanager.addUser(username, password))
                    MessageBox(GetHWnd(), "添加成功", "提示", MB_OK);
                else
                    MessageBox(GetHWnd(), "用户已存在", "错误", MB_OK);
            }
        }

        // 读取用户信息
        vector<string> users;
        ifstream userFile("C:\\Users\\Lenovo\\Desktop\\Code\\Duke\\DataStructure_Design\\data\\users.txt"); // 注意文件路径
        string username;
        while (getline(userFile, username))
        {
            if (!username.empty())
                users.push_back(username.substr(0, username.find(',')));
        }
        userFile.close();

        if (g_wheelDelta != 0)
        {
            if (g_wheelDelta != 0)
            {
                // 滚轮向上滚动，显示索引减小
                if (g_wheelDelta > 0)
                {
                    scrollIndex--;
                }

                // 滚轮向下滚动，显示索引增加
                else
                {
                    scrollIndex++;
                }
            }
        }

        int total = users.size();

        // 数据太少不需要滚动
        if (total <= PAGE_SIZE)
        {
            scrollIndex = 0;
        }
        else
        {
            if (scrollIndex < 0)
            {
                scrollIndex = 0;
            }
            if (scrollIndex > total - PAGE_SIZE)
            {
                scrollIndex = total - PAGE_SIZE;
            }
        }

        settextstyle(18, 0, "微软雅黑");
        settextcolor(BLACK);
        outtextxy(50, 130, "用户名");
        outtextxy(350, 130, "操作");

        line(50, 155, W - 50, 155);

        int count = 0;
        for (size_t i = scrollIndex; i < users.size(); i++)
        {
            if (count >= PAGE_SIZE)
                break;

            int cY = 170 + count * 40;

            settextstyle(18, 0, "微软雅黑");
            settextcolor(BLACK);
            outtextxy(50, cY, users[i].c_str());
            if (smallButton(350, cY, 80, 25, "删除", RED))
            {
                string confirm = "确认删除用户 [" + users[i] + "] 吗?";
                if (MessageBox(GetHWnd(), confirm.c_str(), "警告", MB_YESNO) == IDYES) // 弹出确认/取消按钮
                {
                    lib.returnAllBooksByUser(users[i]);
                    usermanager.deleteUser(users[i]);
                    MessageBox(GetHWnd(), "用户已删除", "提示", MB_OK);
                    // 删除后可能导致越界，重置一下
                    scrollIndex = 0;
                }
            }
            count++;
        }
        if (button(W / 2 - 50, H - 60, 100, 40, "返回"))
            break;
        FlushBatchDraw();
    }
}

// 修改密码窗口
bool GUIManager::showChangePasswordWindow(UserManager &usermanager, string role, string username)
{
    string oldPassword = "", newPassword = "";
    while (true)
    {
        if (!is_window_active())
            exit(0);
        processMsg();
        drawHeader("修改密码");
        settextstyle(20, 0, "微软雅黑");
        settextcolor(BLACK);
        outtextxy(250, 200, "当前用户:");
        outtextxy(400, 200, username.c_str());

        outtextxy(250, 260, "旧密码");
        if (button(400, 255, 200, 30, oldPassword.empty() ? "(点击输入)" : "******"))
            oldPassword = getIn("请输入旧密码:");
        outtextxy(250, 320, "新密码:");
        if (button(400, 315, 200, 30, newPassword.empty() ? "(点击输入)" : "******"))
            newPassword = getIn("请输入新密码:");
        if (button(350, 400, 150, 40, "确认修改"))
        {
            if (oldPassword.empty() || newPassword.empty())
            {
                MessageBox(GetHWnd(), "内容不能为空", "错误", MB_OK);
            }
            else
            {
                if (usermanager.changePassword(role, username, oldPassword, newPassword))
                {
                    MessageBox(GetHWnd(), "修改成功", "提示", MB_OK);
                    return true;
                }
                else
                {
                    MessageBox(GetHWnd(), "旧密码错误", "错误", MB_OK);
                }
            }
        }
        if (button(350, 460, 150, 40, "返回"))
            return false;
        FlushBatchDraw();
    }
}

void GUIManager::run()
{
    initgraph(W, H); // 初始化窗口界面
    LibraryManager lib;
    UserManager usermanager;
    BeginBatchDraw();

    while (true)
    {
        if (!is_window_active())
            exit(0);
        processMsg();
        drawHeader("图书馆管理系统");

        // 登录界面
        if (button(375, 200, 200, 60, "登录"))
        {
            while (true)
            {
                if (!is_window_active())
                    exit(0);
                processMsg();
                drawHeader("--- 身份选择 ---");
                int role = 0;
                if (button(375, 180, 200, 50, "管理员"))
                    role = 1;
                if (button(375, 250, 200, 50, "学生"))
                    role = 2;
                else if (button(375, 320, 200, 50, "返回"))
                    break;

                // 用户信息输入
                if (role != 0)
                {
                    string username = getIn("用户名:");
                    string password = getIn("密码:");
                    string roleStr = (role == 1) ? "admin" : "user";

                    if (usermanager.login(roleStr, username, password))
                    {
                        MessageBox(GetHWnd(), "登陆成功", "提示", MB_OK);
                        bool isAdmin = (role == 1);
                        bool needRelogin = false;

                        while (true)
                        {
                            if (!is_window_active())
                                exit(0);
                            processMsg();
                            drawHeader(isAdmin ? "管理员面板" : "学生用户面板");

                            // 管理员面板
                            if (isAdmin)
                            {
                                if (button(375, 130, 200, 40, "图书管理(入库/下架)"))
                                {
                                    // 管理图书
                                    showBookListWindow(lib, "图书管理系统", 0, username, true);
                                }
                                else if (button(375, 180, 200, 40, "用户管理"))
                                {
                                    // 管理用户
                                    showUserAdminWindow(usermanager, lib);
                                }
                                else if (button(375, 230, 200, 40, "修改密码"))
                                {
                                    // 修改密码
                                    if (showChangePasswordWindow(usermanager, roleStr, username))
                                    {
                                        needRelogin = true;
                                        break;
                                    }
                                }
                                // 退出当前页面
                                else if (button(375, 280, 200, 40, "注销"))
                                {
                                    break;
                                }
                            }
                            // 学生面板
                            else
                            {
                                if (button(375, 120, 200, 40, "搜索图书"))
                                {
                                    // 搜书
                                    string key = getIn("关键词:");
                                    showSearchResult(lib, key, username);
                                }
                                else if (button(375, 170, 200, 40, "我要借书"))
                                {
                                    // 借书
                                    showBookListWindow(lib, "借阅大厅", 1, username, false);
                                }
                                else if (button(375, 220, 200, 40, "我要还书"))
                                {
                                    // 还书
                                    showBookListWindow(lib, "我的借阅(点击归还)", 2, username, false);
                                }
                                else if (button(375, 270, 200, 40, "个人信息"))
                                {
                                    // 查看个人借阅信息
                                    showBookListWindow(lib, "我的借阅记录", 3, username, false);
                                }
                                else if (button(375, 320, 200, 40, "修改密码"))
                                {
                                    // 修改密码
                                    if (showChangePasswordWindow(usermanager, roleStr, username))
                                    {
                                        needRelogin = true;
                                        break;
                                    }
                                }
                                else if (button(375, 370, 200, 40, "注销"))
                                {
                                    break;
                                }
                            }
                            if (needRelogin)
                                break;
                            FlushBatchDraw();
                        }
                    }
                    else
                    {
                        MessageBox(GetHWnd(), "账号或密码错误", "错误", MB_OK);
                    }
                }
                FlushBatchDraw();
            }
        }
        // 注册界面
        else if (button(375, 280, 200, 60, "注册账号"))
        {
            string username = getIn("用户名:");
            string password = getIn("密码:");
            if (!username.empty() && usermanager.addUser(username, password))
            {
                MessageBox(GetHWnd(), "注册成功", "提示", MB_OK);
            }
            else
            {
                MessageBox(GetHWnd(), "用户名已存在", "错误", MB_OK);
            }
        }
        else if (button(375, 360, 200, 60, "退出系统"))
        {
            break;
        }
        FlushBatchDraw();
    }
    closegraph();
}