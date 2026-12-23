# -*- coding: utf-8 -*-
"""从导出的 docx 生成 HTML（用于 Edge 打印 PDF），不改 docx 内容。"""
import sys
import base64
import html
from docx import Document
from docx.oxml.ns import qn
from docx.table import Table
from docx.text.paragraph import Paragraph

src, dst = sys.argv[1], sys.argv[2]

doc = Document(src)

CSS = """
@page { size: A4; margin: 2.2cm 2.3cm 2.2cm 2.3cm; }
body { font-family: "Times New Roman", "SimSun", serif; font-size: 10.8pt; line-height: 1.62; color: #111; margin: 0; padding: 0; }
p { margin: 0 0 6pt 0; text-align: justify; text-indent: 0; }
p.center { text-align: center; text-indent: 0; }
p.title { font-family: "SimHei", sans-serif; font-size: 22pt; font-weight: bold; text-align: center; margin: 70pt 0 10pt 0; line-height: 1.35; }
p.subtitle { font-size: 17pt; text-align: center; margin: 0 0 26pt 0; color: #222; }
p.coverinfo { font-size: 11.5pt; text-align: center; margin: 2pt 0; }
p.h1 { font-family: "SimHei", sans-serif; font-size: 15.5pt; font-weight: bold; margin: 18pt 0 8pt 0; text-align: left; page-break-after: avoid; }
p.h2 { font-family: "SimHei", sans-serif; font-size: 12.5pt; font-weight: bold; margin: 12pt 0 5pt 0; text-align: left; page-break-after: avoid; }
p.caption { font-size: 9pt; text-align: center; margin: -1pt 0 10pt 0; color: #222; page-break-before: avoid; }
p.body { }
p.figure { text-align: center; margin: 6pt 0 3pt 0; page-break-inside: avoid; }
p.figure img { max-width: 100%; }
pre.code { font-family: "Consolas", "Courier New", monospace; font-size: 8.8pt; line-height: 1.4; background: #f6f7f9; border-left: 2px solid #c9d1db; padding: 5pt 8pt; margin: 4pt 0 8pt 0; white-space: pre-wrap; word-break: break-word; page-break-inside: auto; }
table { width: 100%; border-collapse: collapse; margin: 5pt 0 8pt 0; font-size: 9pt; line-height: 1.4; }
th, td { border: 0.6pt solid #8a96a3; padding: 3pt 5pt; text-align: left; vertical-align: top; word-break: break-word; }
th { background: #e9eef4; font-weight: bold; }
tr { page-break-inside: avoid; }
.toc p { margin: 2pt 0; }
"""

parts = []

def image_data_uri(p_el):
    blips = p_el.findall('.//' + qn('a:blip'))
    if not blips:
        return None
    rid = blips[0].get(qn('r:embed'))
    part = doc.part.related_parts.get(rid)
    if part is None:
        return None
    b64 = base64.b64encode(part.blob).decode('ascii')
    return "data:%s;base64,%s" % (part.content_type, b64)


def para_class(par):
    text = par.text
    sizes = [r.font.size.pt for r in par.runs if r.font.size is not None]
    sz = max(sizes) if sizes else 11.0
    bold = any(bool(r.font.bold) for r in par.runs)
    center = (par.alignment == 1)
    if sz >= 20:
        return "title"
    if sz >= 17.5:
        return "subtitle"
    if bold and sz >= 15:
        return "h1"
    if bold and sz >= 12:
        return "h2"
    if center and sz <= 10:
        return "caption"
    if 8.0 <= sz <= 9.6 and not center:
        return "code"
    if center and 11.0 <= sz < 12.5:
        return "center"
    if center and sz == 11.0:
        return "center"
    return "body"


body = doc.element.body
pre_buf = []
in_pre = False
skip_toc = False

def flush_code():
    global pre_buf, in_pre
    if pre_buf:
        parts.append('<pre class="code">' + html.escape("\n".join(pre_buf)) + "</pre>")
    pre_buf = []
    in_pre = False

tbl_count = 0
for child in body.iterchildren():
    if child.tag == qn('w:p'):
        par = Paragraph(child, doc)
        cls = para_class(par)
        img = image_data_uri(child)
        if img is not None:
            flush_code()
            parts.append('<p class="figure"><img src="%s" style="width: 15.6cm;" /></p>' % img)
            continue
        text = par.text
        if cls == "code":
            in_pre = True
            if text.strip() == "":
                pre_buf.append("")
            else:
                pre_buf.append(text)
            continue
        flush_code()
        if text.strip() == "":
            continue
        esc = html.escape(text)
        if cls == "center":
            if "小组成员" in text or "完成日期" in text:
                parts.append('<p class="coverinfo">%s</p>' % esc)
            else:
                parts.append('<p class="center">%s</p>' % esc)
        elif cls == "caption":
            parts.append('<p class="caption">%s</p>' % esc)
        elif cls == "body" and text.strip() == "目　录":
            parts.append('<p class="h1">%s</p>' % esc)
        else:
            parts.append('<p class="%s">%s</p>' % (cls, esc))
    elif child.tag == qn('w:tbl'):
        flush_code()
        table = Table(child, doc)
        rows_html = []
        for i, row in enumerate(table.rows):
            cells = []
            for c in row.cells:
                txt = "\n".join(p.text for p in c.paragraphs if p.text.strip())
                tag = "th" if i == 0 else "td"
                cells.append("<%s>%s</%s>" % (tag, html.escape(txt).replace("\n", "<br>"), tag))
            rows_html.append("<tr>" + "".join(cells) + "</tr>")
        parts.append("<table>" + "".join(rows_html) + "</table>")
        tbl_count += 1
flush_code()

html_doc = "<!DOCTYPE html><html lang='zh-CN'><head><meta charset='utf-8'><title>实验室试剂耗材台账管理系统设计报告</title><style>" + CSS + "</style></head><body>" + "".join(parts) + "</body></html>"

with open(dst, "w", encoding="utf-8") as f:
    f.write(html_doc)

print("tables:", tbl_count, "blocks:", len(parts))
