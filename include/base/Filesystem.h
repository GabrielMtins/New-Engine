#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include <stddef.h>

typedef struct FSFile FSFile;

void FS_SetDir(const char *dir);

FSFile * FS_OpenFile(const char *filename);

void FS_CloseFile(FSFile *file);

size_t FSFile_Read(FSFile *file, void *ptr, size_t size, size_t nmemb);

void * FSFile_Dump(FSFile *file, size_t *size);

#endif
