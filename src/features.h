/* features.h —— 四项特色功能
 *
 * 这四项是说明书里“至少一项特色功能”的答案，也是报告里好写的部分。
 */
#ifndef FEATURES_H
#define FEATURES_H

#include "reagent.h"

/* 临期预警的默认阈值（天） */
#define EXPIRY_WARN_DAYS     30
/* 低库存的默认阈值 */
#define LOW_STOCK_THRESHOLD  5

/* 1. 临期预警：列出 days 天内过期以及已过期的记录，按剩余天数升序打印。
 *    返回命中的条数。 */
int expiry_scan(const Node *head, int days);

/* 2. 危化品同柜冲突检查：同一存放柜里存了互不相容的试剂就报警。
 *    返回发现的问题条数。 */
int hazard_check(const Node *head);

/* 3. 分类统计：按类别汇总品种数、总数量、总价值。 */
void stats_by_category(const Node *head);

/* 4. 按存放柜统计：每个柜子里放了几种、总量多少。 */
void stats_by_location(const Node *head);

/* 5. 低库存提醒：列出数量小于等于 threshold 的记录，按数量升序。
 *    返回命中的条数。 */
int low_stock_notice(const Node *head, int threshold);

#endif /* FEATURES_H */
