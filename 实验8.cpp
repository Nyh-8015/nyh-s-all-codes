#include <iostream>
using namespace std;

typedef char ElemType;

typedef struct BiTNode {
    ElemType data;
    struct BiTNode* lchild, * rchild;
} BiTNode, * BiTree;

//建树
void CreateBiTree(BiTree& T)
{
    char ch;
    cin >> ch;
    if (ch == '#') {
        T = NULL;
    }
    else {
        T = new BiTNode;
        T->data = ch;
        CreateBiTree(T->lchild);
        CreateBiTree(T->rchild);
    }
}

//先序遍历
void PreOrder(BiTree T)
{
    if (T == NULL)
        return;
    cout << T->data << ' ';
    PreOrder(T->lchild);
    PreOrder(T->rchild);
}

// 释放
void DestroyBiTree(BiTree& T)
{
    if (T == NULL)
        return;
    DestroyBiTree(T->lchild);
    DestroyBiTree(T->rchild);
    delete T;
    T = NULL;
}

void LeveOrder(BiTree T)
{
    if (T == NULL)
        return;
    BiTree q[100];
    int front = 0, rear = 0;
    q[rear++] = T;
    while (front != rear)
    {
        BiTree p = q[front++];
        cout << p->data << ' ';
        if (p->lchild != NULL)
            q[rear++] = p->lchild;
        if (p->rchild != NULL)
            q[rear++] = p->rchild;
    }
}

int NodeCount(BiTree T)
{
    if (T == NULL)
        return 0;
    return NodeCount(T->lchild) + NodeCount(T->rchild) + 1;
}

int LeafCount(BiTree T)
{
    if (T == NULL)
        return 0;
    if (T->lchild == NULL && T->rchild == NULL)
        return 1;
    return LeafCount(T->lchild) + LeafCount(T->rchild);
}

int TreeDepth(BiTree T)
{
    if (T == NULL)
        return 0;
    int leftDepth = TreeDepth(T->lchild);
    int rightDepth = TreeDepth(T->rchild);
    if (leftDepth > rightDepth)
        return leftDepth + 1;
    else
        return rightDepth + 1;
}


int main()
{
    BiTree root = NULL;

    cout << "请输入先序序列(#表示空):" << endl;
    CreateBiTree(root);

    cout << "先序遍历结果: ";
    PreOrder(root);
    cout << endl;

    cout << "层序遍历结果: ";
    LeveOrder(root);
    cout << endl;

    cout << "节点总数: " << NodeCount(root) << endl;

    cout << "叶子节点数: " << LeafCount(root) << endl;

    cout << "树的深度: " << TreeDepth(root) << endl;
    DestroyBiTree(root);
    return 0;
}
