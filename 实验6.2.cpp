#include <iostream>
using namespace std;
typedef int Datatype;
struct Node //结点结构体定义
{
    Datatype data;
    Node* next;
};

struct LinkQueue //队列结构体定义
{
    Node* front; //队首指针
    Node* rear;  //队尾指针
};

/*初始化一个空的链队列 */
bool I(LinkQueue* q)
{
    Node* h = new Node;          //创建头结点
    if (h == NULL) return false;
    h->next = NULL;
    q->front = h;                //front 和 rear 同时指向头结点
    q->rear = h;
    return true;
}

/*判断链队列是否为空 */
bool IsEmpty(LinkQueue* q)
{
    return q->front == q->rear;  //只有头结点时为空
}

/*入队：在队尾插入 */
bool En(LinkQueue* q, Datatype x)
{
    Node* n = new Node;
    if (n == NULL)
    {
        cout << "内存分配失败，入队失败！" << endl;
        return false;
    }
    n->data = x;
    n->next = NULL;
    q->rear->next = n;           //挂到队尾
    q->rear = n;                 //更新队尾指针
    return true;
}

/*出队：删除队首结点，元素值由 x 带回 */
bool De(LinkQueue* q, Datatype* x)
{
    if (IsEmpty(q))
    {
        cout << "队列为空，出队失败！" << endl;
        return false;
    }
    Node* p = q->front->next;    //待删结点（真正的队首）
    *x = p->data;
    q->front->next = p->next;    //从链上摘下
    if (q->rear == p)            //删的是最后一个结点
        q->rear = q->front;      //队尾回退到头结点
    delete p;
    return true;
}

/*获取队首元素值（不删除） */
bool G(LinkQueue* q, Datatype* x)
{
    if (IsEmpty(q))
    {
        cout << "队列为空，无队首元素！" << endl;
        return false;
    }
    *x = q->front->next->data;
    return true;
}

/*元素个数 */
int L(LinkQueue* q)
{
    int c = 0;
    for (Node* p = q->front->next; p != NULL; p = p->next)
        c++;
    return c;
}

/*输出队列 */
void P(LinkQueue* q)
{
    if (IsEmpty(q))
    {
        cout << "队列为空" << endl;
        return;
    }
    cout << "队列元素（队首 -> 队尾）：";
    for (Node* p = q->front->next; p != NULL; p = p->next)
        cout << p->data << " ";
    cout << endl;
}

/*销毁队列（含头结点*/
void Ds(LinkQueue* q)
{
    Node* p = q->front;
    while (p != NULL)
    {
        Node* t = p;
        p = p->next;
        delete t;
    }
    q->front = q->rear = NULL;
}

int main()
{
    LinkQueue q;
    if (!I(&q))
    {
        cout << "队列初始化失败" << endl;
        return -1;
    }

    cout << "队列是否为空：" << (IsEmpty(&q) ? "是" : "否") << endl;

    for (int i = 1; i <= 5; i++)
    {
        if (En(&q, i * 10))
            cout << i * 10 << " 入队成功" << endl;
    }
    P(&q);
    cout << "当前元素个数：" << L(&q) << endl;

    Datatype x;
    if (G(&q, &x))
        cout << "队首元素：" << x << endl;

    if (De(&q, &x))
        cout << x << " 出队成功" << endl;
    if (De(&q, &x))
        cout << x << " 出队成功" << endl;
    P(&q);

    // 出队到只剩一个，再出队
    if (De(&q, &x)) cout << x << " 出队成功" << endl;
    if (De(&q, &x)) cout << x << " 出队成功" << endl;
    if (De(&q, &x)) cout << x << " 出队成功" << endl;
    P(&q);
    cout << "队列是否为空：" << (IsEmpty(&q) ? "是" : "否") << endl;

    // 清空后再入队
    En(&q, 999);
    P(&q);

    Ds(&q);
    return 0;
}
