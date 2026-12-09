/* reagent.h —— 试剂记录与链表结点的类型定义
 *
 * 所有模块都只依赖这一个头文件来了解“一条试剂长什么样”。
 */
#ifndef REAGENT_H
#define REAGENT_H

/* ---------- 各字段长度上限（含结尾的 '\0'） ---------- */
#define LEN_ID        16
#define LEN_NAME      64
#define LEN_CAS       32
#define LEN_CATEGORY  32
#define LEN_UNIT      16
#define LEN_DATE      12   /* "YYYY-MM-DD" 占 10 个字符，留 12 个字节 */
#define LEN_LOCATION  16
#define LEN_HAZARD    32

/* 一条试剂记录 */
typedef struct {
    char   id[LEN_ID];           /* 试剂编号，如 R001 */
    char   name[LEN_NAME];       /* 品名 */
    char   cas[LEN_CAS];         /* CAS 号，如 64-17-5 */
    char   category[LEN_CATEGORY]; /* 类别：有机溶剂 / 氧化剂 / 强酸 ... */
    int    quantity;             /* 库存数量 */
    char   unit[LEN_UNIT];       /* 单位：瓶 / g / mL */
    double price;                /* 单价（元） */
    char   expiry[LEN_DATE];     /* 有效期，YYYY-MM-DD */
    char   location[LEN_LOCATION]; /* 存放柜，如 A1 */
    char   hazard[LEN_HAZARD];   /* 危险属性：易燃 / 氧化剂 / 还原剂 / 强酸 / 强碱 / 无 */
} Reagent;

/* 单链表结点（带头结点：第一个结点只起哨兵作用，不存数据） */
typedef struct Node {
    Reagent      data;
    struct Node *next;
} Node;

/* 排序字段编号，供 list_sort() 使用 */
#define SORT_BY_ID        1
#define SORT_BY_NAME      2
#define SORT_BY_QUANTITY  3
#define SORT_BY_EXPIRY    4
#define SORT_BY_PRICE     5

#endif /* REAGENT_H */
