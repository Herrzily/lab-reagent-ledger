/* util.c —— 输入、日期、表格打印的实现 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "util.h"

/* ============ 日期 ============ */

static int is_leap_year(int y)
{
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

/* 把年月日折算成一个连续的天数序号，方便比大小和做减法 */
static int ymd_to_days(int y, int m, int d)
{
    static const int mdays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int i;
    int doy = d;

    if (m < 1 || m > 12 || d < 1 || d > 31) {
        return -1;
    }
    for (i = 1; i < m; i++) {
        doy += mdays[i - 1];
    }
    if (m > 2 && is_leap_year(y)) {
        doy += 1;
    }
    /* 闰年天数按 4 年 1 闰、100 年不闰、400 年又闰折算，误差只在跨世纪边界 */
    return y * 365 + y / 4 - y / 100 + y / 400 + doy;
}

int date_to_days(const char *date)
{
    int y = 0, m = 0, d = 0;

    if (date == NULL) {
        return -1;
    }
    if (sscanf(date, "%d-%d-%d", &y, &m, &d) != 3) {
        return -1;
    }
    return ymd_to_days(y, m, d);
}

int days_from_today(const char *date)
{
    time_t now = time(NULL);
    struct tm *lt = localtime(&now);
    int today;
    int target;

    if (lt == NULL) {
        return -1;
    }
    today = ymd_to_days(lt->tm_year + 1900, lt->tm_mon + 1, lt->tm_mday);
    target = date_to_days(date);
    if (target < 0) {
        return -1;
    }
    return target - today;
}

/* ============ 输入 ============ */

int input_line(const char *prompt, char *buf, int size)
{
    size_t n;

    if (size <= 0) {
        return 0;
    }
    if (prompt != NULL) {
        fputs(prompt, stdout);
        fflush(stdout);
    }
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return 0;   /* EOF：必须告知调用方，否则它会一直空转 */
    }
    n = strlen(buf);
    /* 一行超过缓冲区时，把剩下的字符吃掉，避免污染下一次输入 */
    if (n > 0 && buf[n - 1] != '\n') {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            /* 丢弃 */
        }
    }
    while (n > 0 && (buf[n - 1] == '\n' || buf[n - 1] == '\r')) {
        buf[--n] = '\0';
    }
    return 1;
}

int input_int(const char *prompt, int *out)
{
    char buf[32];
    char *end;
    long v;

    for (;;) {
        if (!input_line(prompt, buf, (int)sizeof(buf))) {
            return 0;   /* EOF：不要在这里继续循环 */
        }
        if (buf[0] == '\0') {
            continue;
        }
        v = strtol(buf, &end, 10);
        while (*end == ' ' || *end == '\t') {
            end++;
        }
        if (end == buf || *end != '\0') {
            printf("  输入不合法，请输入一个整数。\n");
            continue;
        }
        *out = (int)v;
        return 1;
    }
}

/* ============ 显示 ============ */

/* 算一段 UTF-8 字符串占多少列：ASCII 占 1 列，中文等宽字符占 2 列 */
static int utf8_columns(const char *s)
{
    const unsigned char *p = (const unsigned char *)s;
    int width = 0;

    while (*p != '\0') {
        unsigned int cp;
        if (*p < 0x80) {
            cp = *p;
            p++;
        } else if ((*p & 0xE0) == 0xC0) {
            cp = (unsigned int)(*p & 0x1F) << 6;
            p++;
            if (*p != '\0') {
                cp |= (unsigned int)(*p & 0x3F);
                p++;
            }
        } else if ((*p & 0xF0) == 0xE0) {
            cp = (unsigned int)(*p & 0x0F) << 12;
            p++;
            if (*p != '\0') {
                cp |= (unsigned int)(*p & 0x3F) << 6;
                p++;
                if (*p != '\0') {
                    cp |= (unsigned int)(*p & 0x3F);
                    p++;
                }
            }
        } else {
            p++;
            cp = 0xFFFD;
        }
        width += (cp >= 0x1100) ? 2 : 1;
    }
    return width;
}

void print_cell(const char *s, int width)
{
    int w = utf8_columns(s);

    fputs(s, stdout);
    while (w < width) {
        putchar(' ');
        w++;
    }
}

void print_cell_right(const char *s, int width)
{
    int w = utf8_columns(s);

    while (w < width) {
        putchar(' ');
        w++;
    }
    fputs(s, stdout);
}

void print_rule(char ch, int width)
{
    int i;
    for (i = 0; i < width; i++) {
        putchar(ch);
    }
    putchar('\n');
}

void print_table_header(void)
{
    print_cell("编号", 8);
    print_cell("品名", 24);
    print_cell("类别", 14);
    print_cell_right("数量", 6);
    putchar(' ');
    print_cell("单位", 6);
    print_cell_right("单价", 9);
    putchar(' ');
    print_cell("有效期", 12);
    print_cell("存放柜", 8);
    print_cell("危险属性", 12);
    putchar('\n');
    print_rule('-', 100);
}

void print_reagent_row(const Reagent *r)
{
    char num[32];

    print_cell(r->id, 8);
    print_cell(r->name, 24);
    print_cell(r->category, 14);
    sprintf(num, "%d", r->quantity);
    print_cell_right(num, 6);
    putchar(' ');
    print_cell(r->unit, 6);
    sprintf(num, "%.2f", r->price);
    print_cell_right(num, 9);
    putchar(' ');
    print_cell(r->expiry, 12);
    print_cell(r->location, 8);
    print_cell(r->hazard, 12);
    putchar('\n');
}
