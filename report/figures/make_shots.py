# -*- coding: utf-8 -*-
"""把真实运行输出渲染成终端截图样式的 PNG，用于设计报告第 5 章。
运行日志在 report/figures/runs/ 下，是 app.exe 重定向输入的实际输出。
"""
import os
from PIL import Image, ImageDraw, ImageFont

BASE = os.path.dirname(os.path.abspath(__file__))
RUNS = os.path.join(BASE, "runs")
DATA = os.path.abspath(os.path.join(BASE, "..", "..", "data", "reagents.csv"))

TERM_FONT = ImageFont.truetype("C:/Windows/Fonts/simsun.ttc", 17, index=1)  # NSimSun 等宽
TITLE_FONT = ImageFont.truetype("C:/Windows/Fonts/msyh.ttc", 14)

COLS = 100
LINE_H = 24
WIN_W = 900
PAD_X = 16
PAD_Y = 12
BAR_H = 32


def char_cols(ch):
    return 2 if ord(ch) >= 0x1100 else 1


def wrap_line(line, cols=COLS):
    if line == "":
        return [""]
    out = []
    cur = ""
    width = 0
    for ch in line:
        w = char_cols(ch)
        if width + w > cols:
            out.append(cur)
            cur = ch
            width = w
        else:
            cur += ch
            width += w
    out.append(cur)
    return out


def render(lines, out_name, title, bg="#0c0c0c", fg="#d4d4d4", bar="#2d2d2d",
           bar_fg="#dddddd"):
    wrapped = []
    for line in lines:
        wrapped.extend(wrap_line(line.rstrip("\r\n")))
    height = BAR_H + PAD_Y * 2 + len(wrapped) * LINE_H
    img = Image.new("RGB", (WIN_W, height), bg)
    d = ImageDraw.Draw(img)
    d.rectangle([0, 0, WIN_W, BAR_H], fill=bar)
    d.text((12, BAR_H // 2), title, font=TITLE_FONT, fill=bar_fg, anchor="lm")
    y = BAR_H + PAD_Y
    for line in wrapped:
        d.text((PAD_X, y), line, font=TERM_FONT, fill=fg)
        y += LINE_H
    img.save(os.path.join(BASE, out_name))


def read_log(name):
    with open(os.path.join(RUNS, name + ".txt"), "r", encoding="utf-8") as f:
        return f.read().splitlines()


def slice_lines(name, ranges):
    lines = read_log(name)
    out = []
    for (start, end) in ranges:
        out.extend(lines[start - 1:end])
    return out


def main():
    specs = [
        ("fig3-2-menu.png", "init", [(7, 16)], "app.exe — 主菜单"),
        ("fig5-1-init.png", "init", [(2, 16)], "app.exe — 初始化与加载数据"),
        ("fig5-2-query.png", "query", [(17, 21)], "app.exe — 按编号查询 R001"),
        ("fig5-3-delete.png", "delete", [(17, 18)], "app.exe — 删除 R002"),
        ("fig5-4-modify.png", "modify", [(17, 19)], "app.exe — 修改 R001 的数量"),
        ("fig5-5-add.png", "add", [(17, 18)], "app.exe — 新增 R100"),
        ("fig5-6-sort.png", "sort", [(17, 35)], "app.exe — 按数量升序"),
        ("fig5-7-stats.png", "stats", [(17, 34)], "app.exe — 分类统计"),
        ("fig5-8-expiry.png", "expiry", [(17, 27)], "app.exe — 临期预警（30 天）"),
        ("fig5-9-hazard.png", "hazard", [(17, 24)], "app.exe — 同柜冲突检查"),
        ("fig5-10-low.png", "low", [(17, 28)], "app.exe — 低库存提醒（阈值 5）"),
        ("fig5-11-save.png", "save", [(16, 30)], "app.exe — 保存与退出"),
        ("fig5-12-errors.png", "errors", [(16, 32)], "app.exe — 错误输入处理"),
    ]
    for out_name, log_name, ranges, title in specs:
        render(slice_lines(log_name, ranges), out_name, title)

    # 图 1-1 数据文件样例（浅色，像记事本里的文件）
    with open(DATA, "r", encoding="utf-8") as f:
        data_lines = f.read().splitlines()[:10]
    render(data_lines, "fig1-data.png", "data/reagents.csv",
           bg="#ffffff", fg="#1f1f1f", bar="#e8e8e8", bar_fg="#333333")
    print("screenshots generated")


if __name__ == "__main__":
    main()
