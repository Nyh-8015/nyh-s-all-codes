#include <iostream>
using namespace std;

typedef char ElemType;

typedef struct BiTNode {
    ElemType data;
    struct BiTNode* lchild, * rchild;
} BiTNode, * BiTree;

// 建树 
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


// 后序
void PostOrder(BiTree T)
{
    if (T == NULL) return;
    PostOrder(T->lchild);
    PostOrder(T->rchild);
    cout << T->data << ' ';
}

// 释放
void DestroyBiTree(BiTree& T)
{
    if (T == NULL) return;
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

    cout << "后序遍历: ";
    PostOrder(root);
    cout << endl;

    DestroyBiTree(root);
    return 0;
}
