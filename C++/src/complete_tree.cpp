#include "complete_tree.h"
#include "serialization.h"
#include <utility>
#include <queue>

CompleteTree::CompleteTree() : root(nullptr), size(0) {}

CompleteTree::~CompleteTree() {
    clear();
}

void CompleteTree::insert(const string& val) {
    TreeNode* newNode = new TreeNode{val, nullptr, nullptr};
    size++;
    if (root == nullptr) {
        root = newNode;
        return;
    }
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* cur = q.front();
        q.pop();
        if (cur->left == nullptr) {
            cur->left = newNode;
            break;
        } else {
            q.push(cur->left);
        }
        if (cur->right == nullptr) {
            cur->right = newNode;
            break;
        } else {
            q.push(cur->right);
        }
    }
}

bool CompleteTree::findNode(const TreeNode* node, const string& val){
    if (node == nullptr) {
        return false;
    }
    if (node->value == val) {
        return true;
    }
    return findNode(node->left, val) || findNode(node->right, val);
}

bool CompleteTree::find(const string& val) const {
    return findNode(root, val);
}

bool CompleteTree::isComplete() const {
    if (root == nullptr) return true;
    queue<const TreeNode*> q;
    q.push(root);
    bool foundNull = false;
    while (!q.empty()) {
        const TreeNode* cur = q.front();
        q.pop();
        if (cur == nullptr) {
            foundNull = true;
        } else {
            if (foundNull) return false;
            q.push(cur->left);
            q.push(cur->right);
        }
    }
    return true;
}

void CompleteTree::print(ostream& output) const {
    if (root == nullptr) {
        output << "[]\n";
        return;
    }
    queue<const TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        int levelSize = q.size();
        for (int i = 0; i < levelSize; ++i) {
            const TreeNode* cur = q.front();
            q.pop();
            output << cur->value << " ";
            if (cur->left) q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
        output << "\n";
    }
}

int CompleteTree::length() const {
    return size;
}

void CompleteTree::destroyNode(TreeNode* node) {
    if (node == nullptr) {
        return;
    }
    destroyNode(node->left);
    destroyNode(node->right);
    delete node;
}

void CompleteTree::clear() {
    destroyNode(root);
    root = nullptr;
    size = 0;
}

void CompleteTree::save(const string& path, bool binary) const {
    FileWriter file(path, "CompleteTree", binary, size);
    queue<const TreeNode*> q;
    if (root) q.push(root);
    while (!q.empty()) {
        const TreeNode* cur = q.front();
        q.pop();
        file.write(cur->value);
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
    file.finish();
}

void CompleteTree::load(const string& path, bool binary) {
    FileReader file(path, "CompleteTree", binary);
    CompleteTree replacement;
    for (int i = 0; i < file.size(); i++) {
        replacement.insert(file.read());
    }
    file.finish();
    swap(root, replacement.root);
    swap(size, replacement.size);
}

void CompleteTree::saveToBinary(const string& path) const {
    save(path, true);
}

void CompleteTree::loadFromBinary(const string& path) {
    load(path, true);
}

void CompleteTree::saveToText(const string& path) const {
    save(path, false);
}

void CompleteTree::loadFromText(const string& path) {
    load(path, false);
}
