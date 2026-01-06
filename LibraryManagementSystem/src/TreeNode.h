#ifndef TREENODE_H
#define TREENODE_H

#include <bits/stdc++.h>
#include "Book.h"
using namespace std;

struct TreeNode
{
    Book data;
    int height;
    TreeNode *left;
    TreeNode *right;
    TreeNode(Book book) : data(book), height(1), left(nullptr), right(nullptr) {}
};

#endif