# -*- coding: utf-8 -*-
"""把按模板生成的 Univer docx 转成打印用 HTML（内容不改，仅做版式）。"""
import sys
import base64
import html
import re
from docx import Document
from docx.oxml.ns import qn
from docx.table import Table
from docx.text.paragraph import Paragraph

src, front_dst, body_dst = sys.argv[1], sys.argv[2], sys.argv[3]

doc = Document(src)

CSS = """
body { font-family: "Times New Roman", "SimSun", serif; font-size: 12pt; line-height: 1.5; color: #000; margin: 0; text-align: justify; }
p { margin: 0; text-indent: 2em; }
p.school { font-family: "STXingkai", "KaiTi", "KaiTi_GB2312", serif; font-size: 30pt; text-align: center; text-indent: 0; margin: 30pt 0 10pt 0; line-height: 1.2; }
p.covertitle { font-family: "SimSun", "Times New Roman", serif; font-size: 30pt; font-weight: bold; text-align: center; text-indent: 0; margin: 4pt 0; line-height: 1.25; }
p.coverdate { font-size: 15pt; text-align: center; text-indent: 0; margin: 22pt 0 0 0; }
p.toc-title { font-size: 18pt; font-weight: bold; text-align: center; text-indent: 0; margin: 18pt 0 14pt 0; }
p.toc { font-size: 11pt; line-height: 1.5; text-indent: 0; margin: 0; white-space: nowrap; }
div.toc { display: flex; font-size: 11pt; line-height: 1.5; text-indent: 0; margin: 0; }
span.toc-text { white-space: pre; }
span.toc-dots { flex: 1; border-bottom: 1px dotted #000; margin: 0 3pt 0.25em 3pt; min-width: 1em; }
span.toc-page { min-width: 1.5em; text-align: right; }
p.bodytitle { font-size: 22pt; text-align: center; text-indent: 0; margin: 6pt 0 12pt 0; }
p.h1 { font-size: 15pt; font-weight: bold; text-indent: 0; margin: 14pt 0 6pt 0; text-align: left; page-break-after: avoid; }
p.h2 { font-size: 14pt; font-weight: bold; text-indent: 0; margin: 10pt 0 4pt 0; text-align: left; page-break-after: avoid; }
p.h3 { font-size: 12pt; font-weight: bold; text-indent: 0; margin: 8pt 0 3pt 0; text-align: left; page-break-after: avoid; }
p.caption { font-family: "FangSong", "仿宋", serif; font-size: 11pt; text-align: center; text-indent: 0; margin: 2pt 0 8pt 0; }
p.figure { text-align: center; text-indent: 0; margin: 6pt 0 0 0; page-break-inside: avoid; }
p.figure img { max-width: 100%; }
pre.code { font-family: "Consolas", "SimSun", monospace; font-size: 9.5pt; line-height: 1.35; margin: 2pt 0 6pt 0; white-space: pre-wrap; word-break: break-word; text-align: left; background: #f7f8fa; padding: 2pt 6pt; border-left: 2pt solid #c8d0da; page-break-inside: auto; }
table { border-collapse: collapse; width: 100%; margin: 4pt 0 6pt 0; }
table.data { table-layout: fixed; font-size: 9pt; line-height: 1.3; }
table.data th, table.data td { border: 0.6pt solid #7a7a7a; padding: 2pt 4pt; vertical-align: top; word-break: break-word; }
table.data th { background: #f0f0f0; font-weight: bold; }
table.table-score { width: 58%; table-layout: fixed; margin: 16pt auto 12pt auto; font-size: 10.5pt; }
table.table-score th, table.table-score td { border: 0.75pt solid #000; padding: 4pt 8pt; vertical-align: middle; }
table.table-score th:first-child, table.table-score td:first-child { width: 64%; }
table.table-score th:last-child, table.table-score td:last-child { width: 36%; }
table.table-score th { font-weight: normal; background: none; text-align: center; }
table.table-course { width: 72%; margin: 10pt auto; font-size: 12pt; }
table.table-course td { border: none; padding: 3pt 8pt; }
table.table-course td:nth-child(2) { border-bottom: 0.75pt solid #000; }
table.table-student { width: 82%; margin: 14pt auto; font-size: 12pt; }
table.table-student td { border: none; padding: 5pt 2pt; }
table.table-student td:nth-child(2), table.table-student td:nth-child(4) { border-bottom: 0.75pt solid #000; }
tr { page-break-inside: avoid; }
.pagebreak { page-break-before: always; height: 0; }
"""

parts = []
split_index = None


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
    sz = max(sizes) if sizes else 12.0
    bold = any(bool(r.font.bold) for r in par.runs)
    center = (par.alignment == 1)
    if text == "上海大学":
        return "school"
    if text in ("C语言程序设计(强)", "课程设计报告"):
        return "covertitle"
    if text == "目　录":
        return "toc-title"
    if center and sz >= 20:
        return "bodytitle"
    if bold and sz >= 14.5:
        return "h1"
    if bold and sz >= 13.5:
        return "h2"
    if bold and sz >= 11.5:
        return "h3"
    if center and 10.5 <= sz <= 11.5:
        return "caption"
    if center and 14.5 <= sz <= 15.5:
        return "coverdate"
    if 9.0 <= sz <= 10.5 and not center:
        return "code"
    if 10.5 < sz < 11.8 and not center:
        return "toc"
    if center:
        return "center"
    return "body"


body = doc.element.body
pre_buf = []


def flush_code():
    global pre_buf
    if pre_buf:
        parts.append('<pre class="code">' + html.escape("\n".join(pre_buf)) + "</pre>")
    pre_buf = []


table_index = 0
for child in body.iterchildren():
    if child.tag == qn('w:p'):
        par = Paragraph(child, doc)
        cls = para_class(par)
        img = image_data_uri(child)
        if img is not None:
            flush_code()
            parts.append('<p class="figure"><img src="%s" /></p>' % img)
            continue
        text = par.text
        if cls == "code":
            pre_buf.append(text)
            continue
        flush_code()
        if text.strip() == "":
            continue
        esc = html.escape(text)
        if cls == "toc":
            m = re.match(r'^(.*?)(\.{2,})\s*(\d+)?\s*$', text)
            if m:
                parts.append(
                    '<div class="toc"><span class="toc-text">%s</span>'
                    '<span class="toc-dots"></span>'
                    '<span class="toc-page">%s</span></div>'
                    % (html.escape(m.group(1)), m.group(3) or "")
                )
                continue
        if cls == "toc-title":
            parts.append('<div class="pagebreak"></div>')
        if cls == "bodytitle":
            if split_index is None:
                split_index = len(parts)
        if cls == "center":
            parts.append('<p style="text-align:center;text-indent:0;">%s</p>' % esc)
        else:
            parts.append('<p class="%s">%s</p>' % (cls, esc))
    elif child.tag == qn('w:tbl'):
        flush_code()
        table = Table(child, doc)
        table_index += 1
        rows = list(table.rows)
        if table_index == 1:
            tclass, use_th = "table-score", False
        elif table_index == 2:
            tclass, use_th = "table-course", False
        elif table_index == 3:
            tclass, use_th = "table-student", False
        else:
            tclass, use_th = "data", True
        rows_html = []
        for ri, row in enumerate(rows):
            tag = "th" if (use_th and ri == 0) else "td"
            cells = []
            for c in row.cells:
                txt = "<br>".join(html.escape(p.text) for p in c.paragraphs if p.text.strip())
                cells.append("<%s>%s</%s>" % (tag, txt, tag))
            rows_html.append("<tr>" + "".join(cells) + "</tr>")
        if use_th and rows_html:
            inner = "<thead>" + rows_html[0] + "</thead><tbody>" + "".join(rows_html[1:]) + "</tbody>"
        else:
            inner = "".join(rows_html)
        parts.append('<table class="%s">%s</table>' % (tclass, inner))

flush_code()

if split_index is None:
    raise SystemExit("body title not found")

HEAD = (
    "<!DOCTYPE html><html lang='zh-CN'><head><meta charset='utf-8'>"
    "<title>实验室试剂耗材台账管理系统课程设计报告</title><style>"
    + CSS + "</style></head><body>"
)

front_doc = HEAD + "".join(parts[:split_index]) + "</body></html>"
body_doc = HEAD + "".join(parts[split_index:]) + "</body></html>"

with open(front_dst, "w", encoding="utf-8") as f:
    f.write(front_doc)
with open(body_dst, "w", encoding="utf-8") as f:
    f.write(body_doc)

print("tables:", table_index, "blocks:", len(parts))
