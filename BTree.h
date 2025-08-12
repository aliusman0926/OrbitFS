#pragma once
#include <iostream>
#include "Queue.h"
#include<cmath>
using namespace std;

class TreeNode {
public:
    int* keys;
    string* values;
    int t;
    TreeNode** C;
    int keyCount;
    bool leaf;

public:
    TreeNode(int temp, bool bool_leaf);

    void insertNonFull(int k, string val);
    void splitChild(int i, TreeNode* y);
    void traverse();

    TreeNode* search(int k);

    int findKey(int k);
    void deletion(int k);
    void removeFromLeaf(int idx);
    void removeFromNonLeaf(int idx);
    int getPredecessor(int idx);
    string getPredecessorString(int idx);
    int getSuccessor(int idx);
    string getSuccessorString(int idx);
    void fill(int idx);
    void borrowFromPrev(int idx);
    void borrowFromNext(int idx);
    void merge(int idx);
    void addToQueue(Queue<string> &q);

    friend class BTree;
};

class BTree {
public:
    TreeNode* root;
    int t;

public:
    BTree(int order) {
        root = NULL;
        t = int(ceil(order / 2.0));
    }

    void traverse() {
        if (root != NULL)
            root->traverse();
    }

    void addQueue(Queue<string> &q)
    {
        if (root != NULL)
            root->addToQueue(q);
    }

    TreeNode* search(int k) {
        return (root == NULL) ? NULL : root->search(k);
    }

    void insert(int k, string val);

    void deletion(int k);
};

TreeNode::TreeNode(int t1, bool leaf1) {
    t = t1;
    leaf = leaf1;

    values = new string[2 * t - 1];
    keys = new int[2 * t - 1];
    C = new TreeNode * [2 * t];

    keyCount = 0;
}

void TreeNode::addToQueue(Queue<string> &q)
{
    int i;
    for (i = 0; i < keyCount; i++) {
        if (this->leaf == false)
            C[i]->traverse();
        q.push(values[i]);
    }
    if (leaf == false)
        C[i]->traverse();
}

void TreeNode::traverse() {
    //int i;
    //for (i = 0; i < keyCount; i++) {
    //    if (this->leaf == false)
    //        C[i]->traverse();
    //    /*cout << endl;*/
    //    cout << "\t" << keys[i]<< ", "<< values[i]; 
    //}
    //if (leaf == false)
    //    C[i]->traverse();
    //cout << endl;

    Queue<TreeNode*> q;
    q.push(this);

    while (!q.empty()) {
        int nodeCount = q.size();

        while (nodeCount > 0) {
            TreeNode* current = q.front();
            q.pop();

            for (int i = 0; i < current->keyCount; ++i)
                cout << "(" << current->keys[i] << ", " << current->values[i] << ") ";
            cout << endl;

            if (!current->leaf) {
                for (int i = 0; i <= current->keyCount; ++i) {
                    if (current->C[i])
                        q.push(current->C[i]);
                }
            }
            nodeCount--;
        }
        cout << endl;
    }
}

TreeNode* TreeNode::search(int k) {
    int i = 0;
    while (i < keyCount && k > keys[i])
        i++;

    if (keys[i] == k)
        return this;

    if (leaf == true)
        return NULL;

    return C[i]->search(k);
}

void TreeNode::insertNonFull(int k, string val) {
    int i = keyCount - 1;

    if (leaf == true) {
        while (i >= 0 && keys[i] > k) {
            values[i + 1] = values[i];
            keys[i + 1] = keys[i];
            i--;
        }
        values[i + 1] = val;
        keys[i + 1] = k;
        keyCount = keyCount + 1;
    }
    else {
        while (i >= 0 && keys[i] > k)
            i--;

        if (C[i + 1]->keyCount == 2 * t - 1) {
            splitChild(i + 1, C[i + 1]);

            if (keys[i + 1] < k)
                i++;
        }
        C[i + 1]->insertNonFull(k, val);
    }
}

void TreeNode::splitChild(int i, TreeNode* y) {
    TreeNode* z = new TreeNode(y->t, y->leaf);
    z->keyCount = t - 1;

    for (int j = 0; j < t - 1; j++)
    {
        z->values[j] = y->values[j + t];
        z->keys[j] = y->keys[j + t];
    }

    if (y->leaf == false) {
        for (int j = 0; j < t; j++)
            z->C[j] = y->C[j + t];
    }

    y->keyCount = t - 1;
    for (int j = keyCount; j >= i + 1; j--)
        C[j + 1] = C[j];

    C[i + 1] = z;

    for (int j = keyCount - 1; j >= i; j--)
    {
        values[j + 1] = values[j];
        keys[j + 1] = keys[j];
    }

    values[i] = y->values[t - 1];
    keys[i] = y->keys[t - 1];
    keyCount = keyCount + 1;
}

int TreeNode::findKey(int k) {
    int idx = 0;
    while (idx < keyCount && keys[idx] < k)
        ++idx;
    return idx;
}

// Deletion operation
void TreeNode::deletion(int k) {
    int idx = findKey(k);

    if (idx < keyCount && keys[idx] == k) {
        if (leaf)
            removeFromLeaf(idx);
        else
            removeFromNonLeaf(idx);
    }
    else {
        if (leaf) {
            cout << "The key " << k << " is does not exist in the tree\keyCount";
            return;
        }

        bool flag = ((idx == keyCount) ? true : false);

        if (C[idx]->keyCount < t)
            fill(idx);

        if (flag && idx > keyCount)
            C[idx - 1]->deletion(k);
        else
            C[idx]->deletion(k);
    }
    return;
}

// Remove from the leaf
void TreeNode::removeFromLeaf(int idx) {
    for (int i = idx + 1; i < keyCount; ++i)
    {
        values[i - 1] = values[i];
        keys[i - 1] = keys[i];
    }
    keyCount--;

    return;
}

// Delete from non leaf node
void TreeNode::removeFromNonLeaf(int idx) {
    int k = keys[idx];

    if (C[idx]->keyCount >= t) {
        int pred = getPredecessor(idx);
        string predecessor = getPredecessorString(idx);
        values[idx] = predecessor;
        keys[idx] = pred;
        C[idx]->deletion(pred);
    }

    else if (C[idx + 1]->keyCount >= t) {
        int succ = getSuccessor(idx);
        string successor = getSuccessorString(idx);
        values[idx] = successor;
        keys[idx] = succ;
        C[idx + 1]->deletion(succ);
    }

    else {
        merge(idx);
        C[idx]->deletion(k);
    }
    return;
}

int TreeNode::getPredecessor(int idx) {
    TreeNode* cur = C[idx];
    while (!cur->leaf)
        cur = cur->C[cur->keyCount];

    return cur->keys[cur->keyCount - 1];
}
string TreeNode::getPredecessorString(int idx) {
    TreeNode* cur = C[idx];
    while (!cur->leaf)
        cur = cur->C[cur->keyCount];

    return cur->values[cur->keyCount - 1];
}

int TreeNode::getSuccessor(int idx) {
    TreeNode* cur = C[idx + 1];
    while (!cur->leaf)
        cur = cur->C[0];

    return cur->keys[0];
}
string TreeNode::getSuccessorString(int idx) {
    TreeNode* cur = C[idx + 1];
    while (!cur->leaf)
        cur = cur->C[0];

    return cur->values[0];
}

void TreeNode::fill(int idx) {
    if (idx != 0 && C[idx - 1]->keyCount >= t)
        borrowFromPrev(idx);

    else if (idx != keyCount && C[idx + 1]->keyCount >= t)
        borrowFromNext(idx);

    else {
        if (idx != keyCount)
            merge(idx);
        else
            merge(idx - 1);
    }
    return;
}

// Borrow from previous
void TreeNode::borrowFromPrev(int idx) {
    TreeNode* child = C[idx];
    TreeNode* sibling = C[idx - 1];

    for (int i = child->keyCount - 1; i >= 0; --i)
    {
        child->values[i + 1] = child->values[i];
        child->keys[i + 1] = child->keys[i];
    }

    if (!child->leaf) {
        for (int i = child->keyCount; i >= 0; --i)
            child->C[i + 1] = child->C[i];
    }
    child->values[0] = values[idx - 1];
    child->keys[0] = keys[idx - 1];

    if (!child->leaf)
        child->C[0] = sibling->C[sibling->keyCount];

    values[idx - 1] = sibling->values[sibling->keyCount - 1];
    keys[idx - 1] = sibling->keys[sibling->keyCount - 1];

    child->keyCount += 1;
    sibling->keyCount -= 1;

    return;
}

// Borrow from the next
void TreeNode::borrowFromNext(int idx) {
    TreeNode* child = C[idx];
    TreeNode* sibling = C[idx + 1];

    child->values[(child->keyCount)] = values[idx];
    child->keys[(child->keyCount)] = keys[idx];

    if (!(child->leaf))
        child->C[(child->keyCount) + 1] = sibling->C[0];

    values[idx] = sibling->values[0];
    keys[idx] = sibling->keys[0];

    for (int i = 1; i < sibling->keyCount; ++i)
    {
        sibling->values[i - 1] = sibling->values[i];
        sibling->keys[i - 1] = sibling->keys[i];
    }


    if (!sibling->leaf) {
        for (int i = 1; i <= sibling->keyCount; ++i)
            sibling->C[i - 1] = sibling->C[i];
    }

    child->keyCount += 1;
    sibling->keyCount -= 1;

    return;
}

// Merge
void TreeNode::merge(int idx) {
    TreeNode* child = C[idx];
    TreeNode* sibling = C[idx + 1];

    child->values[t - 1] = values[idx];
    child->keys[t - 1] = keys[idx];

    for (int i = 0; i < sibling->keyCount; ++i)
    {
        child->values[i + t] = sibling->values[i];
        child->keys[i + t] = sibling->keys[i];
    }
    if (!child->leaf) {
        for (int i = 0; i <= sibling->keyCount; ++i)
            child->C[i + t] = sibling->C[i];
    }

    for (int i = idx + 1; i < keyCount; ++i)
    {
        values[i - 1] = values[i];
        keys[i - 1] = keys[i];
    }
    for (int i = idx + 2; i <= keyCount; ++i)
        C[i - 1] = C[i];

    child->keyCount += sibling->keyCount + 1;
    keyCount--;

    delete (sibling);
    return;
}

//Insertion in a B-Tree
void BTree::insert(int k, string val) {
    if (root == NULL) {
        root = new TreeNode(t, true);
        root->keys[0] = k;
        root->values[0] = val;
        root->keyCount = 1;
    }
    else {
        if (root->keyCount == 2 * t - 1) {
            TreeNode* s = new TreeNode(t, false);

            s->C[0] = root;

            s->splitChild(0, root);

            int i = 0;
            if (s->keys[0] < k)
                i++;
            s->C[i]->insertNonFull(k, val);

            root = s;
        }
        else
            root->insertNonFull(k, val);
    }
}

// Delete Operation
void BTree::deletion(int k) {
    if (!root) {
        return;
    }

    root->deletion(k);

    if (root->keyCount == 0) {
        TreeNode* tmp = root;
        if (root->leaf)
            root = NULL;
        else
            root = root->C[0];

        delete tmp;
    }
    return;
}
