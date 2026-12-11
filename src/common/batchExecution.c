#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <wchar.h>

#include "common.h"

int batch_execution(const wchar_t *path) {

    if (path == NULL) { // check null first cause if null, checking for index 0 would crash
        return 1;
    }

    if (path[0] == L'\0') { //check if the path has an empty string (no optional file) if so, index 0 of the path array would be a null terminator
        return 0;
    }

    wchar_t commandLine[32768];

    int result = swprintf(commandLine, ARRAYSIZE(commandLine), L"cmd.exe /d /s /c \"\"%ls\"\"", path);

    if (result < 0 || (size_t)result >= ARRAYSIZE(commandLine)) {
        return 2;
    }

    wchar_t cmdPath[MAX_PATH];

    UINT length = GetSystemDirectoryW(cmdPath, ARRAYSIZE(cmdPath));

    if (length == 0 || length >= ARRAYSIZE(cmdPath)) {
        return 3;
    }

    if (wcscat_s(cmdPath, ARRAYSIZE(cmdPath), L"\\cmd.exe") != 0) {
        return 4;
    }

    STARTUPINFOW si = {0};
    PROCESS_INFORMATION pi = {0};
    si.cb = sizeof(si);

    if (!CreateProcessW(
        cmdPath, // full path of the executable
        commandLine, // writable command line string
        NULL, // default process security, not using
        NULL, // default thread security, not using
        FALSE, // dont inherit handles
        CREATE_NO_WINDOW, // no special creation flags
        NULL, // inherit parent's environment
        NULL, // inherit parent's working directory
        &si, // memory address of the startup settings
        &pi // memory address for process information.
    )) {
        return 5;
    }

    DWORD waitResult = WaitForSingleObject(pi.hProcess, INFINITE); // here we'll wait for the batch file to finish executing

    DWORD exitCode = 0; // and we'll then store the batch process's exit code

    BOOL exitResult = FALSE;

    if (waitResult == WAIT_OBJECT_0) { // hee we retrieve the exit code only if the process finished.
        exitResult = GetExitCodeProcess(pi.hProcess, &exitCode);
    }

    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);

    if (waitResult != WAIT_OBJECT_0) {
        return 6;
    }

    if (!exitResult) {
        return 7;
    }

    if (exitCode != 0) {
        return 8;
    }

    return 0;
}