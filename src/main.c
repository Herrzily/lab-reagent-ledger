/* main.c —— 程序入口
 *
 * 流程：切控制台编码 → 问数据文件路径 → 建头结点 → 加载数据
 *       → 菜单循环 → 退出时保存 → 释放链表
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "reagent.h"
#include "list.h"
#include "file_io.h"
#include "menu.h"
#include "util.h"

#define DEFAULT_DATA_FILE "data/reagents.csv"

int main(void)
{
    Node *head;
    char path[260];
    int count = 0;

#ifdef _WIN32
    /* Windows 控制台默认 GBK，而源码和字符串都是 UTF-8，切到 65001 中文才不花屏 */
    system("chcp 65001 > nul");
#endif

    printf("\n");
    print_rule('=', 60);
    printf("  实验室试剂耗材台账管理系统  骨架版 v0.1\n");
    print_rule('=', 60);

    input_line("请输入数据文件路径（直接回车用 data/reagents.csv）: ",
               path, (int)sizeof(path));
    if (path[0] == '\0') {
        strcpy(path, DEFAULT_DATA_FILE);
    }

    head = list_create();
    if (head == NULL) {
        printf("错误：头结点创建失败，内存不足。\n");
        return 1;
    }

    if (data_load(path, head, &count) == 0) {
        printf("已加载 %d 条记录（%s）。\n", count, path);
    } else {
        printf("提示：本次没有加载到数据（%s）。\n", path);
        printf("      骨架阶段属正常现象，data_load() 写完后这里就会读进记录。\n");
    }

    menu_loop(head, path);

    if (data_save(path, head) == 0) {
        printf("数据已保存到 %s。\n", path);
    } else {
        printf("警告：退出前保存失败（data_save() 还没实现，或文件被占用）。\n");
    }

    list_destroy(head);
    printf("程序结束。\n");
    return 0;
}
