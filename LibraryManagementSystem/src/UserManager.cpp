#include <bits/stdc++.h>
#include "UserManager.h"
using namespace std;

UserManager::UserManager()
{
    checkFiles();
}

// 检查文件是否已存在
void UserManager::checkFiles()
{
    ifstream adminFile(ADMIN_FILE);
    if (!adminFile)
    {
        ofstream out(ADMIN_FILE);
        out << "admin,admin123" << endl;
    }
    ifstream userFile(USER_FILE);
    if (!userFile)
    {
        ofstream out(USER_FILE);
    }
}

// 登录管理
bool UserManager::login(string role, string username, string password)
{
    string filename = (role == "admin") ? ADMIN_FILE : USER_FILE;
    ifstream file(filename);
    string line;
    while (getline(file, line))
    {
        stringstream ss(line);
        string name, pwd;
        getline(ss, name, ',');
        getline(ss, pwd, ',');
        if (name == username && pwd == password)
            return true;
    }
    return false;
}

// 检查用户是否已存在
bool UserManager::userExists(string filename, string username)
{
    ifstream file(filename);
    string line;
    while (getline(file, line))
    {
        if (line.substr(0, line.find(',')) == username)
            return true;
    }
    return false;
}

// 添加用户
bool UserManager::addUser(string username, string password)
{
    if (userExists(USER_FILE, username))
        return false;
    ofstream file(USER_FILE, ios::app);
    file << username << "," << password << endl;
    return true;
}

// 删除用户
bool UserManager::deleteUser(string username)
{
    ifstream file(USER_FILE);
    bool found = false;
    vector<string> lines;
    string line;
    while (getline(file, line))
    {
        string name = line.substr(0, line.find(','));
        // 如果不是要删除的就先临时加入向量中，后面再写入
        if (name != username)
            lines.push_back(line);
        else
            found = true;
    }
    file.close();
    if (found)
    {
        ofstream out(USER_FILE);
        for (auto l : lines)
            out << l << endl;
    }

    return found;
}

// 显示所有用户
void UserManager::showAllUsers()
{
    ifstream file(USER_FILE);
    cout << "---------用户列表---------" << endl;
    string line;
    while (getline(file, line))
    {
        cout << line << endl;
    }
}

// 修改密码的辅助函数：验证用户
bool UserManager::verifyUser(string role, string username, string password)
{
    string filename = (role == "admin") ? ADMIN_FILE : USER_FILE;
    ifstream file(filename);
    string line;
    while (getline(file, line))
    {
        stringstream ss(line);
        string name, pwd;
        getline(ss, name, ',');
        getline(ss, pwd, ',');
        if (name == username && pwd == password)
            return true;
    }
    return false;
}

// 更新密码
bool UserManager::updatePassword(string role, string username, string newPassword)
{
    string filename = (role == "admin") ? ADMIN_FILE : USER_FILE;
    ifstream in(filename);
    string line;
    vector<string> lines;
    bool found = false;

    while (getline(in, line))
    {
        string name = line.substr(0, line.find(','));
        if (name == username)
        {
            lines.push_back(username + ',' + newPassword);
            found = true;
        }
        else
        {
            lines.push_back(line);
        }
    }

    in.close();

    if (found)
    {
        ofstream out(filename);
        for (auto l : lines)
        {
            out << l << endl;
        }
        return true;
    }
    return false;
}

// 修改密码
bool UserManager::changePassword(string role, string username, string oldPassword, string newPassword)
{
    string filename = (role == "admin") ? ADMIN_FILE : USER_FILE;
    if (!userExists(filename, username))
    {
        cout << "该用户不存在,请重新尝试" << endl;
        return false;
    }

    // string oldPassword;
    // cout << "请输入旧密码:" << endl;
    // cin >> oldPassword;
    if (!verifyUser(role, username, oldPassword))
    {
        cout << "旧密码错误请重新输入" << endl;
        return false;
    }

    // string newPassword;
    // cout << "请输入新密码:" << endl;
    // cin >> newPassword;
    updatePassword(role, username, newPassword);
    cout << "密码更新成功请牢记" << endl;

    return true;
}