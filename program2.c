#include "commands.h"
#include <wchar.h>

static int change_library(Library *lib)
{
    int next = lib->number == 1 ? 2 : 1;
    const wchar_t *file = next == 1 ? L"first.dll" : L"second.dll";
    wchar_t path[MAX_PATH];
    DWORD size = GetModuleFileNameW(NULL, path, MAX_PATH);
    if (!size || size >= MAX_PATH) {
        fprintf(stderr, "Cannot get program path\n");
        return 0;
    }
    wchar_t *name = wcsrchr(path, L'\\');
    if (!name || (name + 1 - path) + wcslen(file) >= MAX_PATH) {
        fprintf(stderr, "Invalid DLL path\n");
        return 0;
    }
    wcscpy_s(name + 1, MAX_PATH - (name + 1 - path), file);

    HMODULE module = LoadLibraryW(path);
    if (!module) {
        fprintf(stderr, "LoadLibraryW failed: %lu\n", GetLastError());
        return 0;
    }
    FARPROC f = GetProcAddress(module, "SinIntegral");
    FARPROC g = GetProcAddress(module, "translation");
    if (!f || !g) {
        fprintf(stderr, "Required function missing\n");
        FreeLibrary(module);
        return 0;
    }

    Library replacement = {NULL, NULL, module, next};
    memcpy(&replacement.integral, &f, sizeof(f));
    memcpy(&replacement.translate, &g, sizeof(g));
    if (lib->module && !FreeLibrary(lib->module)) {
        fprintf(stderr, "FreeLibrary failed: %lu\n", GetLastError());
        FreeLibrary(module);
        return 0;
    }
    *lib = replacement;
    return 1;
}

int main(void)
{
    Library lib = {0};
    if (!change_library(&lib))
        return 1;
    int result = run(&lib, change_library);
    if (!FreeLibrary(lib.module)) {
        fprintf(stderr, "FreeLibrary failed: %lu\n", GetLastError());
        return 1;
    }
    return result;
}
