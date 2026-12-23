/* file_io.c —— 数据文件的加载与保存
 *
 * 文件格式：以 '#' 开头的行是注释；字段之间用 '|' 分隔，一条记录一行，共 10 个字段：
 *   编号|品名|CAS号|类别|数量|单位|单价|有效期|存放柜|危险属性
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file_io.h"
#include "list.h"

#define LINE_BUF 512

/* 把 tok 拷进定长字段，保证以 '\0' 结尾 */
static int copy_field(char *dst, int size, const char *tok)
{
    if (tok == NULL) {
        return -1;
    }
    strncpy(dst, tok, (size_t)(size - 1));
    dst[size - 1] = '\0';
    return 0;
}

int data_load(const char *path, Node *head, int *out_count)
{
    FILE *fp;
    char line[LINE_BUF];
    int count = 0;
    int bad = 0;
    int lineno = 0;

    if (out_count != NULL) {
        *out_count = 0;
    }
    if (path == NULL || head == NULL) {
        return -1;
    }
    fp = fopen(path, "r");
    if (fp == NULL) {
        printf("  打开数据文件失败：%s\n", path);
        return -1;
    }

    while (fgets(line, (int)sizeof(line), fp) != NULL) {
        char *p = line;
        char *tok;
        Reagent r;
        size_t len;
        int ok = 1;

        lineno++;
        /* 去掉行尾的 \n / \r：Windows 文件是 \r\n，Linux 文件是 \n */
        len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        /* 有些编辑器保存 UTF-8 时会加 BOM（EF BB BF），首行要剥掉 */
        if (lineno == 1 && (unsigned char)p[0] == 0xEF &&
            (unsigned char)p[1] == 0xBB && (unsigned char)p[2] == 0xBF) {
            p += 3;
        }
        /* 跳过空行和注释行（BOM 已剥掉，再判断首字符，否则带 BOM 的注释行
         * 会被当成一条缺字段的数据行，警告数量会多算） */
        if (*p == '\0' || *p == '#') {
            continue;
        }

        memset(&r, 0, sizeof(r));

        tok = strtok(p, "|");
        if (copy_field(r.id, LEN_ID, tok) != 0) ok = 0;
        tok = (ok ? strtok(NULL, "|") : NULL);
        if (copy_field(r.name, LEN_NAME, tok) != 0) ok = 0;
        tok = (ok ? strtok(NULL, "|") : NULL);
        if (copy_field(r.cas, LEN_CAS, tok) != 0) ok = 0;
        tok = (ok ? strtok(NULL, "|") : NULL);
        if (copy_field(r.category, LEN_CATEGORY, tok) != 0) ok = 0;
        tok = (ok ? strtok(NULL, "|") : NULL);
        if (tok == NULL) {
            ok = 0;
        } else {
            r.quantity = atoi(tok);
        }
        tok = (ok ? strtok(NULL, "|") : NULL);
        if (copy_field(r.unit, LEN_UNIT, tok) != 0) ok = 0;
        tok = (ok ? strtok(NULL, "|") : NULL);
        if (tok == NULL) {
            ok = 0;
        } else {
            r.price = atof(tok);
        }
        tok = (ok ? strtok(NULL, "|") : NULL);
        if (copy_field(r.expiry, LEN_DATE, tok) != 0) ok = 0;
        tok = (ok ? strtok(NULL, "|") : NULL);
        if (copy_field(r.location, LEN_LOCATION, tok) != 0) ok = 0;
        tok = (ok ? strtok(NULL, "|") : NULL);
        if (copy_field(r.hazard, LEN_HAZARD, tok) != 0) ok = 0;

        if (!ok) {
            bad++;
            continue;
        }
        if (list_push_back(head, &r) != 0) {
            printf("  内存不足，第 %d 行之后的记录未能加载。\n", lineno);
            fclose(fp);
            if (out_count != NULL) {
                *out_count = count;
            }
            return -1;
        }
        count++;
    }

    fclose(fp);
    if (bad > 0) {
        printf("  警告：有 %d 行字段不足 10 个，已跳过。\n", bad);
    }
    if (out_count != NULL) {
        *out_count = count;
    }
    return 0;
}

int data_save(const char *path, const Node *head)
{
    FILE *fp;
    const Node *p;

    if (path == NULL || head == NULL) {
        return -1;
    }
    fp = fopen(path, "w");
    if (fp == NULL) {
        printf("  无法写入数据文件：%s\n", path);
        return -1;
    }

    if (fprintf(fp, "# 实验室试剂耗材台账数据（UTF-8，字段间用竖线分隔）\n") < 0 ||
        fprintf(fp, "# 编号|品名|CAS号|类别|数量|单位|单价|有效期|存放柜|危险属性\n") < 0) {
        fclose(fp);
        return -1;
    }

    for (p = head->next; p != NULL; p = p->next) {
        if (fprintf(fp, "%s|%s|%s|%s|%d|%s|%.2f|%s|%s|%s\n",
                    p->data.id, p->data.name, p->data.cas, p->data.category,
                    p->data.quantity, p->data.unit, p->data.price,
                    p->data.expiry, p->data.location, p->data.hazard) < 0) {
            fclose(fp);
            return -1;
        }
    }

    if (fclose(fp) != 0) {
        return -1;
    }
    return 0;
}
