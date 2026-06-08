# CM1: Anti-Disassembly & Anti-Decompilation

## 🎯 Overview
CM1 is a 32-bit Windows C++ crackme engineered to demonstrate Anti-Disassembly and Anti-Decompilation techniques.

## 🔬 Concepts Tested
This binary implements several anti-analysis techniques commonly found in modern malware and obfuscated binaries:
* Control Flow Graph (CFG) Corruption
* Opaque Predicates & Instruction Overlapping
* Structured Exception Handling (SEH) Hijacking
* Hardware Exception Trapping (Divide-by-Zero)
* Return Pointer (`RET`) Abuse

## 📜 Rules of Engagement
* **Goal:** Find the correct flag that results in a success message.
* **Constraints:** Patching is permitted, but analyzing and understanding the dynamic execution flow is the intended solution path.
* **Environment:** Run only in a contained Windows virtual machine (Windows 10/11 x64 recommended). 

## 🔨 Compilation Instructions
If you wish to compile the binary from source, you must use the MSVC compiler with specific linker flags to prevent the compiler from optimizing away the dead-code traps and to allow the manual SEH manipulation.

```cmd
cl.exe /Od CM1_AntiDisassembly.cpp /link /SAFESEH:NO