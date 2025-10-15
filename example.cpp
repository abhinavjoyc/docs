#include <windows.h>
#include <iostream>
#include <string>

using Py_InitializeFunc = void(*)();
using Py_FinalizeFunc = void(*)();
using PyRun_SimpleStringFunc = int(*)(const char*);

int main() {
    // Detect build configuration at compile time
#ifdef _DEBUG
    const char* buildConfig = "Debug";
    const char* dllName = "python314t_d.dll";
#else
    const char* buildConfig = "Release";
    const char* dllName = "python314t.dll";
#endif

#ifdef _WIN64
    const char* platform = "x64";
#else
    const char* platform = "x86";
#endif

    std::cout << "===========================================\n";
    std::cout << "Build Configuration: " << platform << " " << buildConfig << " Free-Threaded\n";
    std::cout << "===========================================\n\n";

    // Get exe directory
    char exePath[MAX_PATH];
    GetModuleFileNameA(NULL, exePath, MAX_PATH);
    std::string exeDir(exePath);
    size_t pos = exeDir.find_last_of("\\/");
    if (pos != std::string::npos) {
        exeDir = exeDir.substr(0, pos);
    }

    // Build the folder name based on configuration
    std::string buildFolder = std::string(platform) + "_" + buildConfig + "_FreeThreaded";

    // Python home points directly to the build folder (no pythonbuild wrapper)
    std::string pythonHome = exeDir + "\\" + buildFolder;

    std::cout << "Python Build Folder: " << buildFolder << "\n";
    std::cout << "Python Home: " << pythonHome << "\n";

    // Set PYTHONHOME
    _putenv_s("PYTHONHOME", pythonHome.c_str());

    // Load Python DLL from the build folder
    std::string dllPath = pythonHome + "\\" + dllName;
    std::cout << "Loading DLL: " << dllPath << "\n";

    HMODULE pyDll = LoadLibraryA(dllPath.c_str());

    if (!pyDll) {
        DWORD error = GetLastError();
        std::cerr << "\n[ERROR] Failed to load Python DLL from: " << dllPath << "\n";
        std::cerr << "Error code: " << error << "\n";
        std::cerr << "\nExpected folder structure:\n";
        std::cerr << "  YourApp.exe\n";
        std::cerr << "  " << buildFolder << "\\\n";
        std::cerr << "    +-- " << dllName << "\n";
        std::cerr << "    +-- Lib\\\n";
        std::cerr << "    +-- *.pyd\n";
        return -1;
    }

    std::cout << "[OK] Successfully loaded Python DLL\n\n";

    // Get function pointers
    auto Py_Initialize = (Py_InitializeFunc)GetProcAddress(pyDll, "Py_Initialize");
    auto Py_Finalize = (Py_FinalizeFunc)GetProcAddress(pyDll, "Py_Finalize");
    auto PyRun_SimpleString = (PyRun_SimpleStringFunc)GetProcAddress(pyDll, "PyRun_SimpleString");

    if (!Py_Initialize || !Py_Finalize || !PyRun_SimpleString) {
        std::cerr << "[ERROR] Failed to get Python function addresses!\n";
        if (!Py_Initialize) std::cerr << "  - Py_Initialize not found\n";
        if (!Py_Finalize) std::cerr << "  - Py_Finalize not found\n";
        if (!PyRun_SimpleString) std::cerr << "  - PyRun_SimpleString not found\n";
        FreeLibrary(pyDll);
        return -1;
    }

    std::cout << "[OK] Function pointers obtained\n";

    // Initialize Python
    std::cout << "[INIT] Initializing Python...\n\n";
    Py_Initialize();

    const char* python_code = R"py(
print("Hi from free threaded embedded python")
)py";

    // Run Python code
    std::cout << "Executing Python code...\n";
    std::cout << "===========================================\n\n";

    int result = PyRun_SimpleString(python_code);
    if (result != 0) {
        std::cerr << "\n[ERROR] Python code execution failed!\n";
    }

    // Cleanup
    std::cout << "\n===========================================\n";
    std::cout << "[CLEANUP] Finalizing Python...\n";
    Py_Finalize();
    FreeLibrary(pyDll);

    std::cout << "[DONE] Program completed successfully!\n";
    return 0;
}
