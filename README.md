# ⚡ FASM Modern SDK

> 🌐 **Language / Язык:** **English** | [🇷🇺 Русский (Russian Documentation)](README_RU.md)

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/Platforms-Windows%20%7C%20Linux%20%7C%20macOS-informational.svg)](https://github.com/eminsk/fasm-modern-sdk)
[![FASM Core](https://img.shields.io/badge/FASM%20Core-v1.73.36%20%2B%20FASM%202%20(fasmg)-orange.svg)](https://flatassembler.net/)
[![Pure x86--64](https://img.shields.io/badge/Binary%20Size-~3KB%20--%20189KB%20(No%20CRT)-emerald.svg)](https://github.com/eminsk/fasm-modern-sdk)
[![FASM Forum](https://img.shields.io/badge/FASM%20Board-Official%20Topic-blue.svg)](https://board.flatassembler.net/topic.php?t=24431)
[![Companion Compiler](https://img.shields.io/badge/Companion%20Compiler-PyFASM64-green.svg)](https://github.com/eminsk/pyfasm)
[![Developer Portal](https://img.shields.io/badge/Developer%20Portal-eminsk.github.io-00F0FF?logo=google-chrome&logoColor=black)](https://eminsk.github.io/)

**FASM Modern SDK** is a next-generation modular platform and extended standard library for **Flat Assembler (FASM)** targeting Windows, Linux, and macOS. It elevates FASM into an industrial tool for engineering high-performance native desktop applications with hardware-accelerated **Fluent Dark UI**, native HTTPS/TLS networking, zero-allocation SIMD JSON parsing, and native companion integration with [PyFASM64](https://github.com/eminsk/pyfasm).

---

## 🌟 Key Features

1. **⚡ Self-Compiling Core Engine**:
   - Bundles both **FASM 1.73.36** and **FASM 2 (fasmg)**.
   - Compiles its entire toolchain in **0.1 seconds** with zero external dependencies and zero C/C++ compilers required.
   - Cross-platform source tree: `win32`, `linux/x64`, `libc` (macOS), and `dos`.

2. **🎨 Fluent Dark UI Engine (`include/ui_fluent.inc`)**:
   - Hardware-level Windows 10/11 Dark Mode (`DwmSetWindowAttribute`).
   - Anti-aliased rounded buttons (`BS_OWNERDRAW` + GDI `RoundRect`) with animated Hover and Active states.
   - Segmented **Pill Tabs** with real-time section highlight.
   - Modern list cards with answer badges (`[✓ 1 ans]`), view counters (`1.1k views`), reputation scores, and tag chips.
   - Syntax-colored code snippet blocks with language headers and clipboard copy actions.

3. **🌐 Native HTTPS/TLS Networking Stack (`include/net_https.inc`)**:
   - Direct WinINet HTTP/HTTPS integration (`HttpsGet`, `HttpGetEx`) with TLS 1.2/1.3, timeouts, status code inspection (`HttpQueryInfoA`), and `INTERNET_OPTION_HTTP_DECODING`.
   - Automatic fallback `gzip` decompression (`HttpMaybeGunzip` via `zlib_fast.inc`) when raw `0x1F 0x8B` bytes are returned.
   - Zero-dependency REST API client for GitHub, Stack Overflow, Telegram, and microservices.

4. **⚡ Zero-Allocation Depth-Aware JSON Parser (`include/json_fast.inc`)**:
   - Depth-aware and string-escape-aware key lookup (`JsonFindKey`, `JsonGetStr`, `JsonGetInt`, `JsonGetBool`), array iteration (`JsonArrayFirst`, `JsonArrayNext`), `JsonFindItemEnd`, and `JsonCopyStrVal` with zero heap allocations.
   - Full `\uXXXX` and UTF-16 surrogate pair decoding to UTF-8.

5. **📦 Native High-Level Data Structures (`include/data_structures.inc`)**:
   - **Hash Table (Dictionary)**: 64-bit FNV-1a hash algorithm with $O(1)$ lookup, insertion, and deletion.
   - **Dynamic Vector (List)**: Fast `append`, `pop`, and `len` primitives.
   - **Vectorized String Operations**: `lower`, `upper`, `strip`, `startswith`, `endswith`, `contains`, and `concat`.

6. **🐍 Native Compiler Backend for PyFASM64**:
   - Seamlessly serves as the pre-configured backend for [PyFASM64](https://github.com/eminsk/pyfasm), translating Python AST directly into optimized FASM assembly with zero virtual machine overhead.

---

## 📁 Repository Structure

```text
fasm-modern-sdk/
├── bin/                          # Pre-built cross-platform compiler toolchain
│   ├── fasm.exe                  # Windows x86-64 executable (118 KB)
│   ├── fasm.linux                # Linux x86_64 ELF binary
│   ├── fasm.darwin               # macOS x86_64 Mach-O binary
│   ├── fasmg.exe                 # FASM 2 (fasmg engine for Windows)
│   └── fasmg.x64                 # FASM 2 for Linux
├── include/                      # Modern FASM SDK Extended Standard Library
│   ├── ui_fluent.inc             # Fluent Dark UI engine (controls, tabs, cards)
│   ├── net_https.inc             # Native HTTPS/TLS network client
│   ├── json_fast.inc             # Zero-allocation SIMD JSON parser
│   ├── syntax_color.inc          # Realtime syntax highlighter (Python, C++, Rust, JS)
│   ├── data_structures.inc       # Dictionary (FNV-1a), Vector, and String procedures
│   ├── zlib_fast.inc             # Pure x86-64 CRC-32, Adler-32, RFC 1950/1951/1952 inflate
│   ├── zip_ooxml.inc             # Zero-CRT in-memory ZIP reader / entry extractor
│   ├── xml_fast.inc              # XML entity decoder, attribute parser, DOCX/OOXML text extractor
│   ├── xlsx_ooxml.inc            # Pure x86-64 OOXML spreadsheet (.xlsx) parser
│   ├── numpy_fast.inc            # SSE2 float64 vector/matrix primitives
│   ├── pygame_win64.inc          # Win32/GDI32/WINMM 2D graphics/audio engine
│   ├── core/                     # Official Win64 headers (win64a.inc, equates, structs)
│   └── fasmg/                    # FASM 2 headers and CALM macros
├── src/                          # FASM self-compiling source tree
│   ├── fasm1/                    # FASM 1.73.36 sources (WIN32, LINUX/X64, LIBC)
│   └── fasmg/                    # FASM 2 CALM core engine sources
├── examples/
│   ├── StackOverflowSearchPro/   # Reference desktop application (~202 KB, pure FASM + SDK)
│   ├── DocxViewerPro/            # Native Word 365 / DOCX & OOXML viewer (~272 KB GUI + 2.5 KB DLL)
│   ├── XlsxViewerPro/            # Native Excel / XLSX viewer & SIMD math suite (~751 KB GUI + 2.5 KB DLL)
│   └── MinimalFluentApp/         # Ultra-lightweight template application (~3 KB)
├── .github/workflows/
│   └── release.yml               # CI/CD automated build and cross-platform release pipeline
├── build.bat                     # Automated Windows build script
├── build.sh                      # Automated Linux / macOS build script
├── README_RU.md                  # Документация на русском языке (Russian)
└── README.md                     # English Documentation
```

---

## 🚀 Quick Start

### 1. Build and verify the entire SDK toolchain (Windows):
```cmd
build.bat
```

### 2. Build the Reference Application (Stack Overflow Search Pro):
```cmd
cd examples\StackOverflowSearchPro
build.bat
```
This produces a fully self-contained **189 KB** native standalone binary `StackOverflowSearch.exe` with zero runtime dependencies (no Python, no .NET, no MSVC redistributable required).

---

## 💬 Community & Ecosystem

- **Official Flat Assembler Forum:** [PyFASM64 & FASM Modern SDK Announcement](https://board.flatassembler.net/topic.php?t=24431)
- **Companion Compiler:** [PyFASM64 on GitHub](https://github.com/eminsk/pyfasm) | [PyPI Package](https://pypi.org/project/pyfasm64/)
- **Developer Portal:** [eminsk.github.io](https://eminsk.github.io/)

---

## 📜 License

This project is licensed under the **MIT License**. The underlying FASM core is created by Tomasz Grysztar and distributed under the Flat Assembler BSD-style license.
