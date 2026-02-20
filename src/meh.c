#include <stddef.h>
#include <stdio.h>

typedef struct {
    const char* buff;
    size_t len;
} String;

extern String storePath(const char* path);

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
int configDiscoverListTargets(String target, const char* ext, String* out, int outLen) {
    char pattern[MAX_PATH];
    snprintf(pattern, MAX_PATH, "%.*s*%s", target.len, target.buff, ext);

    WIN32_FIND_DATA data;
    HANDLE hFind = FindFirstFileA(pattern, &data);
    if (hFind == INVALID_HANDLE_VALUE) return 0;

    int i = 0;
    do {
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        if (i >= outLen) break;
        out[i++] = storePath(data.cFileName);
    } while (FindNextFileA(hFind, &data));

    FindClose(hFind);
    return i;
}

String getExecutableDir() {
    static char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, MAX_PATH);

    // chop off exe name
    char* lastBackslash = strrchr(path, '\\');
    if (lastBackslash) *lastBackslash = '\0';

    return storePath(path);
}
#else
#include <dirent.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>

int startsWith(const char* filename, String target) {
    return strncmp(filename, target.buff, target.len) == 0;
}

bool endsWith(const char* str, const char* suffix) {
    size_t len_str = strlen(str);
    size_t len_suf = strlen(suffix);
    if (len_suf > len_str) return false;
    return strcmp(str + len_str - len_suf, suffix) == 0;
}

int configDiscoverListTargets(String target, const char* ext, String* out, int outLen) {
    DIR* dir = opendir(".");
    if (!dir) return 0;

    int i = 0;
    struct dirent* entry;
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_type == DT_DIR) continue;
        if (i >= outLen) break;

        const char* name = entry->d_name;
        if (startsWith(name, target) && endsWith(name, ext)) {
            out[i++] = storePath(name);
        }
    }

    closedir(dir);
    return i;
}

String getExecutableDir() {
    static char path[PATH_MAX];
    ssize_t len = readlink("/proc/self/exe", path, sizeof(path)-1);
    if (len != -1) {
        path[len] = '\0';
        char* lastSlash = strrchr(path, '/');
        if (lastSlash) *lastSlash = '\0';
    }
    return storePath(path);
}
#endif