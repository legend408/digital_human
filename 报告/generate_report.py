from pathlib import Path

from docx import Document
from docx.enum.section import WD_SECTION
from docx.enum.table import WD_CELL_VERTICAL_ALIGNMENT, WD_TABLE_ALIGNMENT
from docx.enum.text import WD_ALIGN_PARAGRAPH, WD_BREAK
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Cm, Inches, Pt, RGBColor


ROOT = Path(__file__).resolve().parent
OUT = ROOT / "C++智能数字人助手_执行结果与核心代码报告.docx"

BLUE = "2E74B5"
DARK = "1F4D78"
LIGHT = "E8EEF5"
GRAY = "F2F4F7"
INK = RGBColor(31, 31, 31)


def set_cell_shading(cell, fill):
    tc_pr = cell._tc.get_or_add_tcPr()
    shd = tc_pr.find(qn("w:shd"))
    if shd is None:
        shd = OxmlElement("w:shd")
        tc_pr.append(shd)
    shd.set(qn("w:fill"), fill)


def set_cell_margins(cell, top=100, start=120, bottom=100, end=120):
    tc = cell._tc
    tc_pr = tc.get_or_add_tcPr()
    tc_mar = tc_pr.first_child_found_in("w:tcMar")
    if tc_mar is None:
        tc_mar = OxmlElement("w:tcMar")
        tc_pr.append(tc_mar)
    for side, value in (("top", top), ("start", start), ("bottom", bottom), ("end", end)):
        node = tc_mar.find(qn(f"w:{side}"))
        if node is None:
            node = OxmlElement(f"w:{side}")
            tc_mar.append(node)
        node.set(qn("w:w"), str(value))
        node.set(qn("w:type"), "dxa")


def set_repeat_table_header(row):
    tr_pr = row._tr.get_or_add_trPr()
    tbl_header = OxmlElement("w:tblHeader")
    tbl_header.set(qn("w:val"), "true")
    tr_pr.append(tbl_header)


def font_run(run, name="Microsoft YaHei", size=10.5, bold=None, color=None):
    run.font.name = name
    run._element.get_or_add_rPr().rFonts.set(qn("w:eastAsia"), name)
    run._element.get_or_add_rPr().rFonts.set(qn("w:ascii"), name)
    run._element.get_or_add_rPr().rFonts.set(qn("w:hAnsi"), name)
    run.font.size = Pt(size)
    if bold is not None:
        run.bold = bold
    if color is not None:
        run.font.color.rgb = color


def add_text(doc, text="", bold=False, size=10.5, align=None, after=5, first_line=True):
    p = doc.add_paragraph()
    p.paragraph_format.space_after = Pt(after)
    p.paragraph_format.line_spacing = 1.25
    if first_line:
        p.paragraph_format.first_line_indent = Cm(0.74)
    if align is not None:
        p.alignment = align
    r = p.add_run(text)
    font_run(r, size=size, bold=bold, color=INK)
    return p


def add_heading(doc, text, level=1):
    p = doc.add_paragraph(style=f"Heading {level}")
    p.paragraph_format.keep_with_next = True
    r = p.add_run(text)
    return p


def add_code(doc, code, caption=None):
    if caption:
        p = doc.add_paragraph()
        p.paragraph_format.space_before = Pt(4)
        p.paragraph_format.space_after = Pt(3)
        r = p.add_run(caption)
        font_run(r, size=9.5, bold=True, color=RGBColor.from_string(DARK))
    table = doc.add_table(rows=1, cols=1)
    table.alignment = WD_TABLE_ALIGNMENT.CENTER
    table.autofit = False
    table.columns[0].width = Inches(6.25)
    cell = table.cell(0, 0)
    set_cell_shading(cell, "F6F8FA")
    set_cell_margins(cell, top=100, start=140, bottom=100, end=140)
    p = cell.paragraphs[0]
    p.paragraph_format.space_after = Pt(0)
    p.paragraph_format.line_spacing = 1.0
    for i, line in enumerate(code.strip().splitlines()):
        if i:
            p.add_run("\n")
        r = p.add_run(line)
        font_run(r, name="Consolas", size=8.3, color=RGBColor(35, 35, 35))
    doc.add_paragraph().paragraph_format.space_after = Pt(1)


def add_result(doc, command, output):
    add_code(doc, f"> {command}\n{output}", "执行结果")


def add_bullet(doc, text):
    p = doc.add_paragraph(style="List Bullet")
    p.paragraph_format.space_after = Pt(3)
    p.paragraph_format.line_spacing = 1.2
    r = p.add_run(text)
    font_run(r, size=10.5, color=INK)


def add_feature_table(doc):
    rows = [
        ("数字人管理", "查看形象、修改资料、修改表情", "通过"),
        ("文字聊天", "知识库匹配、未知问句回复、自动保存记录", "通过"),
        ("模拟语音识别", "识别音乐、天气、计算、娱乐、学习等命令", "通过"),
        ("音乐播放", "分类歌单、播放、暂停、恢复、停止、随机推荐", "通过"),
        ("天气查询", "六座城市天气、空气质量、出行与穿衣建议", "通过"),
        ("计算器", "加、减、乘、除、取模、负数及错误处理", "通过"),
        ("记录管理", "查看和清空聊天记录", "通过"),
        ("输入校验", "非数字菜单、非法年龄、未知命令和错误算式", "通过"),
    ]
    table = doc.add_table(rows=1, cols=3)
    table.alignment = WD_TABLE_ALIGNMENT.CENTER
    table.autofit = False
    widths = [Inches(1.35), Inches(4.1), Inches(0.8)]
    headers = ["功能模块", "实现内容", "结果"]
    for i, text in enumerate(headers):
        cell = table.rows[0].cells[i]
        cell.width = widths[i]
        set_cell_shading(cell, LIGHT)
        set_cell_margins(cell)
        cell.vertical_alignment = WD_CELL_VERTICAL_ALIGNMENT.CENTER
        p = cell.paragraphs[0]
        p.alignment = WD_ALIGN_PARAGRAPH.CENTER
        font_run(p.add_run(text), size=10, bold=True, color=RGBColor.from_string(DARK))
    set_repeat_table_header(table.rows[0])
    for feature, content, result in rows:
        cells = table.add_row().cells
        for i, text in enumerate((feature, content, result)):
            cells[i].width = widths[i]
            set_cell_margins(cells[i])
            cells[i].vertical_alignment = WD_CELL_VERTICAL_ALIGNMENT.CENTER
            p = cells[i].paragraphs[0]
            p.alignment = WD_ALIGN_PARAGRAPH.CENTER if i != 1 else WD_ALIGN_PARAGRAPH.LEFT
            font_run(p.add_run(text), size=9.5, color=INK)
    return table


doc = Document()
section = doc.sections[0]
section.top_margin = Inches(0.85)
section.bottom_margin = Inches(0.8)
section.left_margin = Inches(0.9)
section.right_margin = Inches(0.9)
section.header_distance = Inches(0.35)
section.footer_distance = Inches(0.35)

styles = doc.styles
normal = styles["Normal"]
normal.font.name = "Microsoft YaHei"
normal._element.rPr.rFonts.set(qn("w:eastAsia"), "Microsoft YaHei")
normal.font.size = Pt(10.5)
normal.paragraph_format.space_after = Pt(5)
normal.paragraph_format.line_spacing = 1.25

for style_name, size, color, before, after in [
    ("Heading 1", 16, BLUE, 14, 7),
    ("Heading 2", 13, BLUE, 10, 5),
    ("Heading 3", 11, DARK, 7, 4),
]:
    st = styles[style_name]
    st.font.name = "Microsoft YaHei"
    st._element.rPr.rFonts.set(qn("w:eastAsia"), "Microsoft YaHei")
    st.font.size = Pt(size)
    st.font.bold = True
    st.font.color.rgb = RGBColor.from_string(color)
    st.paragraph_format.space_before = Pt(before)
    st.paragraph_format.space_after = Pt(after)

header = section.header.paragraphs[0]
header.alignment = WD_ALIGN_PARAGRAPH.RIGHT
font_run(header.add_run("C++智能数字人助手课程设计报告"), size=8.5, color=RGBColor(110, 110, 110))
footer = section.footer.paragraphs[0]
footer.alignment = WD_ALIGN_PARAGRAPH.CENTER
font_run(footer.add_run("课程设计验收材料"), size=8.5, color=RGBColor(110, 110, 110))

# Cover
for _ in range(5):
    doc.add_paragraph()
p = doc.add_paragraph()
p.alignment = WD_ALIGN_PARAGRAPH.CENTER
font_run(p.add_run("C++智能数字人助手"), size=28, bold=True, color=RGBColor.from_string(DARK))
p = doc.add_paragraph()
p.alignment = WD_ALIGN_PARAGRAPH.CENTER
font_run(p.add_run("执行结果与核心代码报告"), size=20, bold=True, color=RGBColor.from_string(BLUE))
doc.add_paragraph()
p = doc.add_paragraph()
p.alignment = WD_ALIGN_PARAGRAPH.CENTER
font_run(p.add_run("面向对象程序设计课程设计"), size=13, color=RGBColor(80, 80, 80))
for _ in range(7):
    doc.add_paragraph()
for label, value in [
    ("项目名称", "C++智能数字人助手"),
    ("开发语言", "C++17"),
    ("构建工具", "CMake"),
    ("报告日期", "2026年6月4日"),
]:
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    font_run(p.add_run(f"{label}："), size=11, bold=True, color=INK)
    font_run(p.add_run(value), size=11, color=INK)
doc.add_page_break()

add_heading(doc, "1 项目概述", 1)
add_text(
    doc,
    "本项目采用 C++ 面向对象和模块化设计，实现一个可在命令行中交互的智能数字人助手。"
    "系统由主控制器统一调度，包含数字人信息管理、文字聊天、模拟语音识别、音乐播放、天气查询、"
    "计算器和聊天记录管理等功能，并针对常见错误输入进行了处理。",
)
add_heading(doc, "1.1 系统运行环境", 2)
add_bullet(doc, "操作系统：Windows")
add_bullet(doc, "开发语言：C++17")
add_bullet(doc, "构建工具：CMake 3.20 及以上")
add_bullet(doc, "编译工具链：CLion 自带 MinGW")
add_bullet(doc, "程序入口：1/main.cpp")
add_heading(doc, "1.2 功能测试总览", 2)
add_feature_table(doc)

add_heading(doc, "2 程序启动与主控制流程", 1)
add_text(doc, "程序启动后创建 SystemController 对象，通过循环菜单持续接收用户输入；输入 0 时正常退出。")
add_result(
    doc,
    r".\cmake-build-debug\digital_human_assistant.exe",
    """====== C++智能数字人助手 ======
1. 查看数字人形象
2. 修改数字人信息
3. 文字聊天
4. 模拟语音识别
5. 功能命令中心
6. 查看聊天记录
7. 清空聊天记录
8. 系统说明
9. 修改数字人表情
0. 退出系统
选择功能:""",
)
add_code(
    doc,
    """void SystemController::run() {
    while (true) {
        int choice = -1;
        showMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\\n');
            cout << "请输入数字菜单选项。\\n";
            continue;
        }
        handleChoice(choice);
        if (choice == 0) break;
    }
}""",
    "核心代码：主菜单循环与非数字输入处理",
)

add_heading(doc, "3 数字人信息管理", 1)
add_text(doc, "数字人模块通过继承 Person 类保存姓名、年龄和性别，并扩展性格和表情属性。")
add_result(
    doc,
    "依次输入：2、测试人、abc、-1、22、女、沉稳、9、自信、1",
    """年龄: abc
年龄必须是非负整数，请重新输入: -1
年龄必须是非负整数，请重新输入: 22
数字人信息修改成功！
当前表情: 开心
请输入新的表情: 自信
数字人表情修改成功！
姓名: 测试人 年龄: 22 性别: 女
性格: 沉稳 表情: 自信""",
)
add_code(
    doc,
    """while (!(cin >> age) || age < 0) {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\\n');
    cout << "年龄必须是非负整数，请重新输入: ";
}

human.changeEmotion(emotion);
human.showEmotion();""",
    "核心代码：年龄校验与表情修改",
)

add_heading(doc, "4 文字聊天与模拟语音识别", 1)
add_heading(doc, "4.1 文字聊天", 2)
add_text(doc, "文字聊天模块使用关键词知识库匹配回答；未匹配的问题返回默认提示，问答记录自动写入文件。")
add_result(
    doc,
    "进入文字聊天，依次输入：你好、你能做什么、火星怎么样、q",
    """问问ChatGPT: 你好
ChatGPT 5.5: 你好，我是数字人助手！
回复ChatGPT: 你能做什么
ChatGPT 5.5: 我可以聊天，识别命令，查询天气，播放音乐，计算和保存记录
回复ChatGPT: 火星怎么样
ChatGPT 5.5: 你说的是什么呀？我暂时还不明白这些QAQ。
回复ChatGPT: q
已退出文字聊天模式""",
)
add_code(
    doc,
    """string ChatBot::matchKeyword(string question) {
    for (auto& item : knowledgeBase) {
        if (question.find(item.first) != string::npos)
            return item.second;
    }
    return "你说的是什么呀？我暂时还不明白这些QAQ。";
}""",
    "核心代码：聊天关键词匹配",
)
add_heading(doc, "4.2 模拟语音识别", 2)
add_text(doc, "模拟语音识别读取一行文字，根据其中包含的关键词判断命令类型。")
add_result(
    doc,
    "依次输入：播放音乐、查询天气、计算一下、讲个笑话、随便聊聊、q",
    """识别结果: 音乐命令
识别结果: 天气命令
识别结果: 计算命令
识别结果: 娱乐命令
识别结果: 普通聊天
已退出模拟语音识别""",
)
add_code(
    doc,
    """if (input.find("音乐") != string::npos)
    return "音乐命令";
else if (input.find("天气") != string::npos)
    return "天气命令";
else if (input.find("计算") != string::npos)
    return "计算命令";
else
    return "普通聊天";""",
    "核心代码：语音命令分类",
)

add_heading(doc, "5 功能命令中心", 1)
add_heading(doc, "5.1 音乐播放", 2)
add_text(doc, "音乐模块提供分类歌单，并保存当前播放状态，实现播放、暂停、恢复和停止操作。")
add_result(
    doc,
    "进入音乐模块，依次输入：卡农、暂停、暂停、停止、停止、不存在的歌、q",
    """正在播放【卡农】，聆听愉快~
音乐已暂停：【卡农】
音乐已恢复播放：【卡农】
音乐已停止播放：【卡农】
当前没有正在播放的音乐
暂未收录，但可以为你推荐：晴天""",
)
add_code(
    doc,
    """void MusicPlayer::pauseMusic() {
    if (!isPlaying) {
        cout << "当前没有正在播放的音乐" << endl;
    } else if (isPaused) {
        isPaused = false;
        cout << "音乐已恢复播放：【" << currentSong << "】" << endl;
    } else {
        isPaused = true;
        cout << "音乐已暂停：【" << currentSong << "】" << endl;
    }
}""",
    "核心代码：音乐播放状态管理",
)

add_heading(doc, "5.2 天气查询", 2)
add_text(doc, "天气模块支持北京、上海、广州、深圳、成都和杭州，并提供空气质量、出行建议和穿衣建议。")
add_result(
    doc,
    "进入天气模块，依次输入：北京、火星、q",
    """城市:北京 | 天气:晴 | 温度:25℃ | 风向:微风 |
空气质量:优 | 出行建议:适合外出 | 穿衣建议:建议穿薄外套
抱歉，暂未收录【火星】的天气数据！""",
)
add_code(
    doc,
    """if (city == "北京") {
    cout << "城市:北京 | 天气:晴 | 温度:25℃ | 风向:微风"
         << " | 空气质量:优 | 出行建议:适合外出"
         << " | 穿衣建议:建议穿薄外套" << endl;
} else {
    cout << "抱歉，暂未收录【" << city << "】的天气数据！" << endl;
}""",
    "核心代码：天气查询与未知城市处理",
)

add_heading(doc, "5.3 计算器", 2)
add_text(doc, "计算器支持带空格或不带空格的算式，可处理末尾等号、负数、取模和错误输入。")
add_result(
    doc,
    "依次输入：5+3、89-9=、-5--3、5%2、10/0、5.5%2、abc",
    """运算结果：8
运算结果：80
运算结果：-2
运算结果：1
运算错误：除数不能为 0！
运算错误：取模运算仅支持整数！
算式格式错误，请输入类似 5 + 3、89-9=、10/2、5%2 的运算。""",
)
add_code(
    doc,
    """if (ch == '+' || ch == '-' || ch == '*' ||
    ch == '/' || ch == '%') {
    opPos = i;
    op = ch;
    break;
}

case '%':
    if ((int)a != a || (int)b != b)
        cout << "运算错误：取模运算仅支持整数！" << endl;
    else if (b == 0)
        cout << "运算错误：取模运算除数不能为 0！" << endl;
    else
        result = (int)a % (int)b;""",
    "核心代码：算式解析与取模校验",
)

add_heading(doc, "6 聊天记录管理", 1)
add_text(doc, "系统使用文件流将文字聊天和模拟语音识别结果追加保存至 chat_record.txt，并支持查看与清空。")
add_result(
    doc,
    "主菜单依次输入：6、7、6",
    """====== 历史聊天记录 ======
用户: 你好
数字人: 你好，我是数字人助手！
------------------------
系统提示: 聊天记录已成功清空！
聊天记录已清空。
====== 历史聊天记录 ======
（暂无聊天记录）""",
)
add_code(
    doc,
    """void FileManager::saveRecord(string user, string bot) {
    ofstream fout("chat_record.txt", ios::app);
    if (fout.is_open()) {
        fout << "用户: " << user << endl;
        fout << "数字人: " << bot << endl;
        fout << "------------------------" << endl;
    }
}

void FileManager::clearRecord() {
    ofstream fout("chat_record.txt", ios::trunc);
}""",
    "核心代码：记录追加保存与清空",
)

add_heading(doc, "7 异常处理与测试结论", 1)
add_heading(doc, "7.1 异常输入验证", 2)
add_result(
    doc,
    "主菜单依次输入：abc、99、0",
    """请输入数字菜单选项。
无效选项，请重新输入。
系统已退出。""",
)
add_bullet(doc, "主菜单输入非数字内容时，清除输入流错误状态并继续显示菜单。")
add_bullet(doc, "年龄输入非整数或负数时，要求用户重新输入。")
add_bullet(doc, "天气查询、音乐播放和功能命令中心均能处理未收录内容。")
add_bullet(doc, "计算器能够处理除零、小数取模和非法算式。")
add_heading(doc, "7.2 测试结论", 2)
add_text(
    doc,
    "经过完整命令行回归测试，项目现有菜单功能均可正常访问和执行。系统能够正确处理正常输入和主要异常输入，"
    "各模块通过 SystemController 完成统一调度，满足课程设计功能演示与验收要求。",
)

add_heading(doc, "附录：项目主要文件结构", 1)
add_code(
    doc,
    """数字人课程设计/
├─ 1/       main.cpp、SystemController.cpp/.h
├─ 2/       Person.cpp/.h、DigitalHuman.cpp/.h
├─ 3.1/     ChatBot.cpp/.h
├─ 4.1/     CommandRecognizer.cpp/.h
├─ 5.1/     WeatherService、MusicPlayer、Calculator
├─ 6/       FileManager.cpp/.h
└─ CMakeLists.txt""",
)

doc.core_properties.title = "C++智能数字人助手执行结果与核心代码报告"
doc.core_properties.subject = "课程设计验收材料"
doc.core_properties.author = "课程设计小组"
doc.save(OUT)
print(OUT)
