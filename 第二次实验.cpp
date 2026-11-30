#include <iostream>
using namespace std;

typedef int DataType;

struct Node//链表结构体定义
{
    DataType data;
    Node* next;
};

//函数功能：初始化一个带头结点的单链表
//函数形参:无
//函数返回值：返回单链表的头指针，Node*类型
Node* InitLinkList()
{
    Node* head = new Node();
    if (head)
    {
        head->next = NULL;
        return head;
    }
    return NULL;
}

//函数功能：采用头插法创建单链表
//函数形参:一个单链表的头指针Node*head
//函数返回值：返回是否插入成功返回true 否则返回false，（看个人设计），bool类型
bool CreateLinkList_head(Node* head)
{
    int data;
    cin >> data;
    Node* p = new Node();//申请节点空间
    if (p)//申请成功
    {
        p->data = data;//数据域赋值
        p->next = head->next;//指针域赋值
        head->next = p;
        return true;
    }
    return false;
}

//函数功能：采用尾插法创建单链表
//函数形参:一个单链表的头指针Node* head
//函数返回值：返回是否插入成功返回true 否则返回false，bool类型
bool CreateLinkList_tail(Node* head)
{
    int data;
    cin >> data;
    Node* p = new Node();
    if (!p)
        return false;
    p->data = data;
    p->next = NULL;

    Node* r = head;
    while (r->next != nullptr)
    {
        r = r->next;
    }
    r->next = p;
    return true;
}

//函数功能：判断链表是否为空
//函数形参:头指针Node* head
//返回值：空返回true，非空false
bool IsEmpty(Node* head)
{
    if (head->next == NULL)
        return true;
    else
        return false;
}

//函数功能：计算链表长度
//函数形参:头指针Node* head
//返回值：链表有效结点个数
int GetLength(Node* head)
{
    Node* p = head->next;
    int len = 0;
    while (p != nullptr)
    {
        len++;
        p = p->next;
    }
    return len;
}

//函数功能：打印单链表结点的数据
//函数形参:一个单链表的头指针Node*head
//函数返回值：无，void类型
void PrintLinkList(Node* head)
{
    Node* p = head->next;//循环变量赋初值
    int count = 0;
    while (p != nullptr)
    {
        count++;//计数器+1
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

int main()
{
    Node* head = InitLinkList();

    cout << "头插法，请输入2个数字：" << endl;
    CreateLinkList_head(head);
    CreateLinkList_head(head);

    cout << "链表内容";
    PrintLinkList(head);
    cout << "链表长度：" << GetLength(head) << endl;
    if (IsEmpty(head))
        cout << "链表为空" << endl;
    else
        cout << "链表不为空" << endl;

    cout << "\n尾插法，请输入1个数字：" << endl;
    CreateLinkList_tail(head);
    cout << "链表内容：";
    PrintLinkList(head);
    cout << "链表长度：" << GetLength(head) << endl;

    return 0;
}

