#ifndef LIBRARYMANAGER_H
#define LIBRARYMANAGER_H

#include <bits/stdc++.h>
#include "AVLTree.h"
using namespace std;

class LibraryManager
{
public:
    LibraryManager();
    ~LibraryManager();
    bool addBook(int id, string bookName, string author, string publishDate);
    bool removeBook(int id);
    void searchById(int id);

    void searchByKeyword(string keyword);
    void showAllBooks();
    void updateStatus(int id);
    void borrowBook(int id, string username);
    void returnBook(int id, string username);
    void showMyBooks(string username);
    void returnAllBooksByUser(string username);

    AVLTree tree;

private:
    const string BOOK_FILE = "C:\\Users\\Lenovo\\Desktop\\Code\\Duke\\DataStructure_Design\\data\\books.txt"; // 注意文件路径
    void loadBooks();
    void saveBooks();
};

#include "LibraryManager.cpp"

#endif