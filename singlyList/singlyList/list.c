#include "list.h"


// 其它文件无需访问，static修饰即可
static Node* Create(ElementType value)
{
	Node* newNode = malloc(sizeof(Node));
	
	// 检查malloc是否申请成功
	if (NULL == newNode)
	{
		return NULL; // 申请失败
	}

	// 初始化节点
	newNode->Data = value;
	newNode->Next = NULL; // 每次创建的节点其指针域都应为空，需要调整则需要在调用的函数中调整

	return newNode; // 申请成功,返回newNode
}



// 头插链表 
// 时间复杂度为O(1)，因为每次插入都是更改头指针*head的指向
bool InsertFront(Node** head, ElementType value)
{
	// 实参传递NULL的情况
	if (NULL == head)
	{
		return false;
	}

	// 创建节点
	Node* newNode = Create(value);

	if (NULL == newNode)
	{
		return false; // malloc动态内存申请失败
	}


	// 检查是否节点是否创建成功
	if (NULL == newNode)
	{
		return false; // 插入失败
	}

	// 创建成功，执行头插
	newNode->Data = value;
	newNode->Next = *head; // 建立连接
	*head = newNode; // 修改头节点指向

	return true;

}

// 尾插链表 时间复杂度O(N)
bool InsertTail(Node** head, ElementType value)
{
	// 检查实参传递NULL的情况
	if (NULL == head)
	{
		return false;
	}


	// 创建节点
	Node* newNode = Create(value);
	

	if (NULL == newNode)
	{
		return false; // malloc创建失败
	}

	// 空链表的情况
	if (NULL == *head)
	{
		// 直接插入即可
		*head = newNode;
		return true;
	}


	// 到达尾节点
	Node* tail = *head; 
	for (; tail->Next != NULL; tail = tail->Next)
	{
		;
	}

	// 尾插newNode
	tail->Next = newNode;
	return true; // 尾插成功
}


// 头删链表 时间复杂度O(1)
bool DelFront(Node** head)
{
	// 实参为空或空链表的情况
	if (NULL == head || NULL == *head)
	{
		return false;
	}
	
	Node* del = *head; // 待删除的元素
	*head = (*head)->Next; // 修改头指针的指向
	free(del); // 释放旧的头节点
	return true;
}


// 尾删节点 时间复杂度为O(N)
bool DelTail(Node** head)
{
	// 实参为空或空链表的情况
	if (NULL == head || NULL == *head)
	{
		return false;
	}

	// 处理单节点的情况
	if (NULL == (*head)->Next)
	{
		Node* del = *head;
		free(del);
		*head = NULL;
		return true;
	}

	Node* tail = *head;
	Node* prev = NULL; // 指向第n-1个节点
	for (; tail->Next != NULL; tail = tail->Next)
	{
		prev = tail;
	}
	// 第n-1个节点的Next字段为尾节点
	prev->Next = NULL;
	// 删除旧的尾节点
	free(tail);
	return true;
}



// 任意位置插入节点
bool InsertPosNode(Node** head, ElementType value, size_t pos)
{
	// 检查实参为NULL以及pos小于0的情况，因为pos是size_t类型
	if (NULL == head || 0 == pos)
	{
		return false;
	}
	
	// 创建节点
	Node* newNode = Create(value);
	if (NULL == newNode)
	{
		return false; // 创建失败
	}

	// 空链表的情况
	if (1 == pos)
	{
		newNode->Next = *head; // 插入节点Next字段指向头节点
		*head = newNode; // 修改头指针指向
		return true;
	}

	// 找到第pos-1位置的节点
	Node* current = *head;
	for (size_t i = 1; i < pos - 1; i++)
	{
		current = current->Next; // 指向下一个节点
	}

	// 插入节点newNode
	newNode->Next = current->Next; // 插入节点和第pos个节点的位置建立连接
	current->Next = newNode; // 当前pos-1节点指向插入节点
	return true;
}


// 删除任意位置节点
bool DelPosNode(Node** head, size_t pos)
{
	// 加一个空链表的条件
	if (NULL == head || 0 == pos || NULL == *head)
	{
		return false;
	}

	Node* del = *head;
	if (1 == pos)
	{
		*head = (*head)->Next;
		free(del);
		return true;
	}

	Node* current = *head;
	for (size_t i = 1; i<pos-1; i++)
	{
		current = current->Next;
	}

	del = current->Next; // 需要删除的节点也就是pos位置的节点
	current->Next = current->Next->Next; // pos-1位置的节点和pos+1位置的节点建立连接
	free(del);
	return true;
}



// 反转链表
bool Reverse(Node** head)
{

	if (head == NULL)
	{
		return false;
	}

	Node* current = *head;
	Node* next = NULL; // 记录后一个节点位置
	Node* prev = NULL; // 决定赋值节点Next字段

	while (current != NULL)
	{
		next = current->Next; // 记录当前节点的Next字段
		current->Next = prev; // 给当前节点Next字段赋值
		prev = current; // 更新赋值数据
		current = next; // 往后走一个节点
	}
	*head = prev; // 更新头节点指向

	return true;
}



//bool Reverse(Node* ptr)
//{
//	if (NULL == ptr)
//	{
//		// head -> [2]->[3]->[5]->MULL
//
//		
//		
//	}
//}




// 释放头节点 时间复杂度O(N)
void Destroy(Node** head)
{

	if (NULL == head)
	{
		return; // 运行时检查
	}

	Node* current = *head;
	
	while (current != NULL)
	{
		Node* next = current->Next;
		free(current); // 释放当前节点
		current = next; // 指向下一个节点
	}

	*head = NULL; // 释放完后头指针为空
}