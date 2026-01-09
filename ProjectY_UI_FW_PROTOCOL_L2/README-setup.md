Setup and build instructions for this workspace
---------------------------------------------

This project contains a single `main.c`. To build and run it from VS Code on Windows you need a C compiler.

Options (pick one):

1) Install MinGW-w64 (recommended)
   - Download the installer from: https://winlibs.com/ or use MSYS2 (https://www.msys2.org/).
   - Add the MinGW `bin` folder to your PATH (e.g., C:\msys64\mingw64\bin or C:\Program Files\mingw-w64\x86_64-...\mingw64\bin).
   - Verify in PowerShell: `gcc --version`.

2) Use Visual Studio / Build Tools
   - Install Visual Studio or "Build Tools for Visual Studio" and use the "Developer Command Prompt" (or run `vcvarsall.bat`).
   - In this environment `cl` will compile the project.

3) Use WSL
   - Install WSL and a Linux toolchain (`sudo apt install build-essential`) and build there.

How to build in VS Code

- The default build task is `build (gcc)` (invoked by "Run Build Task").
- If you prefer MSVC, run the `build (msvc)` task from the Command Palette after launching a Developer Command Prompt.
- Use `Tasks: Run Task` -> `clean` to remove `main.exe`.

Command-line quick test (after installing compiler):

PowerShell
```
gcc -g main.c -o main.exe
.\\main.exe
```

If you want, I can automate installing MSYS2/MinGW or create a PowerShell helper to detect and guide you. Tell me which option you prefer.
