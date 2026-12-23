/* list.c —— 单链表（带头结点）
 * 主体由本人完成，AI 辅助测试并修正了排序（归并排序）和头结点/释放链表的基础框架搭建
 * 


 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"
#include "util.h"

/* ---------------------------------------------------------------
 * 创建头结点 / 释放整条链表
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
    node->next = NULL;          

    p = head;
    while (p->next != NULL) {  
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
            prev->next = p->next;   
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
    /* 保证新编号不和其他记录重复 */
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

/* 合并两条已经排好序的链表，返回合并后的第一个结点。*/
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
