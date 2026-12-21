// 存放函数声明以及头文件

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>

typedef int ElementType; // 重命名数据类型


// 声明节点
typedef struct Node
{
	ElementType Data; // 数据域
	struct Node* Next; // 指针域
}Node;


// 头插链表
bool InsertFront(Node** head, ElementType value);

// 尾插链表
bool InsertTail(Node** head, ElementType value);

// 头删链表
bool DelFront(Node** head);

// 尾删链表
bool DelTail(Node** head);

// 任意位置插入节点 (其实是pos-1之前插入)
bool InsertPosNode(Node** head, ElementType value, size_t pos);

// 删除任意位置节点 
bool DelPosNode(Node** head, size_t pos);

// 反转链表
bool Reverse(Node** head);

// 释放节点
void Destroy(Node** head);