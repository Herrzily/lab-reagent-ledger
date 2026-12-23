// 按课程设计报告模板生成 v2 报告（Univer Doc Facade）
const { readFile } = await import("node:fs/promises");

const NS = api.Enum.NamedStyleType;
const HA = api.Enum.HorizontalAlign;
const BN = api.Enum.BooleanNumber;
const FIG = "C:/Users/Hezil/Desktop/上大杂物/C语言/课题/lab-reagent-ledger/report/figures/";

let tocPages = {};
try {
  tocPages = JSON.parse(await readFile(FIG + "toc_pages.json", "utf8"));
} catch (e) {
  tocPages = {};
}

const BODY = { ff: "Times New Roman", eastAsiaFontFamily: "宋体", fs: 12 };
const HEAD = { ff: "Times New Roman", eastAsiaFontFamily: "宋体" };
const CODE = { ff: "Consolas", eastAsiaFontFamily: "宋体", fs: 10 };
const CAP = { ff: "Times New Roman", eastAsiaFontFamily: "仿宋", fs: 11 };

function styleP(p, style) {
  if (!p.setStyle(style)) throw new Error("setStyle failed: " + JSON.stringify(style));
  return p;
}

function title(text, size) {
  const p = doc.appendParagraph(text);
  return styleP(p, {
    namedStyleType: NS.NORMAL_TEXT,
    horizontalAlign: HA.CENTER,
    textStyle: { ...HEAD, fs: size, bl: BN.TRUE },
  });
}

function center(text, size, font) {
  const p = doc.appendParagraph(text);
  return styleP(p, {
    namedStyleType: NS.NORMAL_TEXT,
    horizontalAlign: HA.CENTER,
    textStyle: { ...(font || BODY), fs: size },
  });
}

function h1(text) {
  const p = doc.appendParagraph(text);
  return styleP(p, {
    namedStyleType: NS.HEADING_1,
    textStyle: { ...HEAD, fs: 15, bl: BN.TRUE },
  });
}

function h2(text) {
  const p = doc.appendParagraph(text);
  return styleP(p, {
    namedStyleType: NS.HEADING_2,
    textStyle: { ...HEAD, fs: 14, bl: BN.TRUE },
  });
}

function h3(text) {
  const p = doc.appendParagraph(text);
  return styleP(p, {
    namedStyleType: NS.HEADING_3,
    textStyle: { ...HEAD, fs: 12, bl: BN.TRUE },
  });
}

function body(text) {
  const p = doc.appendParagraph(text);
  return styleP(p, { namedStyleType: NS.NORMAL_TEXT, textStyle: { ...BODY } });
}

function caption(text) {
  const p = doc.appendParagraph(text);
  return styleP(p, {
    namedStyleType: NS.NORMAL_TEXT,
    horizontalAlign: HA.CENTER,
    textStyle: { ...CAP },
  });
}

function code(lines) {
  for (const line of lines) {
    const p = doc.appendParagraph(line);
    p.setStyle({ namedStyleType: NS.NORMAL_TEXT, textStyle: { ...CODE } });
  }
}

function table(rows, widths, opts) {
  const total = widths.reduce((a, b) => a + b, 0);
  const t = doc.insertTableFromData(rows, {
    width: total,
    columnWidths: widths,
    headerRowCount: (opts && opts.headerRows) || 0,
  });
  if (!t) throw new Error("insertTableFromData failed");
  return t;
}

async function image(src, width) {
  const bytes = await readFile(FIG + src);
  const dataUri = "data:image/png;base64," + Buffer.from(bytes).toString("base64");
  const anchor = doc.appendParagraph("");
  anchor.setStyle({ horizontalAlign: HA.CENTER });
  const range = anchor.getRange();
  const w0 = bytes.readUInt32BE(16);
  const h0 = bytes.readUInt32BE(20);
  const height = Math.round(width * h0 / w0);
  const img = await doc.insertImage({
    source: dataUri,
    imageSourceType: api.Enum.ImageSourceType.BASE64,
    width: width,
    height: height,
    wrappingStyle: api.Enum.TextWrappingStyle.INLINE,
    textRange: {
      startOffset: range.startOffset,
      endOffset: range.startOffset,
      collapsed: true,
      segmentId: anchor.getSegmentId(),
    },
  });
  if (!img) throw new Error("insertImage failed: " + src);
}

function strWidth(s) {
  let w = 0;
  for (const ch of s) w += ch.codePointAt(0) >= 0x1100 ? 2 : 1;
  return w;
}

function tocLine(level, key, text) {
  const prefix = level === 2 ? "　　" : "";
  let line = prefix + text;
  const page = tocPages[key] === undefined ? "" : String(tocPages[key]);
  const dots = ".".repeat(Math.max(2, 104 - strWidth(line)));
  const p = doc.appendParagraph(line + dots + " " + page);
  return styleP(p, { namedStyleType: NS.NORMAL_TEXT, textStyle: { ...BODY, fs: 11 } });
}

// ---------------- 封面 ----------------
center("上海大学", 30, { ff: "KaiTi", eastAsiaFontFamily: "华文行楷", fs: 30 });
title("C语言程序设计(强)", 30);
title("课程设计报告", 30);

table([
  ["课程设计成绩", "得分"],
  ["仓库过程性证据(40 分)", ""],
  ["系统功能（30 分）", ""],
  ["测试与健壮性（15 分）", ""],
  ["文档规范（15 分）", ""],
  ["总分", ""],
], [300, 150]);

table([
  ["课程名称", "C语言程序设计(强)"],
  ["课程编号", "GBK2200005"],
  ["报告题目", "实验室试剂耗材台账管理系统"],
], [120, 380]);

table([
  ["学号：", "26123669", "姓名：", "苏佳宁"],
  ["学号：", "26123654", "姓名：", "鲍逸宸"],
  ["学号：", "26123720", "姓名：", "马兆堉"],
], [80, 170, 80, 170]);

center("2026 年 12 月", 15, BODY);

// ---------------- 目录 ----------------
const tocTitle = doc.appendParagraph("目　录");
styleP(tocTitle, {
  namedStyleType: NS.NORMAL_TEXT,
  horizontalAlign: HA.CENTER,
  textStyle: { ...HEAD, fs: 18, bl: BN.TRUE },
});

tocLine(1, "1", "1.  数据格式与文件描述");
tocLine(2, "1.1", "1.1  数据文件格式");
tocLine(2, "1.2", "1.2  功能描述");
tocLine(2, "1.3", "1.3  要求");
tocLine(1, "2", "2.  问题分析");
tocLine(1, "3", "3.  总体设计");
tocLine(2, "3.1", "3.1  功能模块设计");
tocLine(2, "3.2", "3.2  系统界面设计");
tocLine(2, "3.3", "3.3  数据结构设计");
tocLine(2, "3.4", "3.4  函数设计");
tocLine(1, "4", "4.  详细设计");
tocLine(2, "4.1", "4.1  各个函数的调用关系图");
tocLine(2, "4.2", "4.2  各个函数的功能描述");
tocLine(1, "5", "5.  功能测试");
tocLine(2, "5.1", "5.1  初始化界面");
tocLine(2, "5.2", "5.2  查询试剂信息");
tocLine(2, "5.3", "5.3  删除试剂信息");
tocLine(2, "5.4", "5.4  修改试剂信息");
tocLine(2, "5.5", "5.5  新增试剂信息");
tocLine(2, "5.6", "5.6  排序试剂");
tocLine(2, "5.7", "5.7  分类统计");
tocLine(2, "5.8", "5.8  临期预警");
tocLine(2, "5.9", "5.9  同柜冲突检查");
tocLine(2, "5.10", "5.10  低库存提醒");
tocLine(2, "5.11", "5.11  保存数据与退出系统");
tocLine(2, "5.12", "5.12  错误输入处理");
tocLine(1, "6", "6.  调试过程中的问题");
tocLine(1, "7", "7.  总结");
tocLine(1, "附1", "附1  小组分工");
tocLine(1, "附2", "附2  AI 使用说明");

// ---------------- 正文标题与引言 ----------------
center("实验室试剂耗材台账管理系统", 22, BODY);
body("实验室试剂耗材台账管理系统是实验室日常管理试剂和耗材的辅助工具，能够规范试剂信息的记录、查询和保存，并对有效期、危险品摆放和库存数量给出提醒，提高台账管理的效率和安全性。");
body("本设计涉及函数、结构体、指针、单链表、文件操作和模块化设计等内容，利用带表头的单链表组织数据，结合文件读写保存数据，构建一个完整的菜单式信息管理系统。");

// ---------------- 1 ----------------
h1("1.  数据格式与文件描述");
h2("1.1  数据文件格式");
body("每条试剂记录包括编号、品名、CAS 号、类别、数量、单位、单价、有效期、存放柜和危险属性，各字段的约定如表 1-1 所示。多条记录保存在文本文件 data/reagents.csv 中，一行一条，字段之间用竖线“|”分隔，以“#”开头的行是注释。文件样例见图 1-1。");
table([
  ["字段", "类型(长度)", "说明", "示例"],
  ["编号", "字符串(16)", "唯一标识，字母和数字组成", "R001"],
  ["品名", "字符串(64)", "试剂中文名称", "无水乙醇"],
  ["CAS号", "字符串(32)", "化学物质登记号", "64-17-5"],
  ["类别", "字符串(32)", "有机溶剂、氧化剂、强酸等", "有机溶剂"],
  ["数量", "整数", "库存数量，允许为 0", "12"],
  ["单位", "字符串(16)", "瓶、g、mL 等", "瓶"],
  ["单价", "浮点", "单位：元，保留两位小数", "18.50"],
  ["有效期", "字符串(12)", "格式固定为 YYYY-MM-DD", "2027-06-30"],
  ["存放柜", "字符串(16)", "柜号", "A1"],
  ["危险属性", "字符串(32)", "易燃、氧化剂、还原剂、强酸、强碱、无", "易燃"],
], [60, 90, 270, 110], { headerRows: 1 });
caption("表 1-1  数据文件字段说明");
body("样例数据共 12 条，覆盖了已过期、临期、零库存、低库存和同柜冲突等情况。程序在加载时跳过了空行和注释行，剥掉首行可能存在的 UTF-8 BOM，并统一去掉行尾的 \\r、\\n，使文件在 Windows 和 Linux 下都能正常读取。字段不足 10 个的行会被跳过并给出警告；保存时写入两行注释表头，再按与加载完全相同的格式写出每条记录。");
await image("fig1-data.png", 540);
caption("图 1-1  数据文件格式示例");

h2("1.2  功能描述");
body("设计一个实验室试剂耗材台账管理系统，利用单链表处理试剂信息，要求实现如下功能：");
body("（1）初始化菜单：程序开始运行后显示主菜单，完整列出全部功能，可反复操作直至退出。");
body("（2）新增试剂：依次输入 10 个字段，检查编号重复后插入链表尾部。");
body("（3）删除试剂：按编号查找并删除，找不到时输出提示。");
body("（4）修改试剂：先按编号查找，直接回车表示保留原字段，只修改输入了新值的部分。");
body("（5）查询试剂：支持按编号、按名称关键字、按类别查询以及显示全部记录，查不到时给出提示。");
body("（6）排序：按编号、品名、数量、有效期或单价进行升序或降序排列并输出。");
body("（7）分类统计：按类别汇总品种数、总数量和总价值，按存放柜汇总品种数和总量。");
body("（8）临期预警：按剩余天数顺序列出已过期和临期（默认 30 天内）的试剂，阈值可调。");
body("（9）危化品同柜冲突检查：检查同柜中氧化剂与还原剂、氧化剂与易燃物、强酸与强碱的混放。");
body("（10）低库存提醒：列出数量不超过阈值（默认 5）的记录，按数量升序。");
body("（11）保存与退出：可以手动保存，退出时自动把数据写回文件。");

h2("1.3  要求");
body("（1）源码要求：用函数实现各功能，核心数据组织使用单链表，不直接使用现成的链表容器；文件加载与保存使用 C 语言文件操作；代码书写规范，有简要注释和函数说明。");
body("（2）报告要求：报告包括数据格式与文件描述、问题分析、总体设计、详细设计、功能测试、调试过程中的问题、总结、小组分工和 AI 使用说明等部分。");

// ---------------- 2 ----------------
h1("2.  问题分析");
body("实验室试剂耗材管理目前主要依靠纸本台账和人工记忆。试剂种类多，有效期、存放位置和危险属性各不相同。日常使用中，查找一瓶试剂的库存需要逐页翻找；有效期没有提醒，常常开盖后才发现已经过期；氧化剂与还原剂、强酸与强碱放在同一个柜子里，安全检查时存在隐患；库存快用完时没有人知道，等到实验当天才临时采购；盘点时要按类别和柜号手工统计，既费时又容易出错。");
body("针对这些问题，系统需要把记录持久保存并能重新加载，能按编号或条件快速查找，能方便地增删改，能按几个常用字段排序，能按类别和存放柜自动统计，并针对有效期、同柜冲突和低库存给出主动提醒。使用者是实验室的研究生和本科生，程序以控制台菜单方式运行，输入编号选择功能，输出以表格形式显示。");

// ---------------- 3 ----------------
h1("3.  总体设计");
h2("3.1  功能模块设计");
body("系统按职责分为入口、交互、业务和工具四层，功能模块如图 3-1 所示。main.c 完成数据文件路径输入、加载数据、进入菜单循环和退出保存；menu.c 负责菜单显示、输入校验和功能分发；list.c 实现单链表的各类操作；file_io.c 负责文件的解析与保存；features.c 实现临期预警、同柜冲突、统计和低库存提醒；util.c 提供输入、日期换算和表格打印等通用工具；reagent.h 定义数据结构与常量。");
await image("fig1-modules.png", 540);
caption("图 3-1  系统功能模块图");

h2("3.2  系统界面设计");
body("程序采用控制台菜单界面。启动后先提示输入数据文件路径（直接回车使用 data/reagents.csv），加载完成后显示主菜单。主菜单列出 1～9 和 0 共十个选项，查询和特色功能各有子菜单。执行完一项操作后返回主菜单，直到选择 0 退出；输入非法选项时给出提示并重新显示菜单。主菜单如图 3-2 所示。");
await image("fig3-2-menu.png", 520);
caption("图 3-2  系统主菜单");

h2("3.3  数据结构设计");
body("每条试剂记录用 Reagent 结构体保存，字段与表 1-1 一致；单链表结点 Node 包含数据域 data 和指向下一个结点的指针 next，定义如下：");
code([
  "typedef struct {",
  "    char   id[16];        /* 试剂编号 */",
  "    char   name[64];      /* 品名 */",
  "    char   cas[32];       /* CAS 号 */",
  "    char   category[32];  /* 类别 */",
  "    int    quantity;      /* 库存数量 */",
  "    char   unit[16];      /* 单位 */",
  "    double price;         /* 单价 */",
  "    char   expiry[12];    /* 有效期 YYYY-MM-DD */",
  "    char   location[16];  /* 存放柜 */",
  "    char   hazard[32];    /* 危险属性 */",
  "} Reagent;",
  "",
  "typedef struct Node {",
  "    Reagent      data;",
  "    struct Node *next;",
  "} Node;",
]);
body("链表采用带头结点的形式，头结点不保存有效数据，第一条记录在 head->next 处，空表时 head->next 为 NULL。这样插入和删除时不需要单独判断首结点，遍历统一从 head->next 开始。常量 LEN_* 规定各字段的最大长度，SORT_BY_* 规定排序字段的编号。");

h2("3.4  函数设计");
body("表 3-1 列出各模块的主要函数、功能和参数说明。增删改和文件操作以 0 表示成功、-1 表示失败；查询函数返回命中的条数或结点指针。");
table([
  ["函数名称", "功能", "参数说明"],
  ["list_create", "创建头结点", "无；返回头指针，失败返回 NULL"],
  ["list_destroy", "释放整条链表", "head：头结点指针"],
  ["list_size", "统计记录条数", "head：头结点指针；返回条数"],
  ["list_find_by_id", "按编号查找", "head：头结点；id：编号；返回结点指针或 NULL"],
  ["list_push_back", "尾部插入记录", "head：头结点；item：待插入记录；成功 0，失败 -1"],
  ["list_remove_by_id", "按编号删除", "head：头结点；id：编号；成功 0，未找到 -1"],
  ["list_update_by_id", "按编号修改", "head：头结点；id：旧编号；item：新记录；成功 0，失败 -1"],
  ["list_sort", "按字段排序", "head；field：排序字段；ascending：1 升序，0 降序"],
  ["list_print", "打印全部记录", "head：头结点指针；返回打印条数"],
  ["list_print_by_name", "名称关键字查询", "head；keyword：名称关键字；返回命中条数"],
  ["list_print_by_category", "类别精确查询", "head；category：类别；返回命中条数"],
  ["data_load", "读取文件并加载到链表", "path：文件路径；head；out_count：返回条数；成功 0"],
  ["data_save", "把链表保存到文件", "path：文件路径；head；成功 0，失败 -1"],
  ["expiry_scan", "临期预警", "head；days：预警天数；返回命中条数"],
  ["hazard_check", "同柜冲突检查", "head：头结点指针；返回冲突条数"],
  ["stats_by_category", "按类别统计", "head：头结点指针"],
  ["stats_by_location", "按存放柜统计", "head：头结点指针"],
  ["low_stock_notice", "低库存提醒", "head；threshold：库存阈值；返回命中条数"],
  ["input_line / input_int", "读一行 / 读整数", "prompt：提示语；buf/out：输出；EOF 返回 0"],
  ["date_to_days / days_from_today", "日期换算", "date：日期字符串；返回天数或 -1"],
  ["print_table_header / print_reagent_row", "打印表头 / 一行记录", "r：记录指针；无"],
], [170, 150, 220], { headerRows: 1 });
caption("表 3-1  函数说明");

// ---------------- 4 ----------------
h1("4.  详细设计");
h2("4.1  各个函数的调用关系图");
body("函数调用关系如图 4-1 所示。main 依次调用 list_create、data_load、menu_loop、data_save 和 list_destroy；menu_loop 根据用户选择调用 do_add 等菜单功能函数，这些函数再调用 list.c、features.c 和 file_io.c 中的接口；输入、日期和打印等工具函数被多个模块共用。");
await image("fig2-calls.png", 540);
caption("图 4-1  函数调用关系图");

h2("4.2  各个函数的功能描述");
body("下面按模块说明主要函数的功能和实现要点，并给出部分核心代码。");
h3("4.2.1  初始化与退出");
body("list_create 用 malloc 分配一个结点作为头结点，并把 next 置为 NULL；list_destroy 从头结点开始逐个释放结点。main 启动时调用 list_create，加载失败时仍以空台账继续运行，退出前调用 data_save 保存数据并释放链表。");
code([
  "Node *list_create(void)",
  "{",
  "    Node *head = (Node *)malloc(sizeof(Node));",
  "    if (head == NULL) {",
  "        return NULL;",
  "    }",
  "    head->next = NULL;",
  "    return head;",
  "}",
  "",
  "void list_destroy(Node *head)",
  "{",
  "    Node *p = head;",
  "",
  "    while (p != NULL) {",
  "        Node *next = p->next;",
  "        free(p);",
  "        p = next;",
  "    }",
  "}",
]);

h3("4.2.2  单链表基本操作");
body("尾插函数 list_push_back 从 head 开始，沿 next 走到最后一个结点，把新结点挂到 p->next。新结点的 data 用结构体整体赋值，next 必须先置为 NULL，否则新的结点内部可能残留野指针，遍历时会访问非法地址。空表时循环不执行，直接挂在头结点后面，不需要额外分支。");
code([
  "int list_push_back(Node *head, const Reagent *item)",
  "{",
  "    Node *node;",
  "    Node *p;",
  "",
  "    if (head == NULL || item == NULL) {",
  "        return -1;",
  "    }",
  "    node = (Node *)malloc(sizeof(Node));",
  "    if (node == NULL) {",
  "        return -1;",
  "    }",
  "    node->data = *item;",
  "    node->next = NULL;",
  "",
  "    p = head;",
  "    while (p->next != NULL) {",
  "        p = p->next;",
  "    }",
  "    p->next = node;",
  "    return 0;",
  "}",
]);
body("删除函数 list_remove_by_id 用 prev 和 p 两个指针同步后移，prev 一开始指向头结点。找到编号相同的结点后执行 prev->next = p->next 把它从链上跳过，再 free 释放结点；删除第一个结点时不需要特判。遍历结束仍未找到返回 -1。");
code([
  "int list_remove_by_id(Node *head, const char *id)",
  "{",
  "    Node *prev;",
  "    Node *p;",
  "",
  "    if (head == NULL || id == NULL) {",
  "        return -1;",
  "    }",
  "    prev = head;",
  "    p = head->next;",
  "    while (p != NULL) {",
  "        if (strcmp(p->data.id, id) == 0) {",
  "            prev->next = p->next;",
  "            free(p);",
  "            return 0;",
  "        }",
  "        prev = p;",
  "        p = p->next;",
  "    }",
  "    return -1;",
  "}",
]);
body("查找和修改函数均顺序遍历链表：list_find_by_id 用 strcmp 比较编号，命中返回结点指针；list_update_by_id 先按旧编号定位，如果新编号与原编号不同还要确认新编号没有被其他记录占用，最后用结构体整体赋值。list_print、list_print_by_name 和 list_print_by_category 分别输出全部记录、按关键字模糊匹配的记录和按类别精确匹配的记录，返回输出的条数。");
body("排序函数 list_sort 采用链表归并排序：list_split 用快慢指针找到中点并断开，list_merge_sort 递归排序左右两半，list_merge 合并两条已有序的链表。合并时在栈上设一个哑结点 dummy，每次比较两个子链表的当前结点，把较小（降序时较大）的结点接到尾部；某一半为空时把另一半整条接上。字段比较由 reagent_compare 完成：编号和品名用 strcmp，数量、单价直接比较，有效期先用 date_to_days 转成天数再比较；ascending 控制升序或降序，相等时优先取前一半的结点，因此是稳定的。算法时间复杂度为 O(n log n)，只修改 next 指针，不搬动数据。");

h3("4.2.3  文件读写");
body("数据加载 data_load 以只读方式打开文件，用 fgets 逐行读入（缓冲区 512 字节）。每行先去掉行尾的 \\r、\\n，第一行若以 UTF-8 BOM 开头则剥掉三个字节，跳过空行和 # 注释行。对数据行用 strtok 按“|”依次分解出 10 个字段，字符串字段用 strncpy 定长拷贝并保证以 '\\0' 结尾，数量和单价用 atoi、atof 转换。字段数不足的行累计警告并跳过，解析成功的记录通过 list_push_back 追加到链表尾部，最后关闭文件并返回加载条数。");
body("数据保存 data_save 以写方式打开文件，先写两行注释作为表头，再遍历 head->next 用 fprintf 按与加载一致的顺序写出每个字段，最后检查 fclose 的返回值。保存成功后再启动程序能够读回同样的记录。");
code([
  "int data_save(const char *path, const Node *head)",
  "{",
  "    FILE *fp;",
  "    const Node *p;",
  "",
  "    if (path == NULL || head == NULL) {",
  "        return -1;",
  "    }",
  "    fp = fopen(path, \"w\");",
  "    if (fp == NULL) {",
  "        printf(\"  无法写入数据文件：%s\\n\", path);",
  "        return -1;",
  "    }",
  "    fprintf(fp, \"# 实验室试剂耗材台账数据（UTF-8，字段间用竖线分隔）\\n\");",
  "    fprintf(fp, \"# 编号|品名|CAS号|类别|数量|单位|单价|有效期|存放柜|危险属性\\n\");",
  "    for (p = head->next; p != NULL; p = p->next) {",
  "        fprintf(fp, \"%s|%s|%s|%s|%d|%s|%.2f|%s|%s|%s\\n\",",
  "                p->data.id, p->data.name, p->data.cas, p->data.category,",
  "                p->data.quantity, p->data.unit, p->data.price,",
  "                p->data.expiry, p->data.location, p->data.hazard);",
  "    }",
  "    if (fclose(fp) != 0) {",
  "        return -1;",
  "    }",
  "    return 0;",
  "}",
]);

h3("4.2.4  特色功能");
body("临期预警 expiry_scan 先对每条记录调用 date_to_days 检查日期格式，格式非法的记录单独计数并跳过；格式合法的用 days_from_today 计算剩余天数，把负数（已过期）和不超过 days 的记录指针及天数放入临时数组，按天数升序做插入排序后逐条打印，并在记录下方显示“已过期 N 天”或“还剩 N 天”。");
body("同柜冲突检查 hazard_check 用双重循环比较每一对记录，只在存放柜相同时判断危险属性。冲突规则由 conflict_reason 统一给出：氧化剂与还原剂、氧化剂与易燃物、强酸与强碱；命中时打印柜号、两种试剂的名称、危险属性和冲突原因。");
body("分类统计 stats_by_category 顺序遍历记录，对当前类别先检查它前面是否已经出现过，出现过就跳过，否则再完整遍历一遍累加品种数、数量和价值（price×quantity），最后输出合计；stats_by_location 思路相同，分组字段换成 location。低库存提醒 low_stock_notice 统计 quantity 不超过 threshold 的记录，申请临时指针数组保存后按数量升序插入排序输出，数量为 0 的记录排在最前面。");

h3("4.2.5  辅助函数");
body("input_line 用 fgets 读入一行并去掉行尾换行，超长时主动丢弃缓冲区外的剩余字符，返回 1 表示读到一行、0 表示输入流结束；input_int 用 strtol 校验是否为合法整数，不是就重新提问。date_to_days 把 YYYY-MM-DD 换算成连续天数序号，days_from_today 与当天比较得到剩余天数。print_cell 按中文占两列的显示宽度对齐表格，print_reagent_row 输出一行记录。程序在 Windows 下用 SetConsoleOutputCP(65001) 和 SetConsoleCP(65001) 设置控制台代码页，保证中文显示正常。");

// ---------------- 5 ----------------
h1("5.  功能测试");
body("测试环境为 Windows 10/11、MinGW gcc 4.6.2，编译选项 -std=c99 -Wall -Wextra -g，无错误、无警告。以 data/reagents.csv 的 12 条记录为样例，采用手动交互和重定向批量输入两种方式；临期预警的结果按运行日期 2026-12-23 计算。完整的 40 条测试用例见仓库 docs/04-test-cases.md，主要用例摘录如表 5-1。");
table([
  ["编号", "测试项", "预期结果", "结论"],
  ["TC-01", "加载样例数据", "提示已加载 12 条记录", "通过"],
  ["TC-04", "BOM + CRLF + 坏行文件", "正常加载，1 行警告", "通过"],
  ["TC-07", "保存后重新启动", "数据与退出前一致", "通过"],
  ["TC-12", "按名称查询“乙醇”", "找到 1 条（R001）", "通过"],
  ["TC-16", "新增重复编号 R001", "提示编号已存在", "通过"],
  ["TC-19", "修改时回车保留原值", "仅数量变为 9", "通过"],
  ["TC-24", "按数量升序排序", "0,1,2,2,3,4,5,6,7,8,10,12", "通过"],
  ["TC-28", "按类别统计", "合计 12 种 / 60 / 1255.00 元", "通过"],
  ["TC-31", "临期预警 30 天", "3 条：过期 23 天、过期 3 天、还剩 2 天", "通过"],
  ["TC-33", "同柜冲突检查", "发现 5 处冲突", "通过"],
  ["TC-34", "低库存阈值 5", "命中 7 条，0 瓶排最前", "通过"],
  ["TC-38", "输入流结束", "提示 EOF 并正常保存退出", "通过"],
], [55, 160, 270, 55], { headerRows: 1 });
caption("表 5-1  功能测试用例（摘要）");

h2("5.1  初始化界面");
body("程序启动后显示标题，提示输入数据文件路径，加载成功后给出记录条数并显示主菜单，如图 5-1 所示。");
await image("fig5-1-init.png", 500);
caption("图 5-1  初始化界面");

h2("5.2  查询试剂信息");
body("查询子菜单支持按编号、名称关键字和类别查询。输入编号 R001 的结果如图 5-2。按名称“乙醇”查到 1 条，按类别“强酸”查到 2 条，查询不存在的编号会输出“未找到”提示。");
await image("fig5-2-query.png", 500);
caption("图 5-2  按编号查询");

h2("5.3  删除试剂信息");
body("输入待删除编号 R002，删除成功后给出提示，再次查看全部记录时已不含该记录；删除不存在的编号 R999 会提示未找到。运行情况如图 5-3。");
await image("fig5-3-delete.png", 500);
caption("图 5-3  删除试剂");

h2("5.4  修改试剂信息");
body("修改时先按编号查找，找到后逐项显示当前值，直接回车保留原值。把 R001 的数量改为 20 后提示修改成功，其余字段不变，如图 5-4。");
await image("fig5-4-modify.png", 500);
caption("图 5-4  修改试剂");

h2("5.5  新增试剂信息");
body("新增时依次输入 10 个字段，编号重复会拒绝插入。录入编号 R100 的记录后提示新增成功，如图 5-5。");
await image("fig5-5-add.png", 500);
caption("图 5-5  新增试剂");

h2("5.6  排序试剂");
body("排序可以选择编号、品名、数量、有效期或单价，以及升序或降序。按数量升序的结果如图 5-6，数量为 0 的 R012 排在最前。");
await image("fig5-6-sort.png", 500);
caption("图 5-6  按数量升序排序");

h2("5.7  分类统计");
body("统计功能分别按类别和存放柜汇总。样例数据按类别合计品种 12、总量 60、总价值 1255.00 元，按存放柜统计结果如图 5-7。");
await image("fig5-7-stats.png", 500);
caption("图 5-7  分类统计");

h2("5.8  临期预警");
body("预警默认阈值为 30 天，已过期的记录按过期天数排在前面。2026-12-23 运行时命中 R002（已过期 23 天）、R005（已过期 3 天）和 R008（还剩 2 天），如图 5-8。");
await image("fig5-8-expiry.png", 500);
caption("图 5-8  临期预警");

h2("5.9  同柜冲突检查");
body("程序对同柜的每两条记录检查冲突，命中规则时给出柜号、试剂名称、危险属性和原因。样例数据共发现 5 处冲突，如图 5-9。");
await image("fig5-9-hazard.png", 500);
caption("图 5-9  同柜冲突检查");

h2("5.10  低库存提醒");
body("默认阈值为 5，列出数量不超过该值的记录并按数量升序排列。样例数据命中 7 条，库存为 0 的乙酸乙酯排在最前，如图 5-10。");
await image("fig5-10-low.png", 500);
caption("图 5-10  低库存提醒");

h2("5.11  保存数据与退出系统");
body("选择菜单 9 可以手动保存，选择 0 退出时程序自动保存并释放链表。保存格式与加载一致，重新启动后数据保持一致，如图 5-11。");
await image("fig5-11-save.png", 500);
caption("图 5-11  保存与退出系统");

h2("5.12  错误输入处理");
body("对非法菜单选项、非数字输入以及输入流提前结束，程序都会给出提示并保持正常运行，如图 5-12。");
await image("fig5-12-errors.png", 500);
caption("图 5-12  错误输入处理");

// ---------------- 6 ----------------
h1("6.  调试过程中的问题");
body("问题 1：直接运行 gcc 编译时命令以退出码 1 结束，却没有打印任何错误信息。单独运行 cc1.exe 得到退出码 -1073741515（STATUS_DLL_NOT_FOUND），原因是 cc1.exe 找不到 MinGW 目录下的 DLL。把 C:\\MinGW\\bin 加入 PATH 后编译正常，并把这一处理写进了 build.bat。");
body("问题 2：用文件重定向输入测试时，输入结束后程序不断打印“请选择:”。原因是 fgets 在 EOF 返回 NULL 后，input_line 只是把缓冲区置空，input_int 看到空串继续循环。修改为 input_line 返回读取状态，遇到 EOF 时 input_int 返回失败，menu_loop 打印提示并结束循环。");
body("问题 3：临期判断中 days_from_today 返回的 -1 既可能表示日期格式非法，也可能表示过期恰好 1 天。解决方法是先用 date_to_days 校验日期格式，非法日期单独提示并跳过，格式合法后再计算天数。");
body("问题 4：特色功能提示“回车默认 30”，按回车后却重新提问。原因是这里用的 input_int 不接受空行。改用 input_line 读一行，空串取默认值，输入非数字或非正数也回退到默认值。");
body("问题 5：重定向输入时第一条数据文件路径读成空并立即报 EOF。写最小程序对照后发现 system(\"chcp 65001 > nul\") 的子进程会消耗重定向的标准输入；改用 SetConsoleOutputCP 和 SetConsoleCP 设置代码页后恢复正常，交互式键盘输入不受影响。");
body("问题 6：给测试文件加上 UTF-8 BOM 和 CRLF 换行后，加载结果正确，但警告多算了一行坏数据。原因是程序先判断 '#' 注释再剥 BOM，带 BOM 的注释行被当成数据行解析。把剥 BOM 移到注释判断之前并统一去掉行尾 \\r\\n 后，警告数量与实际坏行一致。");

// ---------------- 7 ----------------
h1("7.  总结");
body("本次课程设计完成了一个功能完整的实验室试剂耗材台账管理系统：使用带头结点的单链表实现增删改查、按五个字段排序和查询，通过文本文件完成数据加载与保存，菜单覆盖全部功能，并实现了临期预警、同柜冲突检查、分类统计和低库存提醒。");
body("开发中主要的收获是对指针操作和边界输入的理解：尾插时新结点的 next 要先置空、删除时要维护前驱指针、EOF 时不能再继续读输入，以及编码、换行符和输入重定向这些课堂之外遇到的问题。把功能拆成小函数，每次修改后编译并用样例数据做回归测试，能明显加快定位问题的速度。系统仍可改进：分类统计目前是两层遍历，记录较多时效率不高，可以改为一次遍历维护类别表；有效期输入可以增加即时校验；还可以增加导出和图形界面等功能。");

// ---------------- 附1 ----------------
h1("附1  小组分工");
table([
  ["姓名", "学号", "负责模块", "主要文件"],
  ["苏佳宁（组长）", "26123669", "单链表核心、文件读写、临期预警、报告统稿", "src/list.c、src/file_io.c、report/"],
  ["鲍逸宸", "26123654", "查询、排序、冲突检查、测试用例", "src/menu.c、src/features.c、docs/04-test-cases.md"],
  ["马兆堉", "26123720", "统计、低库存提醒、样例数据、README", "src/features.c、data/reagents.csv、README.md"],
], [110, 75, 210, 150], { headerRows: 1 });
caption("表 附1-1  小组成员分工");
body("项目使用代码托管网站管理进度，在设计、基础实现和完整实现三个阶段分别打了 v0.1-M1、v0.2-M2、v1.0-M3 三个 tag，提交信息说明了修改内容和原因。报告由苏佳宁统筹，马兆堉负责核对报告表述与 AI 使用说明，全体成员参与了测试和报告检查；个人讲解视频由每位成员分别录制。");

// ---------------- 附2 ----------------
h1("附2  AI 使用说明");
body("本组在以下环节使用了 AI 辅助：搭建项目目录与模块接口、讨论单链表的指针操作和归并排序思路、检查语法错误、整理测试用例与运行记录、对报告文字进行润色和排版。单链表的增删改查和排序函数经过组员逐行阅读，并与测试用例对照修改。");
body("文件读写与四项特色功能的函数由组员在各自环境完成实现后汇总到项目中，AI 没有参与这些函数的编写。AI 给出的建议都先经过编译和运行测试，确认结果正确、能讲清楚后才保留；报告中的运行结果来自程序实际输出，调试问题来自开发日志。");

return { paragraphs: doc.getParagraphs().length, tables: doc.getTables().length, images: doc.getImages().length };
