#ifndef BST_H
#define BST_H

#include <iostream>
using namespace std;

class BST{
	private:
		struct Node {
			int data;
			Node* left;
			Node* right;
		};
		
		Node *root;
		
		void insert(Node* &root, Node* &newNode) {
			if (root == nullptr)
				root = newNode;
			else if (newNode->data < root->data)
				insert(root->left, newNode);
			else
				insert(root->right, newNode);
		}

		// this one
		bool search(Node* root, int target) {
			// TODO Part 2: Implement recursive BST search.
			Node* nodePtr = root;

			if (nodePtr->data == target)
				return true;
			else if (target < nodePtr->data)
				nodePtr = nodePtr->left;
			else
				nodePtr = nodePtr->right;
			
			return false;
		}

		// this one
		// https://www.geeksforgeeks.org/cpp/binary-tree-level-order-traversal-in-cpp/
		int height(Node* root) {
			// TODO Part 3: Implement recursive tree height.
			// Height is measured in edges: empty tree = -1, leaf = 0.
			if (root == nullptr){ // if there is no tree hight
				return -1;
			}
			int leftH = height(root -> left); //finds hight of left side
			int rightH = height(root -> right); //finds hight of right side
			
			return max(leftH, rightH) +1;
		}

		void destroyTree(Node* nodePtr) {
			if (nodePtr == nullptr) 
				return;
			destroyTree(nodePtr->left);
			destroyTree(nodePtr->right);
			delete nodePtr;
		}

		void runSearchTests(Node* root) {
			int targets[] = {40, 10, 65, 90};
			for (int i=0; i<4; i++) {
				cout << "Search " << targets[i] << ": ";
				if(search(root, targets[i]))
					cout << "Found\n";
				else
					cout << "Not Found\n";
			}
		}
		
	public:
		BST(){
			root = NULL;
			cout << "\n\nTree was created in constructor.\n\n";
		}
		~BST(){
			destroyTree(root);
			cout << "\n\nTree was destroyed in destructor.\n\n";
		}
		void insert(int data){
			Node* newNode;
			newNode = new Node;
			newNode->data = data;
			newNode->left = NULL;
			newNode->right = NULL;
			
			insert(root, newNode);			
		}
		
		void destroyTree(){
			destroyTree(root);
			root = NULL;
		}
		
		void searchTests(){
			runSearchTests(root);
		}
		
		int getHeight(){
			return height(root);
		}
};

#endif