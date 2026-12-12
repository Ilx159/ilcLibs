#ifndef ILCFILE_H
#define ILCFILE_H

#include "ilcTypes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define XDATA_TYPES                                                            \
    X(u8, uint8_t, 1)                                                          \
    X(u16, uint16_t, 2)                                                        \
    X(u32, uint32_t, 4)                                                        \
    X(u64, uint64_t, 8)                                                        \
    X(i8, int8_t, 1)                                                           \
    X(i16, int16_t, 2)                                                         \
    X(i32, int32_t, 4)                                                         \
    X(i64, int64_t, 8)                                                         \
    X(f32, float, 4)                                                           \
    X(f64, double, 8)                                                          \
    X(c, char, 1)

typedef struct {
    FILE *file;
    size_t size;
    char *path;
    char *name;
    char *ext;
} fileInfo_t;

fileInfo_t fileOpen(char *path, char *mode);
void fileClose(fileInfo_t *fileI);
#define X(name, type, num_bytes)                                               \
    type *name##FileRead(fileInfo_t *fileI);                                   \
    void name##FileWrite(fileInfo_t *fileI, const type *data, size_t lenght);
XDATA_TYPES
#undef X
u8 fileExists(const char *path);
void fileDelete(const char *path);
u8 fileRename(char *path, char *name);
void fileMove(const char *origin, const char *dest);
fileInfo_t fileCopy(fileInfo_t fileI, char *dest);

#ifdef ILCFILE_IMPLEMENTATION

fileInfo_t fileOpen(char *path, char *mode) {
    fileInfo_t fileI = {.path = path};

    fileI.file = fopen(path, mode);
    if (fileI.file == NULL) {
        return (fileInfo_t){0};
    }
    fseek(fileI.file, 0, SEEK_END);
    fileI.size = ftell(fileI.file);
    rewind(fileI.file);

    char *last_slash = strrchr(path, '/');
    char *filename = last_slash ? last_slash + 1 : path;
    char *dot = strrchr(filename, '.');

    if (dot) {
        size_t name_len = dot - filename;
        fileI.name = (char *)malloc(name_len + 1);
        strncpy(fileI.name, filename, name_len);
        fileI.name[name_len] = '\0';
        fileI.ext = strdup(dot + 1);
    } else {
        fileI.name = strdup(filename);
        fileI.ext = NULL;
    }
    return fileI;
}

void fileClose(fileInfo_t *fileI) {
    if (fileI->file) {
        fclose(fileI->file);
        fileI->file = NULL;
    }
    free(fileI->name);
    free(fileI->ext);
}

#define X(name, type, num_bytes)                                               \
    type *name##FileRead(fileInfo_t *fileI) {                                  \
        type *buffer = (type *)malloc(fileI->size);                            \
        if (buffer == NULL)                                                    \
            return 0;                                                \
        if (fread(buffer, num_bytes, fileI->size / num_bytes, fileI->file))    \
            return buffer;                                                     \
        else                                                                   \
            return 0;                                                \
    }                                                                          \
    void name##FileWrite(fileInfo_t *fileI, const type *data, size_t length) { \
        fwrite(data, num_bytes, length, fileI->file);                           \
    }
XDATA_TYPES
#undef X

void fileDelete(const char *path) { unlink(path); }

u8 fileRename(char *path, char *name) {
    char *tmp = strrchr(path, '/');
    if(tmp == NULL) return 0;
    size_t index = tmp - path;
    char *newPath = (char *)malloc(strlen(path) + 1);
    memcpy(newPath, path, strlen(path) + 1);
    newPath = (char *)realloc(newPath, index + strlen(name) + 2);
    memcpy(&newPath[index + 1], name, strlen(name));
    newPath[index + strlen(name) + 1] = 0;
    rename(path, newPath);
    free(newPath);
    return 1;
}

void fileMove(const char *origin, const char *dest) { rename(origin, dest); }

// you can rename the file here when coping!!!
fileInfo_t fileCopy(fileInfo_t fileI, char *dest) {
    char *new_path = (char *)malloc(strlen(dest) + 2);
    if(new_path == NULL) return (fileInfo_t){0};
    FILE *test_file = fopen(dest, "r");
    if (test_file !=
        NULL) { // if a file with the same name exist, now edits the name adding
                // a zero in the end, but in the future this will return an
                // fileInfo_t with NULL vars and with an ERROR signal.
        fclose(test_file);
        memcpy(new_path, dest, strlen(dest));
        new_path[strlen(dest)] = '0';
        new_path[strlen(dest) + 1] = 0;
    } else {
        free(new_path);
        new_path = strdup(dest);
    }

    fileInfo_t new_file = {.file = fopen(new_path, "wb")};
    new_file.ext = (fileI.ext != NULL) ? strdup(fileI.ext) : strdup("");
    new_file.path = new_path;
    new_file.name = strdup(fileI.name);
    new_file.size = fileI.size;
    // resolve with memcpy later
    rewind(fileI.file);
    u8 *tmp = u8FileRead(&fileI);
    u8FileWrite(&new_file, tmp, fileI.size);
    free(tmp);

    return new_file;
}

u8 fileExists(const char *path) {
    struct stat st;
    if (stat(path, &st) != 0)
        return 0;
    return S_ISREG(st.st_mode) ? 1 : 0;
}

#endif
#endif /* FILE_H */
