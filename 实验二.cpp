//项目名称：简单的通讯录管理程序
//项目功能：添加、删除、修改、查询联系人信息
#include <iostream>
using namespace std;
//联系人结构体
struct Contact
{
	char name[50];//姓名
	char phone[12];//电话
	int year, month, day;//出生日期
	struct Birthday
	{
		int year;
		int month;
		int day;
	} birthday;
	int age;//年龄
};


//定义通讯录结点结构体
struct Node
{
	Contact data;//联系人信息
	Node* next;//指向下一个结点的指针
};




/*函数功能：初始化一个空的通讯录链表
*函数形参：无
*函数返回值：返回一个指向链表头结点的指针,Node*类型
*/
Node* InitAdressBook()
{
	Node* head = new Node;//创建一个头结点
	if (head == NULL)//判断内存是否分配成功
	{
		cout << "内存分配失败！" << endl;
		return NULL;
	}
	else
	{
		head->next = NULL;//将头节点的next指针置为空
	}
	return head;//返回头节点指针
}



/*函数功能：采用头插法创建一个通讯录链表
*函数形参：通讯录链表头指针Node*head，联系人信息Contact contact
*函数返回值：创建成功返回true，否则返回false，bool类型
*/
bool CreateAdressBookHead(Node* head, Contact contact)
{
	Node* node = new Node;//创建一个新结点
	if (node == NULL)//判断内存是否分配成功
	{
		cout << "内存分配失败！" << endl;
		return false;
	}
	node->data = contact;//将联系人信息赋值给新结点的数据域
	node->next = head->next;//将新结点的next指针指向原来的第一个结点
	head->next = node;//将头结点的next指针指向新结点
	return true;//返回创建成功
}



/*函数功能：采用尾插法创建一个通讯录链表
*函数形参：通讯录链表头指针Node*head，联系人信息Contact contact
*函数返回值：创建成功返回true，否则返回false，bool类型
*/
bool CreateAdressBookTail(Node* head, Contact contact)
{
	static Node* tail = head;//定义一个尾指针，指向链表的最后一个结点
	Node* node = new Node;//创建一个新结点
	if (node == NULL)
	{
		cout << "内存分配失败！" << endl;
		return false;
	}
	while (tail->next != NULL)
	{
		tail = tail->next;//找到链表的最后一个结点
	}
	tail->next = node;//将新结点插入到链表的末尾
	node->next = NULL;//将新结点的next指针置为空
	return true;//返回创建成功
}



/*函数功能：输入通讯录中单个联系人信息
* 函数形参：无
* 函数返回值：返回联系人信息，Contact类型
*/
Contact InputContact()
{
	Contact data;
	cout << "请输入联系人姓名：" << endl;
	cin >> data.name;
	cout << "请输入联系人电话：" << endl;
	cin >> data.phone;
	cout << "请输入联系人生日（年 月 日）：" << endl;
	cin >> data.birthday.year >> data.birthday.month >> data.birthday.day;
	data.age = 2026 - data.birthday.year;//计算年龄
	return data;
}


/*函数功能：输出通讯录中单个联系人信息
* 函数形参：联系人信息Contact data
* 函数返回值：无，void类型
*/
void OutputContact(Contact data)
{
	cout << "姓名：" << data.name << endl;
	cout << "电话：" << data.phone << endl;
	cout << "出生日期：" << data.birthday.year << "年" << data.birthday.month << "月" << data.birthday.day << "日" << endl;
	cout << "年龄：" << data.age << endl;
}




/*函数功能：输出通讯录中所有联系人信息
* 函数形参：通讯录链表头指针Node*head
* 函数返回值：无，void类型
*/
void OutputAdressBook(Node* head)
{
	Node* node = head->next;
	while (node)
	{
		OutputContact(node->data);
		node = node->next;
	}
}



/*函数功能：查找
* 函数形参：通讯录链表头指针Node*head，联系人姓名char name[]
* 函数返回值：查找成功，返回地址，否则返回空，Node*类型
*/
Node* SearchContactByName(Node* head, const char* name)
{
	Node* node = head->next;
	while (node)
	{
		if (strcmp(node->data.name, name) == 0)
			return node;//查找成功，返回结点地址
		node = node->next;
	}
	return NULL;//查找失败，返回空
}



/*函数功能：按电话号码查找
*函数形参：通讯录链表头指针Node*head，联系人电话char phone[]
* 函数返回值：查找成功，返回地址，否则返回空，Node*类型
*/
Node* SearchContactByPhone(Node* head, const char* phone)
{
	Node* node = head->next;
	while (node)
	{
		if (strcmp(node->data.phone, phone) == 0)
			return node;//查找成功，返回结点地址
		node = node->next;
	}
	return NULL;//查找失败，返回空
}



/*函数功能：在指定联系人的后面插入一个新的联系人
*函数形参：通讯录链表头指针Node*head，指定联系人Node* target联系人信息Contact data
*函数返回值：插入成功返回true，否则返回false，bool类型
*/
bool InsertContactAfter(Node* head, Node* target, Contact data)
{
	Node* node = new Node;//创建新结点
	if (node)
	{
		node->data = data;//数据域赋值
		node->next = target->next;//指针域赋值
		target->next = node;//将指定结点的next指针指向新结点
		return true;//插入成功，返回true
	}
	return false;
}


/*函数功能：查找指定联系人的前驱结点
*函数形参：通讯录链表头指针Node*head，指定联系人Node* target
*函数返回值：查找成功返回前驱，否则返回空，Node*类型
*/
Node* SearchPrevContact(Node* head, Node* target)
{
	for (Node* pre = head;pre->next != NULL;pre = pre->next)
	{
		if (pre->next == target)
			return pre;//查找成功，返回前驱结点地址
	}
	return NULL;//查找失败，返回空
}



/*函数功能：在指定联系人的前面插入一个新的联系人
*函数形参：通讯录链表头指针Node*head，指定联系人Node* target联系人信息Contact data
*函数返回值：插入成功返回true，否则返回false，bool类型
*/
bool InsertContactBefore(Node* head, Node* target, Contact data)
{
	Node* pre = SearchPrevContact(head, target);//查找指定联系人的前驱结点
	if (pre)//查找成功
	{
		Node* node = new Node;//创建新结点
		if (node)
		{
			node->data = data;//数据域赋值
			node->next = target;//指针域赋值
			pre->next = node;//将前驱结点的next指针指向新结点
			return true;//插入成功，返回true
		}

	}
	return false;
}



/*函数功能：删除指定联系人
*函数形参：通讯录链表头指针Node*head，指定联系人Node* target
*函数返回值：删除成功返回true，否则返回false，bool类型
*/
bool DeleteContact(Node* head, Node* target)
{
	Node* pre = SearchPrevContact(head, target);//查找指定联系人的前驱结点
	if (pre)//查找成功
	{
		pre->next = target->next;//将前驱结点的next指针指向指定结点的下一个结点
		delete target;//释放指定结点的内存空间
		return true;//删除成功，返回true
	}
	return false;
}



/*函数功能：删除指定联系人的后继
*函数形参：通讯录链表头指针Node*head，指定联系人Node* target
*函数返回值：删除成功返回true，否则返回false，bool类型
*/
bool DeleteContactAfter(Node* head, Node* target)
{
	if (target->next)//判断指定结点是否有后继结点
	{
		Node* node = target->next;//保存后继结点的地址
		target->next = node->next;//将指定结点的next指针指向后继结点的下一个结点
		delete node;//释放后继结点的内存空间
		return true;//删除成功，返回true
	}
	return false;
}


/*函数功能：打印用户选择菜单
*函数形参：无
*函数返回值：返回用户选择的菜单项，int类型
*/
int PrintMenu()
{
	int choice;
	cout << "请选择操作：" << endl;
	cout << "1.添加联系人" << endl;
	cout << "2.删除联系人" << endl;
	cout << "3.修改联系人" << endl;
	cout << "4.查询联系人" << endl;
	cout << "5.显示所有联系人" << endl;
	cout << "6.退出程序" << endl;
	cin >> choice;
	return choice;
}

int main()
{

	return 0;
}