# -*- coding: utf-8 -*-
"""合并 front.pdf 和 body.pdf，并输出总页数。用法：python merge_pdf.py front.pdf body.pdf out.pdf"""
import sys
import fitz

front, body, out = sys.argv[1], sys.argv[2], sys.argv[3]
doc = fitz.open()
doc.insert_pdf(fitz.open(front))
doc.insert_pdf(fitz.open(body))
doc.set_metadata({"title": "实验室试剂耗材台账管理系统课程设计报告", "author": "苏佳宁 鲍逸宸 马兆堉"})
doc.save(out, garbage=3, deflate=True)
print("pages:", doc.page_count)
