// 用 Edge + puppeteer-core 打印两份 HTML：front（封面+目录，无页码）和 body（正文，带页脚页码）
// 用法：node print_report.js front.html body.html front.pdf body.pdf
const puppeteer = require("C:/Users/Hezil/.dsh/profiles/desktop/node_modules/dsh-univer-office/node_modules/puppeteer-core");
const fs = require("fs");
const path = require("path");

const [frontHtml, bodyHtml, outFront, outBody] = process.argv.slice(2);
const edge = "C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe";

const FOOTER =
  '<div style="width:100%;text-align:center;font-family:\'Times New Roman\',\'SimSun\',serif;font-size:9.5pt;color:#000;">' +
  '<span class="pageNumber"></span></div>';

(async () => {
  const browser = await puppeteer.launch({
    executablePath: edge,
    headless: true,
    args: ["--no-sandbox", "--disable-gpu", "--allow-file-access-from-files"],
  });
  const page = await browser.newPage();

  async function render(htmlPath, outPath, withFooter) {
    const url = "file:///" + path.resolve(htmlPath).replace(/\\/g, "/");
    await page.goto(url, { waitUntil: "load" });
    await page.evaluateHandle("document.fonts.ready");
    await new Promise((r) => setTimeout(r, 400));
    const buf = await page.pdf({
      format: "A4",
      printBackground: true,
      displayHeaderFooter: withFooter,
      headerTemplate: "<span></span>",
      footerTemplate: FOOTER,
      margin: { top: "25mm", bottom: "25mm", left: "32mm", right: "32mm" },
    });
    fs.writeFileSync(outPath, buf);
    console.log("written", outPath, buf.length);
  }

  await render(frontHtml, outFront, false);
  await render(bodyHtml, outBody, true);
  await browser.close();
})().catch((e) => {
  console.error("ERR", e.message);
  process.exit(1);
});
