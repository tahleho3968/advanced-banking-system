#include "../include/banking.h"

// ============================================================
//  AVL TREE IMPLEMENTATION
// ============================================================

AVLNode* avlRoot = nullptr;

AVLNode::AVLNode(int k, Account* acc) : key(k), account(acc), left(nullptr), right(nullptr), height(1) {}

int getHeight(AVLNode* n) { return n ? n->height : 0; }

int getBalance(AVLNode* n) { return n ? getHeight(n->left) - getHeight(n->right) : 0; }

void updateHeight(AVLNode* n) { if (n) n->height = 1 + max(getHeight(n->left), getHeight(n->right)); }

AVLNode* rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeight(y);
    updateHeight(x);
    return x;
}

AVLNode* rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

AVLNode* balance(AVLNode* n) {
    updateHeight(n);
    int bf = getBalance(n);
    if (bf > 1) {
        if (getBalance(n->left) < 0) n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    if (bf < -1) {
        if (getBalance(n->right) > 0) n->right = rotateRight(n->right);
        return rotateLeft(n);
    }
    return n;
}

AVLNode* avlInsert(AVLNode* n, int key, Account* acc) {
    if (!n) return new AVLNode(key, acc);
    if (key < n->key) n->left = avlInsert(n->left, key, acc);
    else if (key > n->key) n->right = avlInsert(n->right, key, acc);
    return balance(n);
}

Account* avlSearch(AVLNode* n, int key) {
    if (!n) return nullptr;
    if (key == n->key) return n->account;
    return key < n->key ? avlSearch(n->left, key) : avlSearch(n->right, key);
}

void avlDestroy(AVLNode* n) {
    if (!n) return;
    avlDestroy(n->left);
    avlDestroy(n->right);
    delete n;
}

// ============================================================
//  TRIE IMPLEMENTATION
// ============================================================

TrieNode* trieRoot = new TrieNode();

TrieNode::TrieNode() : isEnd(false) {}

void trieInsert(const string& name, Account* acc) {
    TrieNode* current = trieRoot;
    string lowerName = name;
    toLower(lowerName);
    for (char c : lowerName) {
        if (!current->children[c]) current->children[c] = new TrieNode();
        current = current->children[c];
    }
    current->isEnd = true;
    current->accounts.push_back(acc);
}

void trieCollect(TrieNode* node, vector<Account*>& results) {
    if (node->isEnd) results.insert(results.end(), node->accounts.begin(), node->accounts.end());
    for (auto& p : node->children) trieCollect(p.second, results);
}

vector<Account*> trieSearch(const string& prefix) {
    TrieNode* current = trieRoot;
    string lowerPrefix = prefix;
    toLower(lowerPrefix);
    for (char c : lowerPrefix) {
        if (!current->children[c]) return {};
        current = current->children[c];
    }
    vector<Account*> results;
    trieCollect(current, results);
    return results;
}

void trieDestroy(TrieNode* node) {
    for (auto& p : node->children) trieDestroy(p.second);
    delete node;
}
