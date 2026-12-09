/* list.c —— 单链表（带头结点）的实现
 *
 * 【这是本项目的核心，按课程要求必须由你手写】
 * 现在每个函数只有骨架和算法提示：先把 printf 那行和 return 换成真正的代码。
 * 写完一个就编译一次，别一次全写完再编。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"
#include "util.h"

/* ---------------------------------------------------------------
 * 已实现：创建头结点 / 释放整条链表
 * 这两个是初始化和收尾用的样板代码，先给你，省得为它俩纠结。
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
 * 下面全部是 TODO，交给你手写。
 * 共同约定：0 表示成功，-1 表示失败；遍历一律从 head->next 开始。
 * --------------------------------------------------------------- */

int list_size(const Node *head)
{
    /* TODO：从头到尾数一遍，用 p = head->next 起步，p != NULL 时 count++ */
    (void)head;
    printf("【TODO】list_size() 还没实现。\n");
    return 0;
}

Node *list_find_by_id(const Node *head, const char *id)
{
    /* TODO：遍历，用 strcmp(p->data.id, id) == 0 判断命中，命中就返回 p。
     * 注意参数是 const Node *，返回 Node * 时要做一次强制转换：
     *     return (Node *)p;                                              */
    (void)head;
    (void)id;
    printf("【TODO】list_find_by_id() 还没实现。\n");
    return NULL;
}

int list_push_back(Node *head, const Reagent *item)
{
    /* TODO：
     * 1) malloc 一个新结点 node，失败返回 -1；
     * 2) node->data = *item;  node->next = NULL;
     * 3) 找尾结点：p = head; while (p->next != NULL) p = p->next;
     * 4) p->next = node; 返回 0。
     * 用“尾插法”能保证文件里的记录顺序和链表顺序一致。             */
    (void)head;
    (void)item;
    printf("【TODO】list_push_back() 还没实现。\n");
    return -1;
}

int list_remove_by_id(Node *head, const char *id)
{
    /* TODO：删除的关键是找到“前驱”prev，让 prev->next = p->next 跳过 p，
     * 再 free(p)。prev 从 head 开始、p 从 head->next 开始同步后移，
     * 这样删除第一条记录时也不需要特判（这正是带头结点的好处）。       */
    (void)head;
    (void)id;
    printf("【TODO】list_remove_by_id() 还没实现。\n");
    return -1;
}

int list_update_by_id(Node *head, const char *id, const Reagent *item)
{
    /* TODO：先用 list_find_by_id 找到结点，找到就 p->data = *item。
     * 注意：如果允许改编号，得先确认新编号没被别的记录占用。          */
    (void)head;
    (void)id;
    (void)item;
    printf("【TODO】list_update_by_id() 还没实现。\n");
    return -1;
}

void list_sort(Node *head, int field, int ascending)
{
    /* TODO：二选一
     * A. 插入排序（好写）：把原链表一个个摘下来，插到新链表的合适位置；
     * B. 归并排序（漂亮）：快慢指针找中点、断开、分别递归、再合并。
     *    报告里写“关键算法”用 B 更得分，讲解视频也有东西讲。
     * 比较规则按 field 取不同字段，日期用 date_to_days() 转成整数再比，
     * 字符串用 strcmp，注意 ascending 为 0 时把比较结果取反。          */
    (void)head;
    (void)field;
    (void)ascending;
    printf("【TODO】list_sort() 还没实现。\n");
}

int list_print(const Node *head)
{
    /* TODO：遍历并逐条调用 print_reagent_row(&p->data)，返回打印条数。
     * 空表时打印“台账为空”。                                         */
    (void)head;
    printf("【TODO】list_print() 还没实现。\n");
    return 0;
}

int list_print_by_name(const Node *head, const char *keyword)
{
    /* TODO：用 strstr(p->data.name, keyword) != NULL 做模糊匹配，
     * 命中就打印一行并计数，最后返回命中条数（0 表示未找到）。        */
    (void)head;
    (void)keyword;
    printf("【TODO】list_print_by_name() 还没实现。\n");
    return 0;
}

int list_print_by_category(const Node *head, const char *category)
{
    /* TODO：用 strcmp(p->data.category, category) == 0 做精确匹配，
     * 命中就打印一行并计数。                                          */
    (void)head;
    (void)category;
    printf("【TODO】list_print_by_category() 还没实现。\n");
    return 0;
}
