/* menu.c —— 界面与交互层
 *
 * 这一层只负责“问用户要什么、把结果打印出来”，真正的链表操作全部通过
 * list.h / file_io.h / features.h 的函数完成。这样分层，报告里的模块图
 * 和函数调用关系图都好画。
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "menu.h"
#include "list.h"
#include "file_io.h"
#include "features.h"
#include "util.h"

/* ---------------- 内部函数声明 ---------------- */
static void show_menu(void);
static void ask_text(const char *label, char *dst, int size, int keep, const char *cur);
static void read_reagent(Reagent *r, int is_new);

static void do_add(Node *head);
static void do_delete(Node *head);
static void do_modify(Node *head);
static void do_query(const Node *head);
static void do_show_all(const Node *head);
static void do_sort(Node *head);
static void do_stats(const Node *head);
static void do_features(const Node *head);
static void do_save(const Node *head, const char *path);

/* ================= 主循环 ================= */
void menu_loop(Node *head, const char *path)
{
    int choice = -1;

    while (choice != 0) {
        show_menu();
        if (!input_int("  请选择: ", &choice)) {
            printf("\n  输入已结束（EOF），准备退出。\n");
            break;
        }

        switch (choice) {
        case 1:
            do_add(head);
            break;
        case 2:
            do_delete(head);
            break;
        case 3:
            do_modify(head);
            break;
        case 4:
            do_query(head);
            break;
        case 5:
            do_show_all(head);
            break;
        case 6:
            do_sort(head);
            break;
        case 7:
            do_stats(head);
            break;
        case 8:
            do_features(head);
            break;
        case 9:
            do_save(head, path);
            break;
        case 0:
            printf("\n  退出系统，正在保存数据...\n");
            break;
        default:
            printf("\n  无效选项，请输入 0-9 之间的数字。\n");
            break;
        }
    }
}

/* ================= 菜单 ================= */
static void show_menu(void)
{
    printf("\n");
    print_rule('=', 60);
    printf("          实验室试剂耗材台账管理系统\n");
    print_rule('=', 60);
    printf("   1. 新增试剂            2. 删除试剂\n");
    printf("   3. 修改试剂            4. 查询试剂\n");
    printf("   5. 显示全部            6. 排序\n");
    printf("   7. 分类统计            8. 特色功能\n");
    printf("   9. 保存到文件          0. 退出系统\n");
    print_rule('-', 60);
}

/* ================= 输入辅助 ================= */
static void ask_text(const char *label, char *dst, int size, int keep, const char *cur)
{
    char prompt[200];
    char buf[256];

    if (keep) {
        sprintf(prompt, "  %s [%s]: ", label, cur);
    } else {
        sprintf(prompt, "  %s: ", label);
    }
    input_line(prompt, buf, (int)sizeof(buf));
    if (!keep || buf[0] != '\0') {
        strncpy(dst, buf, (size_t)(size - 1));
        dst[size - 1] = '\0';
    }
}

/* is_new = 1：新建，所有字段必填；is_new = 0：修改，回车保留原值 */
static void read_reagent(Reagent *r, int is_new)
{
    char buf[64];
    char prompt[200];

    if (is_new) {
        ask_text("编号", r->id, LEN_ID, 0, r->id);
    }
    ask_text("品名", r->name, LEN_NAME, !is_new, r->name);
    ask_text("CAS 号", r->cas, LEN_CAS, !is_new, r->cas);
    ask_text("类别", r->category, LEN_CATEGORY, !is_new, r->category);

    if (is_new) {
        input_line("  数量: ", buf, (int)sizeof(buf));
        r->quantity = atoi(buf);
    } else {
        sprintf(prompt, "  数量 [%d]: ", r->quantity);
        input_line(prompt, buf, (int)sizeof(buf));
        if (buf[0] != '\0') {
            r->quantity = atoi(buf);
        }
    }

    ask_text("单位", r->unit, LEN_UNIT, !is_new, r->unit);

    if (is_new) {
        input_line("  单价: ", buf, (int)sizeof(buf));
        r->price = atof(buf);
    } else {
        sprintf(prompt, "  单价 [%.2f]: ", r->price);
        input_line(prompt, buf, (int)sizeof(buf));
        if (buf[0] != '\0') {
            r->price = atof(buf);
        }
    }

    ask_text("有效期(YYYY-MM-DD)", r->expiry, LEN_DATE, !is_new, r->expiry);
    ask_text("存放柜", r->location, LEN_LOCATION, !is_new, r->location);
    ask_text("危险属性", r->hazard, LEN_HAZARD, !is_new, r->hazard);
}

/* ================= 各功能 ================= */
static void do_add(Node *head)
{
    Reagent r;
    int days;

    memset(&r, 0, sizeof(r));
    printf("\n  --- 新增试剂 ---\n");
    read_reagent(&r, 1);

    if (r.id[0] == '\0') {
        printf("  新增失败：编号不能为空。\n");
        return;
    }
    if (r.name[0] == '\0') {
        printf("  新增失败：品名不能为空。\n");
        return;
    }
    if (list_find_by_id(head, r.id) != NULL) {
        printf("  新增失败：编号 %s 已存在。\n", r.id);
        return;
    }

    days = date_to_days(r.expiry);
    if (days < 0) {
        printf("  提示：有效期格式不是 YYYY-MM-DD，后续预警可能算不对。\n");
    }

    if (list_push_back(head, &r) == 0) {
        printf("  新增成功：%s（编号 %s）。\n", r.name, r.id);
    } else {
        printf("  新增失败：内存不足。\n");
    }
}

static void do_delete(Node *head)
{
    char id[64];

    printf("\n  --- 删除试剂 ---\n");
    input_line("  要删除的编号: ", id, (int)sizeof(id));
    if (id[0] == '\0') {
        printf("  已取消。\n");
        return;
    }
    if (list_remove_by_id(head, id) == 0) {
        printf("  删除成功：编号 %s 已移除。\n", id);
    } else {
        printf("  删除失败：未找到编号 %s 的记录。\n", id);
    }
}

static void do_modify(Node *head)
{
    char id[64];
    Node *p;
    Reagent r;

    printf("\n  --- 修改试剂 ---\n");
    input_line("  要修改的编号: ", id, (int)sizeof(id));
    if (id[0] == '\0') {
        printf("  已取消。\n");
        return;
    }

    p = list_find_by_id(head, id);
    if (p == NULL) {
        printf("  修改失败：未找到编号 %s 的记录。\n", id);
        return;
    }

    r = p->data;
    printf("  直接回车表示保留原值。\n");
    read_reagent(&r, 0);

    if (list_update_by_id(head, id, &r) == 0) {
        printf("  修改成功：%s 已更新。\n", r.name);
    } else {
        printf("  修改失败：链表更新操作未成功。\n");
    }
}

static void do_query(const Node *head)
{
    int sub = -1;
    int hits = 0;
    char key[64];

    printf("\n  --- 查询试剂 ---\n");
    printf("    1. 按编号    2. 按名称关键字    3. 按类别    0. 返回\n");
    input_int("  请选择: ", &sub);

    switch (sub) {
    case 1: {
        Node *p;
        input_line("  输入编号: ", key, (int)sizeof(key));
        p = list_find_by_id(head, key);
        if (p == NULL) {
            printf("  未找到编号为 %s 的试剂。\n", key);
        } else {
            print_table_header();
            print_reagent_row(&p->data);
        }
        break;
    }
    case 2:
        input_line("  名称关键字: ", key, (int)sizeof(key));
        print_table_header();
        hits = list_print_by_name(head, key);
        if (hits == 0) {
            printf("  未找到名称包含“%s”的试剂。\n", key);
        } else {
            printf("  共找到 %d 条。\n", hits);
        }
        break;
    case 3:
        input_line("  类别: ", key, (int)sizeof(key));
        print_table_header();
        hits = list_print_by_category(head, key);
        if (hits == 0) {
            printf("  未找到类别为“%s”的试剂。\n", key);
        } else {
            printf("  共找到 %d 条。\n", hits);
        }
        break;
    case 0:
        break;
    default:
        printf("  无效选项，已返回主菜单。\n");
        break;
    }
}

static void do_show_all(const Node *head)
{
    int n;

    printf("\n  --- 全部试剂 ---\n");
    print_table_header();
    n = list_print(head);
    printf("  共 %d 条记录。\n", n);
}

static void do_sort(Node *head)
{
    int field = 0;
    int order = 1;
    int n;

    printf("\n  --- 排序 ---\n");
    printf("    1. 编号   2. 品名   3. 数量   4. 有效期   5. 单价\n");
    input_int("  排序字段: ", &field);
    if (field < 1 || field > 5) {
        printf("  无效字段，已取消。\n");
        return;
    }
    printf("    1. 升序   2. 降序\n");
    input_int("  顺序: ", &order);

    list_sort(head, field, order == 1);
    printf("  排序完成，当前台账：\n");
    print_table_header();
    n = list_print(head);
    printf("  共 %d 条记录。\n", n);
}

static void do_stats(const Node *head)
{
    printf("\n  --- 统计 ---\n");
    stats_by_category(head);
    printf("\n");
    stats_by_location(head);
}

static void do_features(const Node *head)
{
    int sub = -1;
    int days = EXPIRY_WARN_DAYS;
    int threshold = LOW_STOCK_THRESHOLD;
    int hits = 0;
    char buf[32];

    printf("\n  --- 特色功能 ---\n");
    printf("    1. 临期预警    2. 危化品同柜冲突    3. 低库存提醒    0. 返回\n");
    input_int("  请选择: ", &sub);

    switch (sub) {
    case 1:
        input_line("  预警天数（直接回车默认 30）: ", buf, (int)sizeof(buf));
        if (buf[0] != '\0') {
            days = atoi(buf);
            if (days <= 0) {
                days = EXPIRY_WARN_DAYS;
            }
        }
        hits = expiry_scan(head, days);
        printf("  命中 %d 条。\n", hits);
        break;
    case 2:
        hits = hazard_check(head);
        printf("  发现 %d 处冲突。\n", hits);
        break;
    case 3:
        input_line("  库存阈值（直接回车默认 5）: ", buf, (int)sizeof(buf));
        if (buf[0] != '\0') {
            threshold = atoi(buf);
            if (threshold <= 0) {
                threshold = LOW_STOCK_THRESHOLD;
            }
        }
        hits = low_stock_notice(head, threshold);
        printf("  命中 %d 条。\n", hits);
        break;
    case 0:
        break;
    default:
        printf("  无效选项，已返回主菜单。\n");
        break;
    }
}

static void do_save(const Node *head, const char *path)
{
    if (data_save(path, head) == 0) {
        printf("  保存成功：%s\n", path);
    } else {
        printf("  保存失败：无法写入 %s，请检查路径或文件是否被占用。\n", path);
    }
}
