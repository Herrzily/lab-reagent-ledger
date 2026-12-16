/* file_io.h —— 数据文件加载与保存
 *
 * 文件格式（文本，UTF-8）：
 *   以 '#' 开头的行是注释；字段之间用竖线 '|' 分隔，一条记录一行，共 10 个字段：
 *   编号|品名|CAS号|类别|数量|单位|单价|有效期|存放柜|危险属性
 */
#ifndef FILE_IO_H
#define FILE_IO_H

#include "reagent.h"

/* 从 path 读取全部记录，追加到 head 指向的链表尾部。
 * 成功返回 0，并通过 out_count 带回条数；打开失败返回 -1。 */
int data_load(const char *path, Node *head, int *out_count);

/* 把整条链表写回 path（覆盖原文件）。成功返回 0，失败返回 -1。 */
int data_save(const char *path, const Node *head);

#endif /* FILE_IO_H */
