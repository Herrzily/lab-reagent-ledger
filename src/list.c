/* list.c —— 单链表（带头结点）的实现
 *
 * 主体由本人完成，AI 辅助补全了排序（归并排序）和三个打印/查询函数，
 * 并修正了编译错误（注释未闭合、全角分号、`!= =` 手误）。AI 使用情况
 * 按课程要求另行说明，详见报告《AI 使用说明》。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"
#include "util.h"

/* ---------------------------------------------------------------
 * 基础：创建头结点 / 释放整条链表
 * --------------------------------------------------------------- */

Node *list_create(void)
{
    Node *head = (Node *)malloc(sizeof(Node));
    if (head == NULL) {
        return NULL;
    }
    head->next = NULL;
    return head;
}

void list_destroy(Node *head)
{
    Node *p = head;

    while (p != NULL) {
        Node *next = p->next;
        free(p);
        p = next;
    }
}

/* ---------------------------------------------------------------
 * 统计与查找
 * --------------------------------------------------------------- */

int list_size(const Node *head)
{
    int count = 0;
    const Node *p;

    if (head == NULL) {
        return 0;
    }
    for (p = head->next; p != NULL; p = p->next) {
        count++;
    }
    return count;
}

Node *list_find_by_id(const Node *head, const char *id)
{
    const Node *p;

    if (head == NULL || id == NULL) {
        return NULL;
    }
    for (p = head->next; p != NULL; p = p->next) {
        if (strcmp(p->data.id, id) == 0) {
            return (Node *)p;
        }
    }
    return NULL;
}

/* ---------------------------------------------------------------
 * 增 / 删 / 改
 * --------------------------------------------------------------- */

int list_push_back(Node *head, const Reagent *item)
{
    Node *node;
    Node *p;

    if (head == NULL || item == NULL) {
        return -1;
    }
    node = (Node *)malloc(sizeof(Node));
    if (node == NULL) {
        return -1;
    }
    node->data = *item;
    node->next = NULL;          /* 新结点的 next 必须先置空，否则会带野指针 */

    p = head;
    while (p->next != NULL) {   /* 走到最后一个结点 */
        p = p->next;
    }
    p->next = node;
    return 0;
}

int list_remove_by_id(Node *head, const char *id)
{
    Node *prev;
    Node *p;

    if (head == NULL || id == NULL) {
        return -1;
    }
    prev = head;
    p = head->next;
    while (p != NULL) {
        if (strcmp(p->data.id, id) == 0) {
            prev->next = p->next;   /* 跳过 p，接到后继结点 */
            free(p);
            return 0;
        }
        prev = p;
        p = p->next;
    }
    return -1;
}

int list_update_by_id(Node *head, const char *id, const Reagent *item)
{
    Node *p;

    if (head == NULL || id == NULL || item == NULL) {
        return -1;
    }
    p = list_find_by_id(head, id);
    if (p == NULL) {
        return -1;
    }
    /* 如果改了编号，要保证新编号不和其他记录重复 */
    if (strcmp(p->data.id, item->id) != 0) {
        if (list_find_by_id(head, item->id) != NULL) {
            return -1;
        }
    }
    p->data = *item;
    return 0;
}

/* ---------------------------------------------------------------
 * 排序：链表归并排序
 *
 * 思路：快慢指针找中点 → 断开成两半 → 各自递归排好 → 合并两条有序链表。
 * 链表排序不需要搬动整个 Reagent，只改 next 指针，O(n log n)。
 * --------------------------------------------------------------- */

/* 比较两条记录，返回 <0 / 0 / >0 */
static int reagent_compare(const Reagent *a, const Reagent *b, int field)
{
    int da;
    int db;

    switch (field) {
    case SORT_BY_NAME:
        return strcmp(a->name, b->name);
    case SORT_BY_QUANTITY:
        if (a->quantity < b->quantity) return -1;
        if (a->quantity > b->quantity) return 1;
        return 0;
    case SORT_BY_EXPIRY:
        da = date_to_days(a->expiry);
        db = date_to_days(b->expiry);
        if (da < db) return -1;
        if (da > db) return 1;
        return 0;
    case SORT_BY_PRICE:
        if (a->price < b->price) return -1;
        if (a->price > b->price) return 1;
        return 0;
    case SORT_BY_ID:
    default:
        return strcmp(a->id, b->id);
    }
}

/* 快慢指针找中点，把 source 切成 left 和 right 两条链表 */
static void list_split(Node *source, Node **left, Node **right)
{
    Node *slow = source;
    Node *fast = source->next;

    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    *left = source;
    *right = slow->next;
    slow->next = NULL;
}

/* 合并两条已经排好序的链表，返回合并后的第一个结点。
 * 用栈上的哑结点当临时表头，省得对"谁先当第一个结点"分情况讨论。 */
static Node *list_merge(Node *a, Node *b, int field, int ascending)
{
    Node dummy;
    Node *tail = &dummy;
    int cmp;
    int take_a;

    dummy.next = NULL;
    while (a != NULL && b != NULL) {
        cmp = reagent_compare(&a->data, &b->data, field);
        take_a = ascending ? (cmp <= 0) : (cmp >= 0);
        if (take_a) {
            tail->next = a;
            tail = a;
            a = a->next;
        } else {
            tail->next = b;
            tail = b;
            b = b->next;
        }
    }
    tail->next = (a != NULL) ? a : b;
    return dummy.next;
}

static Node *list_merge_sort(Node *head, int field, int ascending)
{
    Node *left;
    Node *right;

    if (head == NULL || head->next == NULL) {
        return head;
    }
    list_split(head, &left, &right);
    left = list_merge_sort(left, field, ascending);
    right = list_merge_sort(right, field, ascending);
    return list_merge(left, right, field, ascending);
}

void list_sort(Node *head, int field, int ascending)
{
    if (head == NULL) {
        return;
    }
    head->next = list_merge_sort(head->next, field, ascending);
}

/* ---------------------------------------------------------------
 * 打印与查询
 * --------------------------------------------------------------- */

int list_print(const Node *head)
{
    int count = 0;
    const Node *p;

    if (head == NULL) {
        return 0;
    }
    if (head->next == NULL) {
        printf("  台账为空，还没有任何记录。\n");
        return 0;
    }
    for (p = head->next; p != NULL; p = p->next) {
        print_reagent_row(&p->data);
        count++;
    }
    return count;
}

int list_print_by_name(const Node *head, const char *keyword)
{
    int count = 0;
    const Node *p;

    if (head == NULL || keyword == NULL) {
        return 0;
    }
    for (p = head->next; p != NULL; p = p->next) {
        if (strstr(p->data.name, keyword) != NULL) {
            print_reagent_row(&p->data);
            count++;
        }
    }
    return count;
}

int list_print_by_category(const Node *head, const char *category)
{
    int count = 0;
    const Node *p;

    if (head == NULL || category == NULL) {
        return 0;
    }
    for (p = head->next; p != NULL; p = p->next) {
        if (strcmp(p->data.category, category) == 0) {
            print_reagent_row(&p->data);
            count++;
        }
    }
    return count;
}
