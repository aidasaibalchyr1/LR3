#ifndef COMPLETE_TREE_H
#define COMPLETE_TREE_H

#include <iostream>
#include <string>
#include <cstdint>

using namespace std;

class CompleteTree {
private:
    struct TreeNode {
        string value;
        TreeNode* left;
        TreeNode* right;
    };

    TreeNode* root;
    int size;
    static bool findNode(const TreeNode* node, const string& val);
    static void destroyNode(TreeNode* node);
    void save(const string& path, bool binary) const;
    void load(const string& path, bool binary);

public:
    CompleteTree();
    ~CompleteTree();
    CompleteTree(const CompleteTree& other) = delete;
    CompleteTree& operator=(const CompleteTree& other) = delete;
    void insert(const string& val);
    bool find(const string& val) const;
    bool isComplete() const;
    int length() const;
    void print(ostream& output = cout) const;
    void clear();
    void saveToBinary(const string& path) const;
    void loadFromBinary(const string& path);
    void saveToText(const string& path) const;
    void loadFromText(const string& path);
};

#endif
