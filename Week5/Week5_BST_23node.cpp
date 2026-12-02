#include <iostream>
using namespace std;

struct Node {
    int n;
    int k[3];
    Node* c[4];
};

Node* newNode() {
    Node* p = new Node;
    p->n = 0;
    for (int i = 0; i < 4; i++) p->c[i] = NULL;
    return p;
}

Node* ins(Node* h, int x, int* up) {
    int i = 0;
    while (i < h->n && x > h->k[i]) i++;

    Node* r = NULL;
    if (h->c[0] != NULL) {
        r = ins(h->c[i], x, up);
        if (r == NULL) return NULL;
        x = *up;
    }

    for (int j = h->n; j > i; j--) h->k[j] = h->k[j - 1];
    for (int j = h->n + 1; j > i + 1; j--) h->c[j] = h->c[j - 1];

    h->k[i] = x;
    h->c[i + 1] = r;
    h->n++;

    if (h->n < 3) return NULL;

    Node* nr = newNode();
    nr->n = 1;
    nr->k[0] = h->k[2];
    nr->c[0] = h->c[2];
    nr->c[1] = h->c[3];

    *up = h->k[1];
    h->n = 1;
    h->c[2] = NULL;
    h->c[3] = NULL;
    return nr;
}

Node* insert(Node* root, int x) {
    if (root == NULL) {
        root = newNode();
        root->n = 1;
        root->k[0] = x;
        return root;
    }

    int up;
    Node* r = ins(root, x, &up);
    if (r == NULL) return root;

    Node* nr = newNode();
    nr->n = 1;
    nr->k[0] = up;
    nr->c[0] = root;
    nr->c[1] = r;
    return nr;
}

void printAll(Node* h) {
    if (h == NULL) return;
    for (int i = 0; i < h->n; i++) {
        printAll(h->c[i]);
        cout << h->k[i] << " ";
    }
    printAll(h->c[h->n]);
}

int main() {
    Node* root = NULL;
    int a[5] = {1, 2, 3, 4, 5};

    for (int i = 0; i < 5; i++) {
        root = insert(root, a[i]);
    }

    printAll(root);
    cout << endl;
    return 0;
}
