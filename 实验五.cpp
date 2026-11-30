#include <iostream>
using namespace std;

typedef int DataType;
struct LinkStack
{
	DataType data;
	LinkStack* next;
};



//初始化空栈 返回空指针代表空栈
LinkStack* InitStack()
{
	return nullptr;
}

//判空
bool StackEmpty(LinkStack* top)
{
	return top == nullptr;
}

//入栈：新结点作为新栈顶
bool Push(LinkStack*& top, DataType val)
{
	LinkStack* newNode = new LinkStack;
	if (newNode == nullptr)
		return false;
	newNode->data = val;
	newNode->next = top;
	top = newNode;
	return true;
}

//出栈,引用参数接受弹出的值
bool Pop(LinkStack*& top, DataType& val)
{
	if (StackEmpty(top))
		return false;
	LinkStack* p = top;
	val = p->data;
	top = top->next;
	delete p;
	return true;
}

//获取栈顶元素，不出栈
bool GetTop(LinkStack* top, DataType& val)
{
	if (StackEmpty(top))
		return false;
	val = top->data;
	return true;
}

//括号匹配函数
bool IsValidBracket(const char str[])
{
	LinkStack* stack = InitStack();
	bool flag = true;
	int i = 0;
	char ch;
	DataType topVal;

	while (str[i] != '\0' && flag)
	{
		ch = str[i];
		if (ch == '(' || ch == '[' || ch == '{')
		{
			Push(stack, ch);
		}
		else if (ch == ')')
		{
			if (!StackEmpty(stack) && GetTop(stack, topVal))
			{
				Pop(stack, topVal);
			}
			else
			{
				flag = false;
			}
		}
		else if (ch == ']')
		{
			if (!StackEmpty(stack) && GetTop(stack, topVal) && topVal == '[')
			{
				Pop(stack, topVal);
			}
			else
			{
				flag = false;
			}
		}
		else if (ch == '}')
		{
			if (!StackEmpty(stack) && GetTop(stack, topVal) && topVal == '{')
			{
				Pop(stack, topVal);
			}
			else
			{
				flag = false;
			}
		}
		i++;
	}
	bool res = (StackEmpty(stack) && flag);

	//释放内存
	while (!StackEmpty(stack))
	{
		LinkStack* p = stack;
		stack = stack->next;
		delete p;
	}
	return res;
}

int main()
{
	char s1[] = "{()[{}]}";
	char s2[] = "(){[}]()";


	cout << "请输入一组括号：";
	char buf[100];
	cin >> buf;
	if (IsValidBracket(buf))
		cout << "匹配" << endl;
	else
		cout << "不匹配" << endl;
	return 0;
}