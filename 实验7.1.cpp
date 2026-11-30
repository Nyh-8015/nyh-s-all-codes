#include <iostream>
using namespace std;

typedef char ElemType;
typedef struct BiTNode
{
	ElemType data;
	struct BiTNode* lchild, * rchild;
} BiTNode, * BiTree;

/*按先序序列创建二叉树，#表示空*/
void CreateBuTree(BiTree& T)
{
	char ch;
	cin >> ch;
	if (ch == '#')
	{
		T = NULL;
	}
	else
	{
		T = new BiTNode;
		if (T == NULL)
		{
			cout << "内存分配失败！" << endl;
			exit(1);
		}
		T->data = ch;
		CreateBuTree(T->lchild);
		CreateBuTree(T->rchild);
	}
}

/*先序遍历二叉树*/
void PreOrder(BiTree T)
{
	if (T != NULL)
	{
		cout << T->data << " ";
		PreOrder(T->lchild);
		PreOrder(T->rchild);
	}
}

/*中序遍历二叉树*/
void InOrder(BiTree T)
{
	if (T != NULL)
	{
		InOrder(T->lchild);
		cout << T->data << " ";
		InOrder(T->rchild);
	}
}

/*后序释放*/
void DestroyTree(BiTree& T)
{
	if (T != NULL)
	{
		DestroyTree(T->lchild);
		DestroyTree(T->rchild);
		delete T;
		T = NULL;
	}
}


int main()
{
	BiTree root = NULL;
	cout << "请输入先序序列（#表示空）：" << endl;
	CreateBuTree(root);

	cout << "先序遍历" << endl;
	PreOrder(root);
	cout << endl;

	cout << "中序遍历" << endl;
	InOrder(root);
	cout << endl;

	DestroyTree(root);
	return 0;
}