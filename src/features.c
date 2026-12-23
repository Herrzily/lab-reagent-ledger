/* features.c —— 特色功能：临期预警、危化品同柜冲突、分类统计、低库存提醒
 *
 * 这些函数只读遍历链表，不修改结构，所以参数是 const Node *。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "features.h"
#include "list.h"
#include "util.h"

/* ==================================================================
 * 1. 临期预警
 * ================================================================== */

typedef struct {
    const Node *node;
    int         days;   /* 剩余天数，负数是已过期 */
} WarnItem;

int expiry_scan(const Node *head, int days)
{
    const Node *p;
    WarnItem *arr;
    int n = 0;
    int i;
    int j;
    int count;
    int bad = 0;

    if (head == NULL) {
        return 0;
    }

    /* 第一遍：先数出符合条件的有多少条（已过期或剩余天数 <= days） */
    for (p = head->next; p != NULL; p = p->next) {
        int d;
        if (date_to_days(p->data.expiry) < 0) {
            bad++;
            continue;
        }
        d = days_from_today(p->data.expiry);
        if (d < 0 || d <= days) {
            n++;
        }
    }

    if (n == 0) {
        printf("  %d 天内没有临期或过期试剂。\n", days);
        if (bad > 0) {
            printf("  另有 %d 条记录日期格式无法识别，已跳过。\n", bad);
        }
        return 0;
    }

    arr = (WarnItem *)malloc((size_t)n * sizeof(WarnItem));
    if (arr == NULL) {
        printf("  内存不足，无法完成临期检查。\n");
        return 0;
    }

    /* 第二遍：把命中的记录收进数组 */
    count = 0;
    for (p = head->next; p != NULL; p = p->next) {
        int d;
        if (date_to_days(p->data.expiry) < 0) {
            continue;
        }
        d = days_from_today(p->data.expiry);
        if (d < 0 || d <= days) {
            arr[count].node = p;
            arr[count].days = d;
            count++;
        }
    }

    /* 按剩余天数升序做插入排序：已过期的（负数）自然排在最前面 */
    for (i = 1; i < count; i++) {
        WarnItem key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j].days > key.days) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }

    print_table_header();
    for (i = 0; i < count; i++) {
        print_reagent_row(&arr[i].node->data);
        if (arr[i].days < 0) {
            printf("        -> 已过期 %d 天\n", -arr[i].days);
        } else {
            printf("        -> 还剩 %d 天\n", arr[i].days);
        }
    }

    if (bad > 0) {
        printf("  另有 %d 条记录日期格式无法识别，已跳过。\n", bad);
    }
    free(arr);
    return count;
}

/* ==================================================================
 * 2. 危化品同柜冲突检查
 * ================================================================== */

static int same_text(const char *a, const char *b)
{
    return strcmp(a, b) == 0;
}

/* 返回冲突原因；不冲突返回 NULL */
static const char *conflict_reason(const char *a, const char *b)
{
    if ((same_text(a, "氧化剂") && same_text(b, "还原剂")) ||
        (same_text(a, "还原剂") && same_text(b, "氧化剂"))) {
        return "氧化剂与还原剂同柜存放";
    }
    if ((same_text(a, "氧化剂") && same_text(b, "易燃")) ||
        (same_text(a, "易燃") && same_text(b, "氧化剂"))) {
        return "氧化剂与易燃试剂同柜存放";
    }
    if ((same_text(a, "强酸") && same_text(b, "强碱")) ||
        (same_text(a, "强碱") && same_text(b, "强酸"))) {
        return "强酸与强碱同柜存放";
    }
    return NULL;
}

int hazard_check(const Node *head)
{
    const Node *a;
    const Node *b;
    int count = 0;

    if (head == NULL) {
        return 0;
    }

    /* 两两比较，i < j 保证同一对只检查一次 */
    for (a = head->next; a != NULL; a = a->next) {
        for (b = a->next; b != NULL; b = b->next) {
            const char *reason;
            if (strcmp(a->data.location, b->data.location) != 0) {
                continue;
            }
            reason = conflict_reason(a->data.hazard, b->data.hazard);
            if (reason != NULL) {
                printf("  [冲突] 柜 %s：%s（%s） × %s（%s）—— %s\n",
                       a->data.location,
                       a->data.name, a->data.hazard,
                       b->data.name, b->data.hazard,
                       reason);
                count++;
            }
        }
    }

    if (count == 0) {
        printf("  未发现同柜不相容试剂。\n");
    }
    return count;
}

/* ==================================================================
 * 3. 分类统计
 * ================================================================== */

void stats_by_category(const Node *head)
{
    const Node *p;
    const Node *q;
    int grand_types = 0;
    int grand_qty = 0;
    double grand_value = 0.0;

    if (head == NULL || head->next == NULL) {
        printf("  台账为空，没有可统计的记录。\n");
        return;
    }

    printf("  按类别统计：\n");
    for (p = head->next; p != NULL; p = p->next) {
        int seen = 0;
        int types = 0;
        int qty = 0;
        double value = 0.0;

        /* 如果这个类别在前面已经统计过，就跳过，避免重复输出 */
        for (q = head->next; q != p; q = q->next) {
            if (strcmp(q->data.category, p->data.category) == 0) {
                seen = 1;
                break;
            }
        }
        if (seen) {
            continue;
        }

        for (q = head->next; q != NULL; q = q->next) {
            if (strcmp(q->data.category, p->data.category) == 0) {
                types++;
                qty += q->data.quantity;
                value += q->data.price * q->data.quantity;
            }
        }

        printf("    %s：品种 %d，总量 %d，总价值 %.2f 元\n",
               p->data.category, types, qty, value);
        grand_types += types;
        grand_qty += qty;
        grand_value += value;
    }
    printf("    合计：品种 %d，总量 %d，总价值 %.2f 元\n",
           grand_types, grand_qty, grand_value);
}

/* ==================================================================
 * 4. 按存放柜统计
 * ================================================================== */

void stats_by_location(const Node *head)
{
    const Node *p;
    const Node *q;
    int grand_types = 0;
    int grand_qty = 0;

    if (head == NULL || head->next == NULL) {
        printf("  台账为空，没有可统计的记录。\n");
        return;
    }

    printf("  按存放柜统计：\n");
    for (p = head->next; p != NULL; p = p->next) {
        int seen = 0;
        int types = 0;
        int qty = 0;

        for (q = head->next; q != p; q = q->next) {
            if (strcmp(q->data.location, p->data.location) == 0) {
                seen = 1;
                break;
            }
        }
        if (seen) {
            continue;
        }

        for (q = head->next; q != NULL; q = q->next) {
            if (strcmp(q->data.location, p->data.location) == 0) {
                types++;
                qty += q->data.quantity;
            }
        }

        printf("    柜 %s：品种 %d，总量 %d\n", p->data.location, types, qty);
        grand_types += types;
        grand_qty += qty;
    }
    printf("    合计：品种 %d，总量 %d\n", grand_types, grand_qty);
}

/* ==================================================================
 * 5. 低库存提醒
 * ================================================================== */

int low_stock_notice(const Node *head, int threshold)
{
    const Node *p;
    const Node **arr;
    int n = 0;
    int i;
    int j;
    int count = 0;

    if (head == NULL) {
        return 0;
    }

    for (p = head->next; p != NULL; p = p->next) {
        if (p->data.quantity <= threshold) {
            n++;
        }
    }
    if (n == 0) {
        printf("  库存充足，没有数量不超过 %d 的试剂。\n", threshold);
        return 0;
    }

    arr = (const Node **)malloc((size_t)n * sizeof(const Node *));
    if (arr == NULL) {
        printf("  内存不足，无法完成库存检查。\n");
        return 0;
    }

    for (p = head->next; p != NULL; p = p->next) {
        if (p->data.quantity <= threshold) {
            arr[count++] = p;
        }
    }

    /* 按数量升序插入排序 */
    for (i = 1; i < count; i++) {
        const Node *key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j]->data.quantity > key->data.quantity) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }

    print_table_header();
    for (i = 0; i < count; i++) {
        print_reagent_row(&arr[i]->data);
    }

    free(arr);
    return count;
}
