# Word Viewer Pro — 64-bit Assembly Acceleration & Native GUI Suite (x86-64 FASM)

High-performance hardware acceleration and standalone native desktop GUI suite for **Word Viewer Pro**, written in 64-bit Flat Assembler (**FASM x86-64**) with a crisp **Microsoft Word 365 Light Theme**.

Engineered to adhere strictly to the Microsoft Windows x64 ABI (`RCX`, `RDX`, `R8`, `R9`) with zero-copy `ctypes` integration for Python and a standalone ~40 KB native Win64 GUI executable (`docx_gui64.exe`).

---

## 📁 Module Components

### 1. Shared x86-64 Document Kernel & Acceleration DLL
- **[`docx_parse.inc`](docx_parse.inc)** — Shared x86-64 assembly parsing and analytics routines:
  - `DocxXmlToText(xml_ptr, xml_len, out_ptr, out_cap)` — Single-pass state-machine XML parser for `word/document.xml` that converts `<w:p>`, `<w:br/>`, `<w:tab/>`, `</w:tc>`, and `<w:t>` elements into clean formatted text while decoding `&amp;`, `&lt;`, `&gt;`, `&quot;`, and `&apos;` entities in registers.
  - `TextStats(text_ptr, text_len, out_stats)` — Single-pass UTF-8 aware document counter computing `[chars, chars_no_spaces, words, lines, paragraphs]` in a single register pass.
  - `Fnv1a64(data_ptr, data_len)` — 64-bit FNV-1a checksum (`0xCBF29CE484222325` offset basis, `0x100000001B3` prime) for fast document integrity verification and caching.
- **[`docx_text64.asm`](docx_text64.asm)** / **[`docx_text64.dll`](docx_text64.dll)** — 64-bit PE dynamic library (~2.5 KB) exporting `docx_xml_to_text`, `text_stats`, and `fnv1a64`.

### 2. Standalone 100% Native x64 Assembly Word 365 GUI Application
- **[`docx_gui64.asm`](docx_gui64.asm)** / **[`docx_gui64.exe`](docx_gui64.exe)** — Standalone native Windows x64 Word Processor & Document Viewer (~40 KB) featuring a modular architecture:
  - **[`const.inc`](const.inc)** — Win64 constants, RichEdit 5.0 (`CHARFORMAT2A`, `PARAFORMAT2`) definitions, and control IDs.
  - **[`data.inc`](data.inc)** — Word 365 Light Theme palette (`#F0F2F5` desk, `#FFFFFF` A4 page card, `#F8FAFC` ribbon, `#0284C7` Word Blue accents), strings, and built-in executive report document.
  - **[`menu.inc`](menu.inc)** — Full application menu bar (`File`, `Edit`, `View`, `Insert`, `Format`, `Review & Tools`, `Help`) and right-click context menu.
  - **[`ribbon.inc`](ribbon.inc)** — 7-Tab Word 365 Ribbon (`Home`, `Insert`, `Layout`, `References`, `Review`, `View`, `Help`), Quick Search bar, Font Family & Font Size selectors, Styles Gallery (`Normal`, `No Space`, `Heading 1`, `Heading 2`, `Heading 3`), owner-drawn buttons, and custom Horizontal Ruler (`ID_RULER_BAR`).
  - **[`editor.inc`](editor.inc)** — Centered A4 Paper Sheet canvas with drop shadow, RichEdit 5.0 (`MSFTEDIT.DLL`) typography engine (Bold, Italic, Underline, Strikethrough, Grow/Shrink Font, ChooseColor Font Color, Highlight Color cycling, Paragraph Alignment Left/Center/Right/Justify, Bullets, Indentation, Page Background themes Pure White / Warm Sepia / Soft Mint, and Zoom 50%–250%).
  - **[`file_io.inc`](file_io.inc)** — Native opening of `.docx` (automatic ZIP detection + `word/document.xml` extraction + `DocxXmlToText` assembly parsing), `.rtf`, `.txt`, and `.md` files, saving documents, and live 5-panel Status Bar updates.
  - **[`dialogs.inc`](dialogs.inc)** — Word Count & Readability Statistics dialog, 10,000-pass hardware-timed x64 Assembly Benchmark dialog, Quick Find in document, Date/Time insertion, Keyboard Shortcuts reference, and About dialog.
  - **[`import.inc`](import.inc)** & **[`rsrc.inc`](rsrc.inc)** — PE64 import table and embedded application icon (`app_icon.ico`).

### 3. Python Integration Bridge
- **[`asm_bridge.py`](asm_bridge.py)** & **[`__init__.py`](__init__.py)** — Zero-overhead `ctypes` wrapper with automatic fallback to pure Python and helper `launch_native_gui()` to launch `docx_gui64.exe`.

---

## ⚡ Build & Verification

```cmd
cd c:\proekts\docx_viewer\asm
build.bat
```
