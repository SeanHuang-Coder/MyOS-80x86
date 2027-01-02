#ifndef __LIB_KERNEL_LIST_H__
#define __LIB_KERNEL_LIST_H__
#include "stdint.h"
#include "global.h"
#include "stdbool.h"


/* 计算结构体成员的偏移量 */
#define offset(struct_type, member) (int)(&((struct_type*)(0))->member)

/* 根据指针偏移量获取结构体指针 */
#define elem2entry(struct_type, struct_member_name, elem_ptr) \
            (struct_type*)((int)(elem_ptr) - offset(struct_type, struct_member_name))


/* 双向链表 */
struct list_elem
{
    struct list_elem* prev;
    struct list_elem* next;
};


struct list
{
    /* 队列头，不是第一个元素，第一个元素是head.next */
    struct list_elem head;
    /* 队列尾，不是最后一个元素，最后一个元素是tail.prev */
    struct list_elem tail;
};

/* 自定义函数类型function，用于在list_traversal中做回调函数 */
typedef bool (*function)(struct list_elem* elem, int arg);


void list_init(struct list* list);
void list_insert_before(struct list_elem* before, struct list_elem* elem);
void list_push(struct list* plist, struct list_elem* elem);
void list_iterate(struct list* plist);
void list_append(struct list* plist, struct list_elem* elem);
void list_remove(struct list_elem* pelem);
struct list_elem* list_pop(struct list* plist);
bool list_empty(struct list* plist);
uint32_t list_len(struct list* plist);
struct list_elem* list_traversal(struct list* plist, function func, int arg);
bool elem_find(struct list* plist, struct list_elem* obj_elem);


#endif