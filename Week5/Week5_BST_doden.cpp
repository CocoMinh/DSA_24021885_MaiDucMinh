#include <iostream>
using namespace std;

struct Node {
    int key;
    bool red;
    Node* left;
    Node* right;
};

bool isRed(Node* h) {
    if (h == NULL) return false;
    return h->red;
}

Node* rotateLeft(Node* h) {
    Node* x = h->right;
    h->right = x->left;
    x->left = h;
    x->red = h->red;
    h->red = true;
    return x;
}

Node* rotateRight(Node* h) {
    Node* x = h->left;
    h->left = x->right;
    x->right = h;
    x->red = h->red;
    h->red = true;
    return x;
}

void flipColors(Node* h) {
    h->red = !h->red;
    h->left->red = !h->left->red;
    h->right->red = !h->right->red;
}

Node* insert(Node* h, int key) {
    if (h == NULL) {
        Node* p = new Node;
        p->key = key;
        p->red = true;
        p->left = NULL;
        p->right = NULL;
        return p;
    }

    if (key < h->key) {
        h->left = insert(h->left, key);
    } else if (key > h->key) {
        h->right = insert(h->right, key);
    }

    if (isRed(h->right) && !isRed(h->left)) {
        h = rotateLeft(h);
    }
    if (isRed(h->left) && isRed(h->left->left)) {
        h = rotateRight(h);
    }
    if (isRed(h->left) && isRed(h->right)) {
        flipColors(h);
    }
    return h;
}

void printTree(Node* h, int depth) {
    if (h == NULL) return;
    for (int i = 0; i < depth; i++) cout << "    ";
    cout << h->key;
    if (h->red) cout << " (R)";
    else cout << " (B)";
    cout << endl;
    printTree(h->left, depth + 1);
    printTree(h->right, depth + 1);
}

void printAll(Node* h) {
    if (h == NULL) return;
    printAll(h->left);
    cout << h->key << " ";
    printAll(h->right);
}

int main() {
    Node* root = NULL;
    int a[5] = {1, 2, 3, 4, 5};

    for (int i = 0; i < 5; i++) {
        root = insert(root, a[i]);
        root->red = false;
    }

    printTree(root, 0);
    printAll(root);
    cout << endl;
    return 0;
}
