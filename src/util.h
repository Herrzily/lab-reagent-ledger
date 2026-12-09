/* util.h —— 输入、日期、表格打印这些通用小工具
 *
 * 这里放的是“和业务无关的杂活”，不涉及链表操作。
 */
#ifndef UTIL_H
#define UTIL_H

#include "reagent.h"

/* 读一行输入（去掉行尾换行；超长时丢弃多余字符），prompt 为 NULL 则不提示。
 * 返回 1 = 读到一行；0 = 输入流已结束（EOF，如 Ctrl+Z 或重定向输入用完）。
 * 调用方必须处理 0，否则会在 EOF 上空转死循环。 */
int input_line(const char *prompt, char *buf, int size);

/* 读一个整数，输入非法会一直重问；成功返回 1 */
int input_int(const char *prompt, int *out);

/* "YYYY-MM-DD" 转成天数序号，格式非法返回 -1
 * 只用来比较大小和算差值，绝对值的零点无所谓 */
int date_to_days(const char *date);

/* 距离今天还有多少天：正数是未来，负数是已过期，格式非法返回 -1 */
int days_from_today(const char *date);

/* 打印指定字符组成的横线（带换行） */
void print_rule(char ch, int width);

/* 按“显示宽度”左对齐输出（中文占 2 列，不会被 printf 的 %-20s 算错） */
void print_cell(const char *s, int width);

/* 按“显示宽度”右对齐输出，用于数量和金额 */
void print_cell_right(const char *s, int width);

/* 打印表头 + 分隔线 */
void print_table_header(void);

/* 打印一条试剂记录 */
void print_reagent_row(const Reagent *r);

#endif /* UTIL_H */
