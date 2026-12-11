#define WIN32_LEAN_AND_MEAN // exclude unnecessary Windows header declarations

#include <windows.h> // windows API
#include <wchar.h>

#include "common.h"

static int detect_optional_file( // static makes this function private to this souce file only.
    const wchar_t *configDirectory,
    const wchar_t *key,
    const wchar_t *suffix,
    wchar_t *output, // before we passed the entire OptionalFiles structure, now all we need to do is pass one of the character arrays at a time.
    size_t outputSize
) {
    wchar_t filePath[MAX_PATH];

    int result = swprintf(filePath, MAX_PATH, L"%ls\\%ls%ls", configDirectory, key, suffix); // swprintf takes the destination that it should write to, the size of it in wide characters (plus null terminator), a format (in this case %ls the format specifier) with how the path should be constructed, and then the config directory and key after in the order the format specifiers show up in the format argument. no asterisk because since they're already defined as a pointer, passing the pointer itself will grab the address of the first character, and thus the entire string up until a null terminator will be read by the function.

    if (result < 0 || result >= MAX_PATH) {
        return 1;
    }

    DWORD attributes = GetFileAttributesW(filePath);

    if (attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY)) { //here we're checking that the attributes has a VALID file attribute and we're checking that the attribute is NOT a directory, because the file attributes can be a directory itself. so, we use a bitwise opteration to check "are you a file directory? yes? then, NOT and it returns false"

        if ((size_t)result >= outputSize) { //check if the result (in a size_t) is bigger or equal to the output size. >= to account for the null terminator.
            return 1;
        }

        wcscpy(output, filePath);
    } else if (attributes == INVALID_FILE_ATTRIBUTES) { //check for other errors

        DWORD error = GetLastError();

        if (error == ERROR_FILE_NOT_FOUND) { //simply if the file was not found, they're optional, so its okay.
            return 0;
        }

        if (error == ERROR_PATH_NOT_FOUND) { //error path, throw an error box, the path wasnt done right.
            // MessageBoxW(NULL, L"Path not found.", L"Error", MB_OK);
            return 2;
        }

        if (error == ERROR_ACCESS_DENIED) { //error access, no permissions.
            // MessageBoxW(NULL, L"Access Denied.", L"Error", MB_OK);
            return 3;
        }

        return 4; //any other error
    }

    return 0;
}

int file_detection(
    const wchar_t *configDirectory,
    const wchar_t *key,
    OptionalFiles *output
) {

    if (configDirectory == NULL || key == NULL || output == NULL) {
        return 5;
    }

    output->startBat[0] = L'\0'; // here, we initialize the output array with an null terminator in the first index of the array. This makes the array return an empty string. we do this by taking the pointer to the OptionalFiles structure, and then use an arrow to access the startBat wide-caracter array defined in common.h. Then, we choose the first character in the array with [0] and then use a wide character null terminator.
    // this is so when we return back to the create process, if no optional file was found, it'll just read L"" from the structure pointed to by the output, but if there was an optional file, it'll read the path to the file.
    output->stopBat[0] = L'\0';
    output->varFile[0] = L'\0';



    int result = detect_optional_file(configDirectory, key, L".start.bat", output->startBat, ARRAYSIZE(output->startBat)); //use int to define it as an integer

    if (result != 0) {
        return result;
    }

    result = detect_optional_file(configDirectory, key, L".stop.bat", output->stopBat, ARRAYSIZE(output->stopBat)); //dont need int because the variable has already been declared.

    if (result != 0) {
        return result;
    }

    result = detect_optional_file(configDirectory, key, L".var", output->varFile, ARRAYSIZE(output->varFile));

    if (result != 0) {
        return result;
    }

    return 0;
    
}