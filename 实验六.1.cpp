#include <iostream>
using namespace std;

typedef int D;

struct Q
{
    int f;   //队首指针
    int r;   //队尾指针
    int m;   //最大长度
    D* e;    //数据指针
};

/*初始化顺序队列 */
bool I(Q* q, int s)
{
    if (s <= 1) return false;
    q->e = new D[s];
    if (q->e == NULL) return false;
    q->m = s;
    q->f = 0;
    q->r = 0;
    return true;
}

/*判断是否为空 */
bool IsEmpty(Q* q)
{
    return q->f == q->r;
}

/*判断是否满 */
bool IsFull(Q* q)
{
    return (q->r + 1) % q->m == q->f;
}

/*入队 */
bool En(Q* q, D x)
{
    if (IsFull(q))
    {
        cout << "队列已满，入队失败！" << endl;
        return false;
    }
    q->e[q->r] = x;
    q->r = (q->r + 1) % q->m;
    return true;
}

/*出队 */
bool De(Q* q, D* x)
{
    if (IsEmpty(q))
    {
        cout << "队列为空，出队失败！" << endl;
        return false;
    }
    *x = q->e[q->f];
    q->f = (q->f + 1) % q->m;
    return true;
}

/*获取队首元素 */
bool G(Q* q, D* x)
{
    if (IsEmpty(q))
    {
        cout << "队列为空，无队首元素！" << endl;
        return false;
    }
    *x = q->e[q->f];
    return true;
}

/*元素个数 */
int L(Q* q)
{
    return (q->r - q->f + q->m) % q->m;
}

/*输出队列 */
void P(Q* q)
{
    if (IsEmpty(q))
    {
        cout << "队列为空" << endl;
        return;
    }
    cout << "队列元素（队首 -> 队尾）：";
    for (int i = q->f; i != q->r; i = (i + 1) % q->m)
        cout << q->e[i] << " ";
    cout << endl;
}

/*销毁 */
void Ds(Q* q)
{
    delete[] q->e;
    q->e = NULL;
    q->f = q->r = q->m = 0;
}

int main()
{
    Q q;
    if (!I(&q, 10))
    {
        cout << "队列初始化失败" << endl;
        return -1;
    }

    for (int i = 1; i <= 8; i++)
    {
        if (En(&q, i * 10))
            cout << i * 10 << " 入队成功" << endl;
    }
    P(&q);
    cout << "当前元素个数：" << L(&q) << endl;
    cout << "队列是否已满：" << (IsFull(&q) ? "是" : "否") << endl;

    D x;
    if (G(&q, &x))
        cout << "队首元素：" << x << endl;

    if (De(&q, &x))
        cout << x << " 出队成功" << endl;
    if (De(&q, &x))
        cout << x << " 出队成功" << endl;
    P(&q);

    En(&q, 110);
    En(&q, 120);
    En(&q, 130);
    P(&q);

    Ds(&q);
    return 0;
}
