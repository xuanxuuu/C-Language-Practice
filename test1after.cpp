#include<stdio.h>

//定义MaxSize和ElemType//
#define MaxSize 100
typedef int ElemType;

//声明顺序表结构体SqList//
typedef struct
{
	ElemType data[MaxSize];
	int length;
}SeqList;

//初始化顺序表//
void initList(SeqList *L)
{
	L->length = 0;
}

//在顺序表尾部添加元素//
int appendElem(SeqList* L, ElemType e) //SeqList *L是找出顺序表的位置 对顺序表进行操作 e是添加的元素//
{
	if (L->length >= MaxSize)
	{
		printf("顺序表已满\n");
		return 0;
	}//判断顺序表是否还能进行添加元素的操作//
	L->data[L->length] = e;//data数组中最后一个赋值为e//
	L->length++;
	return 1;
}

//顺序表中插入元素//
int insertElem(SeqList* L, int position, ElemType e)
{
	if (position <= L->length)
	{
		for (int i = L->length - 1; i >= position-1; i--)
		{
			L->data[i + 1] = L->data[i];
		}
		L->data[position - 1] = e;//position和数组的角标差了1//
		L->length++;
	}
	return 1;
}

//顺序表中删除元素//
int deleteElem(SeqList* L, int position, ElemType* e)//删除元素中e的作用是进行被删元素的数值保留 后续可以通过地址的查询进行对被删地址的访问//
{
	*e = L->data[position - 1];
	for (int i = position; i < L->length; i++)
	{
		L->data[i - 1] = L->data[i];
	}
	L->length--;
	return 1;
}

//顺序表中查找元素//
int findElem(SeqList* L, ElemType e)
{
	for (int i = 0; i < L->length; i++)
	{
		if (L->data[i] == e)
			return i + 1;
	}
	return 0;
}

//创立主函数对以上函数进行验证//
int main()
{
	SeqList list;
	ElemType del_val;
	initList(&list);
	printf("初始化后list的length为%d\n", list.length);

	appendElem(&list, 10);
	appendElem(&list, 17);
	appendElem(&list, 78);
	appendElem(&list, 136);

	for (int i = 0; i < list.length; i++)
	{
		printf("%5d", list.data[i]);
	}
	printf("\n");

	insertElem(&list, 2, 19);
	for (int i = 0; i < list.length; i++)
	{
		printf("%5d", list.data[i]);
	}
	printf("\n");

	deleteElem(&list, 3, &del_val);
	printf("删除位置3的元素（值为%d）后，顺序表内容：", del_val);
	for (int i = 0; i < list.length; i++)
	{
		printf("%5d", list.data[i]);
	}
	printf("\n");

	int findresult=findElem(&list,78);
	if (findresult != 0) {
		printf("元素78的位置是：%d\n", findresult);
	} else {
		printf("未找到元素78\n");
	}
	return 0;
}
