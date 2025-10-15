========================================
Python 3.14 Free-Threaded Build Package
========================================

This package contains Python 3.14 free-threaded (no-GIL) builds
for embedding in C/C++ applications.

========================================
PACKAGE CONTENTS
========================================

Include\           - C/C++ header files (Python.h, etc.)
PC\                - Windows-specific configuration files

x64_Debug_FreeThreaded\    - 64-bit Debug build
  python314t_d.dll         - Python runtime DLL
  python314t_d.lib         - Import library
  python3.14t_d.exe        - Python interpreter
  Lib\                     - Standard library

sample_embed.cpp   - Sample C++ embedding code
README.txt         - This file

========================================
VISUAL STUDIO CONFIGURATION
========================================

1. C/C++ > General > Additional Include Directories:
   D:\Abhinav\first4\pythonbuild\Include
   D:\Abhinav\first4\pythonbuild\PC

2. Linker > General > Additional Library Directories:
   D:\Abhinav\first4\pythonbuild\x64_Debug_FreeThreaded    [Debug x64]
   D:\Abhinav\first4\pythonbuild\x64_Release_FreeThreaded  [Release x64]
   D:\Abhinav\first4\pythonbuild\x86_Debug_FreeThreaded    [Debug x86]
   D:\Abhinav\first4\pythonbuild\x86_Release_FreeThreaded  [Release x86]

3. Linker > Input > Additional Dependencies:
   python314t_d.lib  [Debug builds]
   python314t.lib    [Release builds]

========================================
DEPLOYMENT STRUCTURE
========================================

Copy the appropriate build folder next to your .exe

YourProject\
 +-- x64\
     +-- Debug\
     |   +-- YourApp.exe
     |   +-- x64_Debug_FreeThreaded\
     |       +-- python314t_d.dll
     |       +-- Lib\
     |       +-- *.pyd
     +-- Release\
         +-- YourApp.exe
         +-- x64_Release_FreeThreaded\
             +-- python314t.dll
             +-- Lib\
             +-- *.pyd

========================================
USING THE SAMPLE CODE
========================================

1. Copy sample_embed.cpp to your Visual Studio project
2. Configure include and library paths as above
3. Build your project
4. Copy the appropriate build folder to your output directory
5. Run your application

The sample code automatically:
 - Detects Debug/Release configuration
 - Detects x86/x64 platform
 - Loads the correct DLL
 - Sets PYTHONHOME
 - Initializes Python
 - Runs test code

========================================
RUNNING PYTHON STANDALONE
========================================

Each build folder can run Python directly:

  cd x64_Release_FreeThreaded
  run_python.bat your_script.py

Or:
  cd x64_Release_FreeThreaded
  python3.14t.exe your_script.py

========================================
FREE-THREADED PYTHON INFO
========================================

Free-threaded Python (PEP 703) removes the Global
Interpreter Lock (GIL), enabling true multi-core
parallelism with Python threads.

The 't' suffix in filenames indicates free-threaded:
 - python314t.dll     (free-threaded)
 - python314.dll      (regular with GIL)

To check if running free-threaded:
  import sys
  print(sys._is_gil_enabled())  # False for free-threaded

========================================
TROUBLESHOOTING
========================================

DLL Not Found:
 - Ensure build folder is in same directory as .exe
 - Check folder name matches configuration
 - Verify all DLLs are present

Import Errors:
 - Ensure Lib\ folder is present
 - Set PYTHONHOME correctly
 - Check .pyd extension modules are present

Linker Errors:
 - Verify Additional Include Directories are set
 - Check Additional Library Directories path
 - Confirm correct .lib file in dependencies

Path Issues:
 - Use absolute paths in Visual Studio configuration
 - Check that paths resolve correctly
 - Verify build configuration matches (Debug/Release, x86/x64)

Runtime Errors:
 - Check that PYTHONHOME is set correctly
 - Verify python314t.dll or python314t_d.dll is present
 - Ensure Lib folder contains standard library modules
 - Check Windows Event Viewer for detailed error messages

========================================
SUPPORT
========================================

CPython Documentation:
  https://docs.python.org/3.14/

Free-Threading Guide:
  https://docs.python.org/3.14/howto/free-threading-python.html

Embedding Python in C/C++:
  https://docs.python.org/3.14/extending/embedding.html

CPython GitHub Repository:
  https://github.com/python/cpython

Report Issues:
  https://github.com/python/cpython/issues

========================================
Generated: 15-Oct-25 14:35:58.45
Build Location: D:\Abhinav\first4\pythonbuild
========================================
