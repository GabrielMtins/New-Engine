#include "base/Filesystem.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define FOR_FSTYPE(DO) \
	DO(FSTYPE_STDFILE, STDFile_Open, STDFile_Close, STDFile_Read, STDFile_Dump)

#define EXPAND_AS_ENUM(type, ...) type,
typedef enum {
	FOR_FSTYPE(EXPAND_AS_ENUM)
} FSType;
#undef EXPAND_AS_ENUM

typedef struct FS {
	FSType type;

	char *dir;
} FS;

struct FSFile {
	union {
		FILE *std_file;
	};
};

static FS fs = {0};

#define EXPAND_AS_FUNCTION_DECLARION(type, open, close, read, dump) \
	static bool open(FSFile *file, const char *filename); \
	static void close(FSFile *file); \
	static size_t read(FSFile *file, void *ptr, size_t size, size_t nmemb); \
	static void * dump(FSFile *file, size_t *size);
FOR_FSTYPE(EXPAND_AS_FUNCTION_DECLARION)
#undef EXPAND_AS_FUNCTION_DECLARION

void FS_SetDir(const char *dir) {
	if(fs.dir) {
		free(fs.dir);
	}

	size_t len = strlen(dir) + 1;
	fs.dir = malloc(len);

	memcpy(fs.dir, dir, len);
}

FSFile * FS_OpenFile(const char *filename) {
	FSFile *file = malloc(sizeof(FSFile));
	bool success = false;

	switch(fs.type) {
		#define EXPAND_AS_CASE(type, open, ...) \
		case type: success = open(file, filename); break;
		FOR_FSTYPE(EXPAND_AS_CASE)
		#undef EXPAND_AS_CASE
	}

	if(!success) {
		free(file);
		file = NULL;
	}

	return file;
}

void FS_CloseFile(FSFile *file) {
	if(file == NULL) {
		return;
	}

	switch(fs.type) {
		#define EXPAND_AS_CASE(type, open, close, ...) \
		case type: close(file); break;
		FOR_FSTYPE(EXPAND_AS_CASE)
		#undef EXPAND_AS_CASE
	}
}

size_t FSFile_Read(FSFile *file, void *ptr, size_t size, size_t nmemb) {
	switch(fs.type) {
		#define EXPAND_AS_CASE(type, open, close, read, ...) \
		case type: read(file, ptr, size, nmemb); break;
		FOR_FSTYPE(EXPAND_AS_CASE)
		#undef EXPAND_AS_CASE
	}

	return 0;
}

void * FSFile_Dump(FSFile *file, size_t *size) {
	void *buffer = NULL;

	switch(fs.type) {
		#define EXPAND_AS_CASE(type, open, close, read, dump) \
		case type: buffer = dump(file, size); break;
		FOR_FSTYPE(EXPAND_AS_CASE)
		#undef EXPAND_AS_CASE
	}

	return buffer;
}

static bool STDFile_Open(FSFile *file, const char *filename) {
	file->std_file = fopen(filename, "rb");

	if(!file->std_file) {
		return false;
	}

	return true;
}

static void STDFile_Close(FSFile *file) {
	if(file->std_file) {
		fclose(file->std_file);
	}
}

static size_t STDFile_Read(FSFile *file, void *ptr, size_t size, size_t nmemb) {
	return fread(ptr, size, nmemb, file->std_file);
}

static void * STDFile_Dump(FSFile *file, size_t *size) {
	fseek(file->std_file, 0, SEEK_END);
	*size = ftell(file->std_file);
	fseek(file->std_file, 0, SEEK_SET);

	void *buffer = malloc(*size);

	fread(buffer, *size, 1, file->std_file);

	return buffer;
}
