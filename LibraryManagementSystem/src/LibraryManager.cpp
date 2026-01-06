#include "LibraryManager.h"
#include <bits/stdc++.h>
using namespace std;

LibraryManager::LibraryManager()
{
    loadBooks();
}

LibraryManager::~LibraryManager()
{
    saveBooks();
}

// 加载图书
void LibraryManager::loadBooks()
{
    ifstream in(BOOK_FILE);
    string line;
    while (getline(in, line))
    {
        if (line.empty())
            continue;
        stringstream ss(line);
        string seg;
        vector<string> parts;
        while (getline(ss, seg, ','))
            parts.push_back(seg);
        if (parts.size() >= 5)
        {
            int id = stoi(parts[0]);
            bool isBorrowed = (parts[4] == "1");
            string borrower = (parts.size() >= 6) ? parts[5] : "";
            Book b(id, parts[1], parts[2], parts[3], isBorrowed, borrower);
            tree.addBook(b);
        }
    }
}

// 保存图书
void LibraryManager::saveBooks()
{
    vector<Book> all;
    tree.getAllBooks(all);
    ofstream out(BOOK_FILE);
    for (size_t i = 0; i < all.size(); i++)
    {
        Book book = all[i];
        out << book.getId() << "," << book.getName() << "," << book.getAuthor() << "," << book.getPublishDate() << "," << (book.getIsBorrowed() ? 1 : 0) << "," << book.getBorrower() << endl;
    }
    out.close();
}

// 添加书本
bool LibraryManager::addBook(int id, string name, string author, string publishDate)
{
    if (tree.searchBook(id) != nullptr)
        return false;
    tree.addBook(Book(id, name, author, publishDate, false, ""));
    saveBooks();
    return true;
}

// 根据id删除书本
bool LibraryManager::removeBook(int id)
{
    if (tree.searchBook(id) == nullptr)
        return false;
    tree.deleteBook(id);
    saveBooks();
    return true;
}

// 根据id寻找书本
void LibraryManager::searchById(int id)
{
    TreeNode *node = tree.searchBook(id);
    if (node == nullptr)
        cout << "未找到书本" << endl;
    else
    {
        cout << "找到!" << endl;
        node->data.printInformation();
    }
}

// 根据书名或作者模糊搜索书本
void LibraryManager::searchByKeyword(string keyword)
{
    vector<Book> all;
    tree.getAllBooks(all);
    int count = 0;
    cout << left << setw(20) << "ID" << setw(30) << "书名" << setw(30) << "作者" << setw(15) << "发布日期" << setw(10) << "状态" << endl;
    for (size_t i = 0; i < all.size(); i++)
    {
        if (all[i].getName().find(keyword) != string::npos || all[i].getAuthor().find(keyword) != string::npos)
        {
            cout << left << setw(20) << all[i].getId() << setw(30) << all[i].getName() << setw(30) << all[i].getAuthor() << setw(15) << all[i].getPublishDate() << setw(10) << (all[i].getIsBorrowed() ? "借出" : "在库") << endl;
            count++;
        }
    }
    if (count == 0)
        cout << "无匹配结果。" << endl;
}

// 显示所有图书
void LibraryManager::showAllBooks()
{
    vector<Book> all;
    tree.getAllBooks(all);
    if (all.empty())
    {
        cout << "暂无图书。" << endl;
        return;
    }
    cout << left << setw(20) << "ID" << setw(30) << "书名" << setw(30) << "作者" << setw(15) << "发布日期" << setw(10) << "状态" << endl;
    for (size_t i = 0; i < all.size(); i++)
    {
        cout << left << setw(20) << all[i].getId() << setw(30) << all[i].getName() << setw(30) << all[i].getAuthor() << setw(15) << all[i].getPublishDate() << setw(10) << (all[i].getIsBorrowed() ? "借出" : "在库") << endl;
    }
}

// 更新图书信息
void LibraryManager::updateStatus(int id)
{
    TreeNode *node = tree.searchBook(id);
    if (!node)
    {
        cout << "未找到图书" << endl;
        return;
    }
    bool status = node->data.getIsBorrowed();
    if (status)
    {
        cout << "该图书已借出,暂时不可借" << endl;
        return;
    }
    node->data.setIsBorrowed(!status);
    saveBooks();
    cout << "更新为:" << ((!status) ? "借出" : "在库") << endl;
}

// 借书
void LibraryManager::borrowBook(int id, string username)
{
    TreeNode *node = tree.searchBook(id);
    bool status = node->data.getIsBorrowed();
    if (status)
    {
        cout << "该图书已借出,暂时不可借" << endl;
        return;
    }
    node->data.setIsBorrowed(!status);
    node->data.setBorrower(username);
    saveBooks();
    cout << "借阅成功!" << endl;
}

// 还书
void LibraryManager::returnBook(int id, string username)
{
    TreeNode *node = tree.searchBook(id);
    bool status = node->data.getIsBorrowed();
    if (!status)
    {
        cout << "该书任在库" << endl;
        return;
    }
    node->data.setIsBorrowed(!status);
    node->data.setBorrower("");
    saveBooks();
    cout << "还书成功" << endl;
}

// 显示个人所借书籍信息
void LibraryManager::showMyBooks(string username)
{
    vector<Book> all;
    tree.getAllBooks(all);
    cout << "=== " << username << " 的借阅清单 ===\n";
    cout << left << setw(20) << "ID" << setw(30) << "书名" << setw(30) << "作者" << setw(15) << "发布日期" << endl;
    int count = 0;

    for (auto book : all)
    {
        if (book.getBorrower() == username)
        {
            cout << left << setw(20) << book.getId() << setw(30) << book.getName() << setw(30) << book.getAuthor() << setw(15) << book.getPublishDate() << endl;
            count++;
        }
    }
    if (count == 0)
        cout << "你还没有借阅任何图书" << endl;
}

// 辅助函数:删除用户时需要将其名下所有图书还原为在馆状态
void LibraryManager::returnAllBooksByUser(string username)
{
    vector<Book> all;
    tree.getAllBooks(all);
    bool update = false;
    for (auto book : all)
    {
        if (book.getBorrower() == username)
        {
            TreeNode *node = tree.searchBook(book.getId());
            node->data.setBorrower("");
            node->data.setIsBorrowed(false);
            update = true;
        }
    }
    if (update)
    {
        saveBooks();
    }
}