#include<stdio.h>
#include<stdlib.h>
#define MaxSize 100
typedef int Elemtype;

typedef struct node
{
	Elemtype data;
	struct node* next;
}Node;//声明链表结构//

//初始化链表//
Node* initlist() 
{
	Node* head = (Node*)malloc(sizeof(Node));
	head->data = 0;
	head->next = NULL;
	return head;
}//main函数中只需Node *head=initlist()即可完成初始化//

//遍历指针//
void ListNode(Node* L) 
{
	Node* p = L->next;
	while (p != NULL)
	{
		printf("%5d", p->data);
		p = p->next;
	}
	printf("\n");
}

//获取尾部节点//
Node* get_tail(Node* L)
{
	if (L == NULL) return NULL;
	Node* p = L;
	while (p->next != NULL)
	{
		p = p->next;
	}
	return p;
}

//头插法插入数据//
int insertHead(Node* L, Elemtype e)
{
	Node* p = (Node*)malloc(sizeof(Node));
	if (L == NULL) return 0;
	p->data = e;
	p->next = L->next;
	L->next = p;
	return 1;
}//头插法插入数据是反向的//

//尾插法插入数据//
int insertTail(Node* L, Elemtype e)
{
	Node* p = (Node*)malloc(sizeof(Node));
	if (p == NULL)return 0;
	p->data = e;
	p->next = NULL;
	Node* q = L;
	while(q->next!=NULL)
	{
		q = q->next;
	}
	q->next = p;
	return 1;
}

//插入数据//
int insertNode(Node* L, Elemtype e, int pos)
{
	if (L == NULL || pos < 1)
		return 0;
	Node* p = L;
	for (int i = 0; i < pos-1; i++)
	{
		p = p->next;//遍历链表使指针指向指定节点//
		if (p->next == NULL)
			return 0;
	}
	Node* q = (Node*)malloc(sizeof(Node));
	q->data = e;
	q->next = p->next;
	p->next =q;
	return 1;
}

//删除链表元素//
int deleteNode(Node* L, int pos)
{
	Node* p = L;
	int i = 0;
	while (i < pos - 1)//链表的pos与实际position相同//
	{
		p = p->next;
		i++;
		if (p == NULL)
			return 0;
	}
	if (p->next == NULL)
		return 0;
	Node* q = p->next;
	p->next = q->next;
	free(q);
	return 1;
}

//释放链表//
void freeList(Node* L)
{
	Node* p = L->next;//头节点不释放//
	Node* q;
	while (p != NULL)
	{
		q = p->next;
		free(p);
		p = q;
	}
	L->next = NULL;
}
int main()
{
	Node* list = initlist();
	//初始化//
	insertHead(list, 0);
	Node* tail = get_tail(list);
	//获得尾节点//
	insertTail(tail, 10);
	insertTail(tail, 20);
	insertTail(tail, 30);
	insertTail(tail, 40);
	ListNode(list);
	//利用头插法和尾插法进行数据插入
	insertNode(list, 15, 3);
	ListNode(list);
	//插入数据15
	deleteNode(list, 3);
	//删除数据15
	ListNode(list);
	freeList(list);
	return 0;
}
