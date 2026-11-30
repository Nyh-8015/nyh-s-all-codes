#include <iostream>
using namespace std;

typedef int DataType;
struct Node
{
    DataType data;    //数据域
    Node* next;       //指针域
};

//1. 初始化带头结点单链表
Node* InitList()
{
    Node* head = new Node;
    if (head == nullptr)
    {
        cout << "内存分配失败！" << endl;
        return nullptr;
    }
    head->next = nullptr;
    return head;
}

//2. 头插法建立单链表
void HeadCreate(Node* head)
{
    int x;
    Node* p;
    cout << "请输入元素，输入-1结束：";
    while (cin >> x, x != -1)
    {
        p = new Node;
        p->data = x;
        p->next = head->next;
        head->next = p;
    }
    cout << "头插建表完成！" << endl;
};

//3. 尾插法建立单链表
void TailCreate(Node* head)
{
    int x;
    Node* p, * r = head;
    cout << "请输入元素，输入-1结束：";
    while (cin >> x, x != -1)
    {
        p = new Node;
        p->data = x;
        p->next = nullptr;
        r->next = p;
        r = p;
    }
    cout << "尾插建表完成！" << endl;
}

//4. 判断链表是否为空
int IsEmpty(Node* head)
{
    return head->next == nullptr;
}

//5. 计算链表长度
int GetLength(Node* head)
{
    int len = 0;
    Node* p = head->next;
    while (p != nullptr)
    {
        len++;
        p = p->next;
    }
    return len;
}

//6. 输出链表内容
void PrintList(Node* head)
{
    Node* p = head->next;
    if (IsEmpty(head))
    {
        cout << "链表为空！" << endl;
        return;
    }
    cout << "链表内容：";
    while (p != nullptr)
    {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

int main()
{
    Node* L = InitList();
    int choice;
    while (1)
    {
        cout << "\n=====菜单=====" << endl;
        cout << "1.头插法建表" << endl;
        cout << "2.尾插法建表" << endl;
        cout << "3.判断是否为空" << endl;
        cout << "4.求链表长度" << endl;
        cout << "5.输出链表" << endl;
        cout << "0.退出程序" << endl;
        cout << "请选择操作：";
        cin >> choice;

        switch (choice)
        {
        case 1:
            HeadCreate(L);
            break;
        case 2:
            TailCreate(L);
            break;
        case 3:
            if (IsEmpty(L))
                cout << "链表是空的" << endl;
            else
                cout << "链表不为空" << endl;
            break;
        case 4:
            cout << "链表长度=" << GetLength(L) << endl;
            break;
        case 5:
            PrintList(L);
            break;
        case 0:
            cout << "程序退出" << endl;
            system("pause");
            return 0;
        default:
            cout << "输入错误，请重新选择！" << endl;
        }
    }
}