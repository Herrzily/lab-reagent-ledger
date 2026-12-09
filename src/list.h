/* list.h —— 单链表（带头结点）的对外接口
 *
 * 约定：head 是头结点，本身不存数据；第一条真实记录是 head->next。
 * 空表时 head->next == NULL。
 *
 * 返回值约定：
 *   0   成功
 *  -1   失败（未找到 / 内存不足 / 参数非法）
 */
#ifndef LIST_H
#define LIST_H

#include "reagent.h"

/* 创建头结点，失败返回 NULL */
Node *list_create(void);

/* 释放整条链表（含头结点） */
void list_destroy(Node *head);

/* 返回记录条数 */
int list_size(const Node *head);

/* 按编号查找，返回结点指针；找不到返回 NULL */
Node *list_find_by_id(const Node *head, const char *id);

/* 尾部追加一条记录 */
int list_push_back(Node *head, const Reagent *item);

/* 按编号删除一条记录 */
int list_remove_by_id(Node *head, const char *id);

/* 按编号用 item 覆盖原有记录 */
int list_update_by_id(Node *head, const char *id, const Reagent *item);

/* 排序：field 取 SORT_BY_xxx，ascending 非 0 为升序
 * 建议实现成插入排序或归并排序（链表归并排序是报告里的亮点算法） */
void list_sort(Node *head, int field, int ascending);

/* 打印全部记录，返回打印条数 */
int list_print(const Node *head);

/* 按名称关键字模糊查询并打印，返回命中条数 */
int list_print_by_name(const Node *head, const char *keyword);

/* 按类别精确查询并打印，返回命中条数 */
int list_print_by_category(const Node *head, const char *category);

#endif /* LIST_H */
