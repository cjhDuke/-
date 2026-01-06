#include <bits/stdc++.h>
#include "LibraryManager.h"
#include "UserManager.h"
using namespace std;

void clear() { cout << "\n-----------------------------\n"; }

int main()
{
    LibraryManager library;
    UserManager userManager;
    while (true)
    {
        clear();

        // 开始界面
        cout << "=== 图书馆系统 ===\n";
        cout << "1.登录\n2.注册\n0.退出" << endl;
        int op;
        cin >> op;
        if (op == 0)
            break;

        // 注册界面
        else if (op == 2)
        {
            cout << "=== 用户注册界面 ===\n";
            string name, password;
            cout << "用户:";
            cin >> name;
            cout << "密码:";
            cin >> password;
            if (userManager.addUser(name, password))
            {
                cout << "注册成功" << endl;
            }
            else
            {
                cout << "注册失败" << endl;
                continue;
            }
        }

        // 登录界面
        while (true)
        {
            cout << "=== 用户登录界面 ===\n";
            cout << "1. 管理员\n2. 学生\n0. 退出\n选: ";
            int role;
            while (!(cin >> role))
            {
                cin.clear();
                cin.ignore(999, '\n');
                continue;
            }
            if (role == 0)
                break;

            string name, password;
            cout << "用户:";
            cin >> name;
            cout << "密码:";
            cin >> password;

            string roleStr = (role == 1) ? "admin" : "user";
            if (!userManager.login(roleStr, name, password))
            {
                cout << "登录失败" << endl;
                continue;
            }
            cout << "登陆成功" << endl;
            bool isAdmin = (role == 1);
            while (true)
            {
                if (isAdmin)
                {
                    cout << "[管理员面板]\n1.入库\n2.下架\n3.用户管理\n4.显示全部\n5.修改密码\n0.返回\n";
                }
                else
                {
                    cout << "[学生面板]\n1.查书\n2.借书\n3.还书\n4.显示全部\n5.修改密码\n6.显示个人借阅信息\n0.返回\n";
                }
                int op;
                cin >> op;
                if (op == 0)
                    break;

                // 管理员操作界面
                if (isAdmin)
                {
                    if (op == 1)
                    {
                        int id;
                        string bookName, author, publishDate;
                        cout << left << setw(20) << "ID" << setw(30) << "书名" << setw(30) << "作者" << setw(15) << "发布日期" << endl;
                        cin >> id >> bookName >> author >> publishDate;
                        if (library.addBook(id, bookName, author, publishDate))
                        {
                            cout << "成功" << endl;
                            continue;
                        }
                        cout << "失败" << endl;
                    }
                    else if (op == 2)
                    {
                        int id;
                        cout << "请输入ID" << endl;
                        cin >> id;
                        if (library.removeBook(id))
                        {
                            cout << "成功" << endl;
                            continue;
                        }
                        cout << "失败" << endl;
                    }
                    else if (op == 3)
                    {
                        cout << "1.添加用户 2.删除用户 3.查看用户列表" << endl;
                        int x;
                        cin >> x;
                        if (x == 1)
                        {
                            string adminName, password;
                            cout << "用户:";
                            cin >> adminName;
                            cout << "密码:";
                            cin >> password;
                            if (userManager.addUser(adminName, password))
                            {
                                cout << "添加成功" << endl;
                            }
                            else
                                cout << "添加失败" << endl;
                        }
                        else if (x == 2)
                        {
                            string userName;
                            cout << "用户名称" << endl;
                            cin >> userName;
                            if (userManager.deleteUser(userName))
                            {
                                cout << "删除成功" << endl;
                                library.returnAllBooksByUser(userName);
                            }
                            else
                                cout << "删除失败" << endl;
                        }
                        else if (x == 3)
                        {
                            userManager.showAllUsers();
                        }
                    }
                    else if (op == 4)
                    {
                        library.showAllBooks();
                    }
                    else if (op == 5)
                    {
                        string oldPassword, newPassword;
                        cout << "请输入旧密码:" << endl;
                        cin >> oldPassword;
                        cout << "请输入新密码:" << endl;
                        cin >> newPassword;
                        userManager.changePassword(roleStr, name, oldPassword, newPassword);
                    }
                }

                // 用户操作界面
                else
                {
                    if (op == 1)
                    {
                        cout << "关键词" << endl;
                        string key;
                        cin >> key;
                        library.searchByKeyword(key);
                    }
                    else if (op == 2)
                    {
                        cout << "书的ID" << endl;
                        int id;
                        cin >> id;
                        library.borrowBook(id, name);
                    }
                    else if (op == 3)
                    {
                        cout << "书的ID" << endl;
                        int id;
                        cin >> id;
                        library.returnBook(id, name);
                    }
                    else if (op == 4)
                    {
                        library.showAllBooks();
                    }
                    else if (op == 5)
                    {
                        string oldPassword, newPassword;
                        cout << "请输入旧密码:" << endl;
                        cin >> oldPassword;
                        cout << "请输入新密码:" << endl;
                        cin >> newPassword;
                        userManager.changePassword(roleStr, name, oldPassword, newPassword);
                    }
                    else if (op == 6)
                    {
                        library.showMyBooks(name);
                    }
                }
            }
        }
    }
}