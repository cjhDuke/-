#include <bits/stdc++.h>
#include "AVLTree.h"

using namespace std;

AVLTree::AVLTree() : root(nullptr) {}

// 获取树的高度
int AVLTree::getHeight(TreeNode *node)
{
    return node ? node->height : 0;
}

// 获取当前节点的平衡值
int AVLTree::getBalance(TreeNode *node)
{
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

// 更新树的高度
void AVLTree::updateHeight(TreeNode *node)
{
    if (node)
        node->height = max(getHeight(node->left), getHeight(node->right)) + 1;
}

// 右旋，LL型
TreeNode *AVLTree::rotateRight(TreeNode *root)
{
    TreeNode *temp = root->left;
    root->left = temp->right;
    temp->right = root;

    updateHeight(root);
    updateHeight(temp);

    return temp;
}

// 左旋，RR型
TreeNode *AVLTree::rotateLeft(TreeNode *root)
{
    TreeNode *temp = root->right;
    root->right = temp->left;
    temp->left = root;

    updateHeight(root);
    updateHeight(temp);

    return temp;
}

// 左右旋，LR型
TreeNode *AVLTree::rotateLeftRight(TreeNode *root)
{
    root->left = rotateLeft(root->left);
    return rotateRight(root);
}

// 右左旋，RL型
TreeNode *AVLTree::rotateRightLeft(TreeNode *root)
{
    root->right = rotateRight(root->right);
    return rotateLeft(root);
}

// 插入节点
TreeNode *AVLTree::insert(TreeNode *root, Book book)
{
    if (root == nullptr)
    {
        return new TreeNode(book);
    }
    if (book.getId() < root->data.getId())
    {
        root->left = insert(root->left, book);
        updateHeight(root);
        if (getBalance(root) == 2)
        {
            if (book.getId() < root->left->data.getId())
            {
                root = rotateRight(root);
            }
            else
            {
                root = rotateLeftRight(root);
            }
        }
    }
    else
    {
        root->right = insert(root->right, book);
        updateHeight(root);
        if (getBalance(root) == -2)
        {
            if (book.getId() >= root->right->data.getId())
            {
                root = rotateLeft(root);
            }
            else
            {
                root = rotateRightLeft(root);
            }
        }
    }
    return root;
}

// 辅助函数：找到以当前节点为根的最小值的节点
TreeNode *AVLTree::findMin(TreeNode *root)
{
    while (root->left != nullptr)
        root = root->left;
    return root;
}

// 中序遍历
void AVLTree::inOrder(TreeNode *root, vector<Book> &books)
{
    if (root == nullptr)
        return;
    inOrder(root->left, books);
    books.push_back(root->data);
    inOrder(root->right, books);
}

// 移除节点
TreeNode *AVLTree::remove(TreeNode *root, int id)
{
    if (root == nullptr)
    {
        return nullptr;
    }
    else if (id < root->data.getId())
    {
        root->left = remove(root->left, id);
    }
    else if (id > root->data.getId())
    {
        root->right = remove(root->right, id);
    }
    else
    {
        // 如果非同时拥有两个子节点则直接删除
        if ((root->left == nullptr) || (root->right == nullptr))
        {
            TreeNode *temp = root->left ? root->left : root->right;
            TreeNode *toDelete = root;
            root = temp;
            delete toDelete;
        }
        // 若有两个子节点需要将此节点的值更新为以右孩子节点为根的最小值，然后删除那个节点
        else
        {
            TreeNode *temp = findMin(root->right);
            root->data = temp->data;
            root->right = remove(root->right, temp->data.getId());
        }
    }

    // 删除节点后需要更新树的信息，可能存在旋转操作
    updateHeight(root);

    if (getBalance(root) == 2)
    {
        if (getHeight(root->left->left) >= getHeight(root->left->right))
        {
            root = rotateRight(root);
        }
        else
        {
            root = rotateLeftRight(root);
        }
    }
    else if (getBalance(root) == -2)
    {
        if (getHeight(root->right->right) >= getHeight(root->right->left))
        {
            root = rotateLeft(root);
        }
        else
        {
            root = rotateRightLeft(root);
        }
    }
    return root;
}

// 公共函数：添加书本
void AVLTree::addBook(Book book)
{
    root = insert(root, book);
}

// 公共函数：删除书本
void AVLTree::deleteBook(int id)
{
    root = remove(root, id);
}

// 公共函数：寻找书本（根据id）
TreeNode *AVLTree::searchBook(int id)
{
    TreeNode *curr = root;
    while (curr != nullptr)
    {
        if (curr->data.getId() == id)
            return curr;
        else
            curr = (curr->data.getId() > id) ? curr->left : curr->right;
    }
    return nullptr;
}

// 公共函数：获取所有书本
void AVLTree::getAllBooks(vector<Book> &books)
{
    inOrder(root, books);
}