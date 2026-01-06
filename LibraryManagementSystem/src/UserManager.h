#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <bits/stdc++.h>
using namespace std;

class UserManager
{
public:
    UserManager();
    bool login(string role, string username, string password);
    bool addUser(string username, string password);
    bool deleteUser(string name);
    void showAllUsers();
    bool verifyUser(string role, string username, string password);
    bool updatePassword(string role, string username, string newPassword);
    bool changePassword(string role, string username, string oldPassword, string newPassword);

private:
    string ADMIN_FILE = "C:\\Users\\Lenovo\\Desktop\\Code\\Duke\\DataStructure_Design\\data\\admins.txt"; // 注意文件路径
    string USER_FILE = "C:\\Users\\Lenovo\\Desktop\\Code\\Duke\\DataStructure_Design\\data\\users.txt";

    void checkFiles();
    bool userExists(string filename, string username);
};

#include "UserManager.cpp"

#endif