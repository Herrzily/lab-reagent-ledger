# -*- coding: utf-8 -*-
"""生成设计报告用的两张示意图（功能模块图、函数调用关系图）。"""
import os
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))

FONT_TITLE = "C:/Windows/Fonts/msyhbd.ttc"
FONT_BODY = "C:/Windows/Fonts/msyh.ttc"


def fonts():
    return (
        ImageFont.truetype(FONT_TITLE, 38),
        ImageFont.truetype(FONT_TITLE, 26),
        ImageFont.truetype(FONT_BODY, 20),
    )


def box(draw, x, y, w, h, title, body, fill, outline, f_title, f_body):
    draw.rounded_rectangle([x, y, x + w, y + h], radius=16, fill=fill,
                           outline=outline, width=3)
    cx = x + w / 2
    draw.text((cx, y + 34), title, font=f_title, fill="#1F2D3D", anchor="mm")
    if body:
        draw.multiline_text((cx, y + h / 2 + 24), body, font=f_body,
                            fill="#26343F", anchor="mm", align="center", spacing=8)


def arrow(draw, start, end, color="#5B6B7C", width=3, head=13):
    draw.line([start, end], fill=color, width=width)
    import math
    ang = math.atan2(end[1] - start[1], end[0] - start[0])
    p1 = (end[0] - head * math.cos(ang) + head * 0.6 * math.sin(ang),
          end[1] - head * math.sin(ang) - head * 0.6 * math.cos(ang))
    p2 = (end[0] - head * math.cos(ang) - head * 0.6 * math.sin(ang),
          end[1] - head * math.sin(ang) + head * 0.6 * math.cos(ang))
    draw.polygon([end, p1, p2], fill=color)


def fig_modules():
    W, H = 1800, 1010
    img = Image.new("RGB", (W, H), "white")
    d = ImageDraw.Draw(img)
    ft, fh, fb = fonts()

    d.text((W / 2, 42), "系统功能模块图", font=ft, fill="#1F2D3D", anchor="mm")

    blue = ("#E8F0FE", "#4A6FA5")
    green = ("#E6F4EA", "#3B7A57")
    orange = ("#FFF4E5", "#C77700")
    purple = ("#F3E8FD", "#7B4BA5")

    box(d, 650, 95, 500, 112, "main.c",
        "程序入口：读取数据文件路径\n调用加载、菜单循环、退出保存", *blue, fh, fb)
    box(d, 590, 285, 620, 104, "menu.c",
        "菜单显示 · 输入校验 · 各功能分发", *green, fh, fb)

    mods = [
        ("list.c  单链表操作",
         "list_create / list_destroy\nlist_size / list_find_by_id\nlist_push_back / list_remove_by_id\nlist_update_by_id / list_sort\nlist_print / list_print_by_name\nlist_print_by_category"),
        ("file_io.c  文件读写",
         "data_load：逐行解析并尾插\ndata_save：遍历链表写回\n格式：竖线分隔 10 个字段\n# 开头的行视为注释"),
        ("features.c  特色功能",
         "expiry_scan  临期预警\nhazard_check  同柜冲突检查\nstats_by_category  按类别统计\nstats_by_location  按存放柜统计\nlow_stock_notice  低库存提醒"),
        ("util.c  通用工具",
         "input_line / input_int\ndate_to_days / days_from_today\nprint_cell / print_cell_right\nprint_table_header / print_reagent_row"),
    ]
    xs = [90, 500, 910, 1320]
    for x, (title, body) in zip(xs, mods):
        box(d, x, 500, 390, 270, title, body, *orange, fh, fb)
        arrow(d, (900, 389), (x + 195, 500))

    box(d, 560, 855, 680, 120, "reagent.h  数据结构",
        "Reagent 试剂记录结构体 · Node 链表结点\n字段长度常量 · 排序字段编号", *purple, fh, fb)
    for x in xs:
        arrow(d, (x + 195, 770), (900, 855))

    out = os.path.join(HERE, "fig1-modules.png")
    img.save(out)
    return out


def fig_calls():
    W, H = 1900, 1200
    img = Image.new("RGB", (W, H), "white")
    d = ImageDraw.Draw(img)
    ft, fh, fb = fonts()

    d.text((W / 2, 42), "函数调用关系图", font=ft, fill="#1F2D3D", anchor="mm")

    blue = ("#E8F0FE", "#4A6FA5")
    green = ("#E6F4EA", "#3B7A57")
    orange = ("#FFF4E5", "#C77700")
    purple = ("#F3E8FD", "#7B4BA5")
    gray = ("#EEF1F4", "#5B6B7C")

    box(d, 700, 90, 500, 88, "main()", "", *blue, fh, fb)
    box(d, 110, 245, 440, 100, "data_load()",
        "打开文件 → 逐行解析\n→ list_push_back()", *green, fh, fb)
    box(d, 690, 245, 520, 100, "menu_loop()",
        "显示菜单 → 读入选项 → 分发", *green, fh, fb)
    box(d, 1350, 245, 440, 100, "data_save()",
        "遍历链表 → 逐条写回文件", *green, fh, fb)

    arrow(d, (820, 178), (330, 245))
    arrow(d, (950, 178), (950, 245))
    arrow(d, (1080, 178), (1570, 245))

    box(d, 360, 415, 1180, 118, "菜单功能函数（menu.c）",
        "do_add / do_delete / do_modify / do_query / do_show_all\n"
        "do_sort / do_stats / do_features / do_save", *gray, fh, fb)
    arrow(d, (950, 345), (950, 415))

    list_body = ("list_create / list_destroy / list_size\n"
                 "list_find_by_id / list_push_back\n"
                 "list_remove_by_id / list_update_by_id\n"
                 "list_sort（归并排序）\n"
                 "list_print / list_print_by_name\n"
                 "list_print_by_category")
    box(d, 70, 610, 800, 300, "list.c  单链表（核心）", list_body, *orange, fh, fb)
    feat_body = ("expiry_scan → 校验日期、计算剩余天数\n"
                 "hazard_check → 双重遍历 + 冲突规则表\n"
                 "stats_by_category → 分组累加数量与价值\n"
                 "stats_by_location → 按柜号分组累加\n"
                 "low_stock_notice → 筛选 + 按数量排序")
    box(d, 1010, 610, 820, 300, "features.c  特色功能", feat_body, *orange, fh, fb)

    arrow(d, (620, 533), (470, 610))
    arrow(d, (1280, 533), (1410, 610))

    box(d, 230, 990, 1440, 140, "util.c  通用工具（被 menu.c / list.c / features.c 调用）",
        "input_line / input_int / date_to_days / days_from_today\n"
        "print_table_header / print_reagent_row / print_cell / print_rule", *purple, fh, fb)
    arrow(d, (380, 910), (700, 990))
    arrow(d, (1500, 910), (1200, 990))

    out = os.path.join(HERE, "fig2-calls.png")
    img.save(out)
    return out


if __name__ == "__main__":
    print(fig_modules())
    print(fig_calls())
