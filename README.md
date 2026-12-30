# process-dumper

> Command-line tool (Windows) to dump the memory of a process's modules and set a software breakpoint at a given offset.

<p align="left">
  <img src="https://img.shields.io/badge/platform-Windows-0078D6?logo=windows&logoColor=white" alt="Windows">
  <img src="https://img.shields.io/badge/language-C17-00599C?logo=c&logoColor=white" alt="C17">
  <img src="https://img.shields.io/badge/build-CMake-064F8C?logo=cmake&logoColor=white" alt="CMake">
</p>

---

## Project structure

```
process-dumper/
├─ main.c
├─ CMakeLists.txt
├─ assets/
└─ utils/
   ├─ args/
   ├─ proc/
   ├─ dump/
   └─ thread/
```

---

## Build

### Requirements

- Windows 10/11
- [CMake](https://cmake.org/) >= 3.20

### Build

```bash
cmake -S . -B build
cmake --build build --config Debug
```

---

## Usage

```
process-dumper.exe [process name] [--skip_exe] [--skip_dll] [--offset] [--add-break <offset>]
```

| Option              | Description                                                        |
| ------------------- | ----------------------------------------------------------------- |
| `[process name]`    | Target process name (e.g. `explorer.exe`).                        |
| `--skip_exe`        | Do not dump the main `.exe` module.                               |
| `--skip_dll`        | Do not dump `.dll` modules.                                       |
| `--offset`          | Save the module map (name, base, size).                           |
| `--add-break <off>` | Set a software breakpoint at the given offset of the main module. |

---

## Example: recovering an encrypted string in memory

Some programs do not store their strings in clear text: they are **encrypted in the binary's data** and only decrypted at runtime. As a result, they never appear in clear text in the file on disk.

By analyzing the target in a disassembler, we identify the decryption routine — here a simple XOR applied byte by byte using a key:

<p align="center">
  <img src="assets/ghidra-xor.png" width="45%" alt="Decryption routine (XOR) seen in the disassembler">
</p>

We then set a breakpoint **right after** this routine, at the moment the string has just been decrypted in memory, and dump the process:

```
process-dumper.exe crackme_str.exe --add-break 0x12a9
```

<p align="center">
  <img src="assets/hxd-dump.png" width="45%" alt="Decrypted string recovered from the dump">
</p>

Browsing the dump at offset `0x22b70` — the address of the buffer filled by the routine — we recover the **decrypted string** in clear text.

---

## Disclaimer

This project is developed **for educational purposes only**, to study how Windows processes work internally and to learn about reverse engineering. Use it only on programs and systems that you own or are explicitly authorized to analyze. The author accepts no responsibility for any misuse.
