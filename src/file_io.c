/* file_io.c —— 数据文件的加载与保存
 *
 * 【课程要求：文件读写必须手写实现，这一部分由你完成】
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file_io.h"
#include "list.h"

int data_load(const char *path, Node *head, int *out_count)
{
    /* TODO：按下面的步骤写
     * 1) fp = fopen(path, "r"); 失败就输出提示并 return -1;
     * 2) char line[256]; while (fgets(line, sizeof(line), fp) != NULL)
     *    a. 跳过注释行和空行：line[0] == '#' 或 line[0] == '\n' 或 '\r'
     *    b. 用 strtok(line, "|") 依次取出 10 个字段：
     *       tok = strtok(line, "|"); 之后每次 strtok(NULL, "|")
     *    c. 字符串字段用 strncpy(dst, tok, size-1); dst[size-1] = '\0'; 保证结尾
     *       数量用 atoi(tok)，单价用 atof(tok)
     *    d. 组装成 Reagent，调用 list_push_back(head, &r)；
     *       返回 0 说明插入成功，count++
     * 3) fclose(fp); *out_count = count; return 0;
     *
     * 坑：
     * - strtok 会把连续的分隔符当成一个，空字段会被“吞掉”，所以样例数据里
     *   每个字段都不能为空；遇到缺字段的行（tok 提前变 NULL）直接跳过并计数告警。
     * - fgets 会保留行尾 '\n'，最后一个字段要自己把 '\n' 和 '\r' 切掉。
     */
    (void)path;
    (void)head;
    if (out_count != NULL) {
        *out_count = 0;
    }
    printf("【TODO】data_load() 还没实现，本次没有读取任何记录。\n");
    return -1;
}

int data_save(const char *path, const Node *head)
{
    /* TODO：
     * 1) fp = fopen(path, "w"); 失败 return -1;
     * 2) 先写一行注释作为表头：fprintf(fp, "# 编号|品名|...|危险属性\n");
     * 3) 遍历 head->next，逐条
     *    fprintf(fp, "%s|%s|%s|%s|%d|%s|%.2f|%s|%s|%s\n", ...);
     * 4) fclose(fp) 记得判返回值；全部成功 return 0。
     *
     * 注意：保存格式必须和加载格式完全一致，否则下次启动读回来就乱了。 */
    (void)path;
    (void)head;
    printf("【TODO】data_save() 还没实现，数据没有写入文件。\n");
    return -1;
}
