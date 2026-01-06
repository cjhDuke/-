#ifndef BOOK_H
#define BOOK_H

#include <bits/stdc++.h>
using namespace std;

class Book
{
public:
    Book() {}
    Book(int id, string name, string author, string publishDate, bool isBorrowed, string borrower)
    {
        this->id = id;
        this->name = name;
        this->author = author;
        this->publishDate = publishDate;
        this->isBorrowed = isBorrowed;
        this->borrower = borrower;
    }

    // 返回书这类中的内容
    int getId() const
    {
        return this->id;
    }

    string getName() const
    {
        return this->name;
    }

    string getAuthor() const
    {
        return this->author;
    }

    string getPublishDate() const
    {
        return this->publishDate;
    }

    bool getIsBorrowed() const
    {
        return this->isBorrowed;
    }

    string getBorrower() const
    {
        return this->borrower;
    }

    // 设置
    void setId(int id)
    {
        this->id = id;
    }

    void setName(string name)
    {
        this->name = name;
    }

    void setAuthor(string author)
    {
        this->author = author;
    }

    void setPublishDate(string publishDate)
    {
        this->publishDate = publishDate;
    }

    void setIsBorrowed(bool isBorrowed)
    {
        this->isBorrowed = isBorrowed;
    }

    void setBorrower(string borrower)
    {
        this->borrower = borrower;
    }

    // 打印书的全部信息
    void printInformation()
    {
        cout << "Id:" << id << endl;
        cout << "书名:" << name << endl;
        cout << "作者:" << author << endl;
        cout << "发行日期:" << publishDate << endl;
        cout << "当前状态:[" << ((isBorrowed) ? "借出]" : "在馆]") << endl;
    }

private:
    int id;
    string name;
    string author;
    string publishDate;
    bool isBorrowed;
    string borrower;
};

#endif