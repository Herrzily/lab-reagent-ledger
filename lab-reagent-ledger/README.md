# 实验室试剂耗材台账管理系统

C 语言课程设计。用单链表管理实验室试剂的库存、有效期、存放位置和危险属性，支持增删改查、排序、统计，以及临期预警、同柜冲突检查、低库存提醒。

## 目录结构

```
lab-reagent-ledger/
├── README.md
├── build.bat              一键编译（Windows + MinGW）
├── data/
│   └── reagents.csv       样例数据（12 条，含边界情况）
├── docs/
│   ├── 01-git-plan.md     git 里程碑与三人分工计划
│   ├── 02-design.md       M1 设计文档（场景/数据格式/模块图/函数表）
│   └── 03-devlog.md       开发日志
└── src/
    ├── reagent.h          结构体与常量
    ├── list.h / list.c    单链表（核心，手写）
    ├── file_io.h/.c       文件读写（核心，手写）
    ├── features.h/.c      四项特色功能
    ├── util.h / util.c    输入、日期、表格打印
    ├── menu.h / menu.c    菜单与交互
    └── main.c             入口
```

## 编译运行

**Windows（推荐）**：双击 `build.bat`，或在项目根目录执行

```bat
build.bat
app.exe
```

**手动编译**（gcc 在 PATH 里时）：

```bash
gcc -std=c99 -Wall -Wextra -g -o app.exe src/main.c src/menu.c src/list.c src/file_io.c src/features.c src/util.c
```

> 注意：必须在**项目根目录**下运行 `app.exe`，程序默认从 `data/reagents.csv` 读数据（相对路径）。

**当前状态**：`list.c` 单链表功能已全部实现（增删改查、排序、打印）；菜单、工具函数、交互流程已实现并可编译运行；`file_io.c`、`features.c` 里的函数仍是 TODO 桩
## 数据格式

`data/reagents.csv`，UTF-8 文本，一行一条，竖线分隔 10 个字段：

```
编号|品名|CAS号|类别|数量|单位|单价|有效期|存放柜|危险属性
R001|无水乙醇|64-17-5|有机溶剂|12|瓶|18.50|2027-06-30|A1|易燃
```

`#` 开头的行是注释。字段不能为空（`strtok` 会吞掉连续分隔符）。详细字段说明见 `docs/02-design.md`。

## 小组成员与分工

| 姓名 | 学号 | 负责模块 | 主要文件 |
|---|---|---|---|
| 苏佳宁（组长） | 26123669 | 单链表核心、文件读写、临期预警、报告统稿 | `src/list.c`、`src/file_io.c` |
| 鲍逸宸 | —— | 查询、排序、冲突检查、测试用例 | `src/menu.c`（查询/排序分支）、`src/features.c` |
| 马兆堉 | —— | 统计、低库存提醒、样例数据、README | `src/features.c`、`data/` |


## 样例数据说明

`data/reagents.csv` 共 12 条，故意覆盖以下情况，方便演示和测试：

- **已过期**：R002 丙酮（2026-11-30）
- **临期**：R005 盐酸（2026-12-20）、R008 乙醚（2026-12-25）
- **零库存**：R012 乙酸乙酯（数量 0）
- **低库存**：R003、R008、R009
- **同柜冲突**：A1（氧化剂/还原剂/易燃）、B2（强酸/强碱）、C2（氧化剂/易燃）

## 开发约定

- 单链表采用**带头结点**方案，真实数据从 `head->next` 开始
- 返回值统一：`0` 成功，`-1` 失败（查询类返回命中条数）
- 日期统一 `YYYY-MM-DD` 字符串，比较前用 `date_to_days()` 转成整数
- 提交规范与里程碑见 `docs/01-git-plan.md`
