#include "list.h"
#include "interrupt.h"
#include "string.h"

/***************************************
 * @description 初始化链表
 * @param list 要初始化的链表
 * @return void
 * @author hsl2027
 * @date 2027-01-02
 */
void list_init(struct list* list)
{
    list->head.prev = NULL;
    list->tail.next = NULL;
    list->head.next = &list->tail;
    list->tail.prev = &list->head;
}


/**************************************
 * @description 在before元素之前插入elem元素
 * @param before 要插入的位置元素
 * @param elem 要插入的元素
 * @return void
 * @author hsl2027
 * @date 2027-01-02
 */
void list_insert_before(struct list_elem* before, struct list_elem* elem)
{
    enum intr_status old_status = intr_disable();

    before->prev->next = elem;
    elem->prev = before->prev;

    before->prev = elem;
    elem->next = before;
    intr_set_status(old_status);
}

/****************************************
 * @description 在plist链表的头节点之前插入elem元素
 * @param plist 要插入的链表
 * @param elem 要插入的元素
 * @return void
 * @author hsl2027
 * @date 2027-01-02
 */
void list_push(struct list* plist, struct list_elem* elem)
{
    list_insert_before(plist->head.next, elem);
}


/**************************************
 * @TODO
 */
void list_iterate(struct list* plist)
{
    // TODO
    plist = NULL;
    return;
}

/**************************************
 * @description 在plist链表的尾节点之前插入elem元素
 * @param plist 要插入的链表
 * @param elem 要插入的元素
 * @return void
 * @author hsl2027
 * @date 2027-01-02
 */
void list_append(struct list* plist, struct list_elem* elem)
{
    list_insert_before(&plist->tail, elem);
}

/*************************************
 * @description 从plist链表中删除pelem元素
 * @param pelem 要删除的元素
 * @return void
 * @author hsl2027
 * @date 2027-01-02
 */
void list_remove(struct list_elem* pelem)
{
    enum intr_status old_status = intr_disable();
    pelem->prev->next = pelem->next;
    pelem->next->prev = pelem->prev;
    intr_set_status(old_status);
}

/**************************************
 * @description 将链表的第一个元素弹出并返回
 * @param plist 要弹出的链表
 * @return struct list_elem* 弹出的元素
 * @author hsl2027
 * @date 2027-01-02
 */
struct list_elem* list_pop(struct list* plist)
{
    enum intr_status old_status = intr_disable();
    struct list_elem* first = plist->head.next;
    if (first == &plist->tail)
    {
        return NULL;
    }
    list_remove(first);
    intr_set_status(old_status);
    return first;

}


/****************************************
 * @description 判断plist链表是否为空
 * @param plist 要判断的链表
 * @return bool 是否为空
 * @author hsl2027
 * @date 2027-01-02
 */
bool list_empty(struct list* plist)
{
    return (plist->head.next == &plist->tail) ? true : false;
}


/****************************************
 * @description 获取plist链表的长度
 * @param plist 要获取长度的链表
 * @return uint32_t 链表的长度
 * @author hsl2027
 * @date 2027-01-02
 */
uint32_t list_len(struct list* plist)
{
    uint32_t len = 0;
    struct list_elem* cur = plist->head.next;
    if (list_empty(plist))
    {
        return 0;
    }
    while (cur != &plist->tail)
    {
        len++;
        cur = cur->next;
    }
    return len;
}


/****************************************
 * @description 遍历plist链表，将链表中每个元素和arg传给回调函数func
 * @param plist 要遍历的链表
 * @param func 要调用的函数
 * @param arg 要传递给func的参数
 * @return struct list_elem* 遍历到符合条件的元素，否则返回NULL
 * @author hsl2027
 * @date 2027-01-02
 */
struct list_elem* list_traversal(struct list* plist, function func, int arg)
{
    struct list_elem* cur = plist->head.next;
    if (list_empty(plist))
    {
        return NULL;
    }
    while (cur != &plist->tail)
    {
        if (func(cur, arg))
        {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

/****************************************
 * @description 在plist链表中查找obj_elem元素
 * @param plist 要查找的链表
 * @param obj_elem 要查找的元素
 * @return bool 是否找到obj_elem元素
 * @author hsl2027
 * @date 2027-01-02
 */
bool elem_find(struct list* plist, struct list_elem* obj_elem)
{
    struct list_elem* cur = plist->head.next;
    while (cur != &plist->tail)
    {
        if (cur == obj_elem)
        {
            return true;
        }
        cur = cur->next;
    }
    return false;
}


