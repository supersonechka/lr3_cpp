#ifndef TREE_H
#define TREE_H

#include <iostream>
#include <string>
#include <fstream>
#include <cstring>
using namespace std;

class BinarySearchTree {
private:
    struct TreeNode {
        int data;
        TreeNode* left;
        TreeNode* right;
        TreeNode(int val) : data(val), left(nullptr), right(nullptr) {}
    };
    
    TreeNode* root;
    char name[20];
    
    // Вспомогательные приватные методы
    TreeNode* insert(TreeNode* node, int value);
    TreeNode* remove(TreeNode* node, int value);
    TreeNode* findMin(TreeNode* node);
    bool search(TreeNode* node, int value) const;
    void destroy(TreeNode* node);
    void inOrder(TreeNode* node, int* result, int& index) const;
    void saveInOrder(TreeNode* node, ofstream& file) const;
    int countNodes(TreeNode* node) const;
    TreeNode* buildBalancedBST(int* arr, int start, int end);
    
public:
    BinarySearchTree();
    ~BinarySearchTree();
    
    void setName(const char* name);
    const char* getName() const;
    
    // Основные операции
    void insert(int value);
    bool remove(int value);
    bool search(int value) const;
    
    // Дополнительные методы
    void clear();
    void print() const;
    
    // Сериализация
    void save(ofstream& file) const;
    void load(ifstream& file);
};

#endif
