/* menu.h —— 交互菜单的对外接口 */
#ifndef MENU_H
#define MENU_H

#include "reagent.h"

/* 主循环：显示菜单、读入选择、分发到各个功能函数，直到用户选 0 退出。
 * path 是数据文件路径，保存时用。 */
void menu_loop(Node *head, const char *path);

#endif /* MENU_H */
