#include <iostream>
using namespace std;

struct Node {
	int key;
	Node* left;
	Node* right;
};

Node* makeNode(int key){
	Node* p = new Node;
	p->key = key;
	p->left = NULL;
	p->right = NULL;
	return p;
}

Node* insert(Node* root, int key){
	if (root == NULL) return makeNode(key);
	
	if (key < root->key){
		root->left = insert(root->left, key);
	} else if (key > root->key) {
		root->right = insert(root->right, key);
	}
	return root;
}

void printAll(Node* root){
	if (root == NULL) return;
	printAll(root->left);
	cout << root->key << " ";
	printAll(root->right);
}

int main(){
	Node* root = NULL;
	int a[7] = {5, 3, 7, 2, 4, 6, 8};
	
	for (int i=0; i<7; i++){
		root = insert(root, a[i]);
	}
	printAll(root);
	cout << endl;
	return 0;
}
