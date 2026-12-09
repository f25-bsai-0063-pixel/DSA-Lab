#include <iostream>
using namespace std;

bool c = false;

struct node
{
	int data;
	node *left;
	node *right;
};

struct node *getnode(int data)
{
	node *newnode = new node;
	newnode->data = data;
	newnode->left = NULL;
	newnode->right = NULL;
	return newnode;
}

struct node *Insert(struct node *root, int data)
{

	if (root == NULL)
	{
		return getnode(data);
	}

	if (data <= root->data)
	{
		root->left = Insert(root->left, data);
	}

	if (data > root->data)
	{
		root->right = Insert(root->right, data);
	}
	return root;
}

void Inorder(struct node *root)
{
	if (root != NULL)
	{
		Inorder(root->left);
		cout << root->data << " ";
		Inorder(root->right);
	}
}

void Preorder(struct node *root)
{
	if (root != NULL)
	{
		cout << root->data << " ";
		Preorder(root->left);
		Preorder(root->right);
	}
}

void Postorder(struct node *root)
{
	if (root != NULL)
	{
		Postorder(root->left);
		Postorder(root->right);
		cout << root->data << " ";
	}
}

bool Search(node *root, int value)
{
	if (root == NULL)
	{
		return false;
	}

	else if (root->data == value)
	{
		return true;
	}

	else if (value < root->data)
	{
		Search(root->left, value);
	}
	else if (value > root->data)
	{
		Search(root->right, value);
	}
}

node *findMin(node *root)
{
	while (root->left != NULL)
	{
		root = root->left;
	}
	return root;
}

node *findMax(node *root)
{
	while (root->right != NULL)
	{
		root = root->right;
	}
	return root;
}

node *Delete(node *root, int value)
{
	c = Search(root, value);

	if (root == NULL)
	{
		return root;
	}

	else if (value < root->data)
	{
		root->left = Delete(root->left, value);
	}

	else if (value > root->data)
	{
		root->right = Delete(root->right, value);
	}

	else
	{
		if (root->left == NULL && root->right == NULL)
		{
			delete root;
			root = NULL;
			return root;
		}
		else if (root->left == NULL)
		{
			struct node *temp = root;
			root = root->right;
			delete temp;
			return root;
		}
		else if (root->right == NULL)
		{
			struct node *temp = root;
			root = root->left;
			delete temp;
			return root;
		}

		else
		{
			struct node *temp = findMax(root->left);
			root->data = temp->data;
			root->left = Delete(root->left, temp->data);
		}
	}
	return root;
}

int main()
{

	node *root = NULL;
	root = Insert(root, 450);
	Insert(root, 350);
	Insert(root, 200);
	Insert(root, 300);
	Insert(root, 250);
	Insert(root, 470);
	Insert(root, 500);
	Insert(root, 100);

	cout << "\n<----- INORDER TRAVERSAL ----->\n";
	Inorder(root);
	cout << endl;
	cout << "\n<----- PREORDER TRAVERSAL ----->\n";
	Preorder(root);
	cout << endl;
	cout << "\n<----- POSTORDER TRAVERSAL ----->\n";
	Postorder(root);
	cout << endl;
	cout << endl;

	int A = Search(root, 500);
	if (A != 0)
	{
		cout << "Value Found!!!" << endl;
	}
	else
	{
		cout << "VALUE NOT FOUND!!!" << endl;
	}

	cout << "----- AFTER DELETION ----- " << endl;
	Delete(root, 450);
	Inorder(root);
	Delete(root, 450);
	Delete(root, 500);
	cout << endl
		 << endl;
	Inorder(root);

	return 0;
}
