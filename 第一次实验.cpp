#include<stdio.h>
#define MAX 50

typedef struct
{
	int a[MAX];
	int len;
}List;

void a(List* L)
{
	L->len = 0;
}

void creat(List* L, int n)
{
	int i;
	L->len = n;
	printf("输入%d个整数：", n);
	for (i = 0;i < n;i++)
	{
		scanf("%d", &L->a[i]);
	}
}

int empty(List* L)
{
	return L->len == 0;
}

int getlen(List* L)
{
	return L->len;
}

void print(List* L)
{
	int i;
	for (i = 0;i < L->len;i++)
	{
		printf("%d ", L->a[i]);
	}
	printf("\n");
}

int getelem(List* L, int pos, int* e)
{
	if (pos<1 || pos>L->len) return 0;
	*e = L->a[pos - 1];
	return 1;
}

int findseq(List* L, int val)
{
	int i;
	for (i = 0;i < L->len;i++)
	{
		if (L->a[i] == val) return i + 1;
	}
	return 0;
}

int findbin(List* L, int val)
{
	int low = 0, high = L->len - 1, mid;
	while (low <= high)
	{
		mid = (low + high) / 2;
		if (L->a[mid] == val) return mid + 1;
		else if (L->a[mid] < val) low = mid + 1;
		else high = mid - 1;
	}
	return 0;
}

int insert(List* L, int pos, int x)
{
	int j;
	if (pos<1 || pos>L->len + 1 || L->len >= MAX) return 0;
	for (j = L->len;j >= pos;j--)
	{
		L->a[j] = L->a[j - 1];
	}
	L->a[pos - 1] = x;
	L->len++;
	return 1;
}

int delPos(List* L, int pos)
{
	int j;
	if (pos<1 || pos>L->len) return 0;
	for (j = pos;j < L->len;j++)
	{
		L->a[j - 1] = L->a[j];
	}
	L->len--;
	return 1;
}

void delVal(List* L, int val)
{
	int i, k = 0;
	for (i = 0;i < L->len;i++)
	{
		if (L->a[i] != val)
		{
			L->a[k++] = L->a[i];
		}
	}
	L->len = k;
}

int main()
{
	List L;
	int e;
	a(&L);
	creat(&L, 5);
	printf("表内容：");
	print(&L);

	printf("表长: %d\n", getlen(&L));

	getelem(&L, 2, &e);
	printf("第二个元素：%d\n", e);

	insert(&L, 3, 99);
	printf("插入99到第3位后：");
	print(&L);

	delPos(&L, 2);
	printf("删除位置2后：");
	print(&L);

	delVal(&L, 99);
	printf("删除所有99后：");
	print(&L);

	return 0;
}

