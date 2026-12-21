#include "list.h"

// 循环输出链表
void PrintList(Node* head)
{

	for (; head != NULL; head = head->Next)
	{
		printf("%d ", head->Data);
	}
	printf("\n");
}



// 递归输出链表
static void Print(Node* head)
{
	if (NULL == head)
	{
		printf("\n");
		return;
	}
	printf("%d ", head->Data);
	Print(head->Next);
}


static void test01()
{
	Node* head = NULL;
	
	printf("头插节点: ");
	assert(InsertFront(&head, 2));
	assert(InsertFront(&head, 3));
	//assert(InsertFront(NULL, 4)); // 测试assert是否可以给出错误
	Print(head); // 3 2
	Destroy(&head);
	
	
	printf("尾插节点: ");
	assert(InsertTail(&head,1));
	assert(InsertTail(&head,2));
	assert(InsertTail(&head,5));
	//assert(InsertTail(NULL, 4)); // 测试assert是否可以给出错误
	Print(head); // 1 2 5
	Destroy(&head);

	printf("任意位置插入节点: ");
	assert(InsertPosNode(&head, 11, 1));
	assert(InsertPosNode(&head, 13, 1));
	//assert(InsertPosNode(NULL, 13, 1)); // 测试assert是否可以给出错误
	Print(head); // 13 11
	Destroy(&head);


	printf("任意位置删除节点-前: ");
	assert(InsertFront(&head, 23));
	assert(InsertFront(&head, 22));
	assert(InsertFront(&head, 42));
	assert(InsertFront(&head, 4));
	assert(InsertFront(&head, 3));
	Print(head);
	//assert(DelPosNode(NULL, 1));// 测试assert是否可以给出错误
	//assert(DelPosNode(&head, 2));
	assert(DelPosNode(&head, 1)); // 测试删除头节点
	assert(DelPosNode(&head, 3)); // 测试删除中间节点
	assert(DelPosNode(&head, 3)); // 测试删除第n个节点
	printf("任意位置删除节点-后: ");
	Print(head);
	Destroy(&head);

	printf("头删除节点: ");
	assert(InsertFront(&head, 2));
	assert(DelFront(&head));
	//assert(DelFront(NULL));
	Print(head);
	Destroy(&head);

	printf("尾删节点: ");
	assert(InsertFront(&head, 1));
	assert(InsertFront(&head, 2));
	assert(DelTail(&head));
	//assert(DelTail(NULL));
	Print(head);
	Destroy(&head);


	printf("反转前: ");
	assert(InsertFront(&head, 1)); // 测试单个节点是否可以反转
	//assert(InsertFront(&head, 4));
	//assert(InsertFront(&head, 2));
	//assert(InsertFront(&head, 8));
	Print(head);
	printf("反转后: ");
	assert(Reverse(&head));
	Print(head);

	Destroy(&head);
}


int main()
{
	test01();
	return 0;
}