#ifndef ILCDIR_H
#define ILCDIR_H

#include "ilcTypes.h"
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define SHOW_HIDDEN 1
#define DONT_SHOW_HIDDEN 0

typedef struct {
    DIR *dir;
    char *path;
    char *name;
} dirInfo_t;

typedef struct {
    char **itemPaths;
    size_t numItems;
} pathsList_t;

u8 dirExists(const char *path);
dirInfo_t dirOpen(const char *path);
void dirDelete(const char *path);
pathsList_t dirList(const char *path, u8 showHidden);
char *dirGetCurrent();
u8 dirCreate(const char *path);
void freePathsList(pathsList_t *list);
pathsList_t dirListRecursive(const char *path, u8 showHidden);

#ifdef ILCDIR_IMPLEMENTATION

static u8 dirIsFile(const char *path) {
    struct stat st;
    if (stat(path, &st) != 0)
        return 0;
    return S_ISREG(st.st_mode) ? 1 : 0;
}

static char *pathAppend(const char *dest, const char *src) {
    size_t len = strlen(dest) + 1 + strlen(src) + 1;
    char *result = (char *)malloc(len);
    snprintf(result, len, "%s/%s", dest, src);
    return result;
}

u8 dirExists(const char *path) {
    DIR *dir = opendir(path);
    if (dir != NULL) {
        closedir(dir);
        return 1;
    }
    return 0;
}

dirInfo_t dirOpen(const char *path) {
    dirInfo_t dir;
    dir.dir = opendir((char *)path);
    if (dir.dir == NULL) {
        return dir;
    }

    dir.path = (char *)path;

    char *last_slash = strrchr((char *)path, '/');
    dir.name = last_slash ? strdup(last_slash + 1) : strdup(path);

    return dir;
}

u8 dirCreate(const char *path) { return mkdir(path, 0755) == 0 ? 1 : 0; }

void dirDelete(const char *path) { rmdir(path); }

pathsList_t dirList(const char *path, u8 showHidden) {

    struct dirent *entry;
    DIR *dp;
    pathsList_t files;
    files.itemPaths = NULL;
    files.numItems = 0;
    dp = opendir(path);
    if (dp == NULL) {
        perror("opendir");
        return (pathsList_t){
            .numItems = 0,
            .itemPaths = NULL,
        };
    }

    while ((entry = readdir(dp))) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;
        if (showHidden == DONT_SHOW_HIDDEN && entry->d_name[0] == '.')
            continue;
        char** Tp = (char **)realloc(
            files.itemPaths, (++files.numItems) * sizeof(char *));
        if(Tp != NULL)
          files.itemPaths = Tp;
        files.itemPaths[files.numItems - 1] =
            pathAppend(path, entry->d_name);
    }
    closedir(dp);

    return files;
}

void freePathsList(pathsList_t *list) {
    for (size_t i = 0; i < list->numItems; i++) {
        free(list->itemPaths[i]);
        list->itemPaths[i] = NULL;
    }
    free(list->itemPaths);
    list->itemPaths = NULL;
    list->numItems = 0;
}

char *dirGetCurrent() { return getcwd(NULL, 0); }

pathsList_t dirListRecursive(const char *path, u8 showHidden) { //rever lógica
  if(!dirExists(path)) return (pathsList_t){0}; 
    pathsList_t list = dirList(path, showHidden);
    size_t step = 0;
    while (step < list.numItems) {
        if (dirIsFile(list.itemPaths[step])) {
            step++;
            continue;
        }
        if (dirExists(list.itemPaths[step])) {
            pathsList_t temp = dirList(list.itemPaths[step], showHidden);
            size_t newTotal = list.numItems + temp.numItems;
            char ** Tp = (char **)realloc(list.itemPaths, sizeof(char *) * newTotal);
            if(Tp != NULL)
              list.itemPaths = Tp;
            for (size_t i = list.numItems, j = 0;
                 list.numItems < (i + temp.numItems); list.numItems++, j++) {
                list.itemPaths[list.numItems] = strdup(temp.itemPaths[j]);
            }
            freePathsList(&temp);
            step++;
            continue;
        }
    }
    return list;
}

#endif
#endif /* DIR_H */
