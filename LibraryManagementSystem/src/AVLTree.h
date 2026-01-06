#ifndef AVLTREE_H
#define AVLTREE_H

#include <bits/stdc++.h>
#include "TreeNode.h"
using namespace std;

class AVLTree
{
public:
    AVLTree();
    void addBook(Book b);
    void deleteBook(int id);
    TreeNode *searchBook(int id);
    void getAllBooks(vector<Book> &books);

private:
    TreeNode *root;
    int getHeight(TreeNode *root);
    int getBalance(TreeNode *root);
    void updateHeight(TreeNode *root);
    TreeNode *rotateRight(TreeNode *root);
    TreeNode *rotateLeft(TreeNode *root);
    TreeNode *rotateLeftRight(TreeNode *root);
    TreeNode *rotateRightLeft(TreeNode *root);
    TreeNode *remove(TreeNode *root, int id);
    TreeNode *insert(TreeNode *root, Book book);
    TreeNode *findMin(TreeNode *root);
    void inOrder(TreeNode *root, vector<Book> &books);
};

#include "AVLTree.cpp"

#endif