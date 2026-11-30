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

//先序遍历（任务2）
void PreOrder(BiTree T)
{
    if (T == NULL)
        return;
    cout << T->data << ' ';
    PreOrder(T->lchild);
    PreOrder(T->rchild);
}

// 释放（养成习惯
void DestroyBiTree(BiTree& T)
{
    if (T == NULL)
        return;
    DestroyBiTree(T->lchild);
    DestroyBiTree(T->rchild);
    delete T;
    T = NULL;
}

int main()
{
    BiTree root = NULL;

    cout << "请输入先序序列(#表示空):" << endl;
    CreateBiTree(root);

    cout << "先序遍历结果: ";
    PreOrder(root);
    cout << endl;

    DestroyBiTree(root);
    return 0;
}
