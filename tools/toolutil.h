/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  tools\toolutil.h
 */

/*
    Shared helper: what more than one tool needs of files, paths, text and lists of strings.

    A tool that reports its errors as "NAME: message" with exit code 1 defines TOOL_NAME as "NAME" ahead of this
    include and gets die().
*/
#ifndef TOOLUTIL_H
#define TOOLUTIL_H
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#ifdef TOOL_NAME
static __declspec(noreturn) void die(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    fprintf(stderr, TOOL_NAME ": ");
    vfprintf(stderr, format, args);
    fprintf(stderr, "\n");
    va_end(args);
    exit(1);
}
#endif

/* ---------------------------------------------------------------------------------------- files and paths */

/* true if there is a file or a folder at path */
static int file_exists(const char* path)
{
    return GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES;
}

/* the last '\' or '/' of path, or NULL */
static const char* last_separator(const char* path)
{
    const char* last = NULL;
    for (; *path; path++)
    {
        if (*path == '\\' || *path == '/')
        {
            last = path;
        }
    }
    return last;
}

typedef enum
{
    FILE_LOADED,
    FILE_NOT_OPENED,
    FILE_NOT_READ                   /* opened, but no size, no memory or a short read */
} LOADRESULT;

/*
    Reads a whole file into a new buffer, with a zero byte after the last one. *data and *len are set only when the
    result is FILE_LOADED.
*/
static LOADRESULT load_file(const char* path, char** data, size_t* len)
{
    FILE* f = fopen(path, "rb");
    if (!f)
    {
        return FILE_NOT_OPENED;
    }
    long size = fseek(f, 0, SEEK_END) == 0 ? ftell(f) : -1;
    if (size < 0 || fseek(f, 0, SEEK_SET) != 0)
    {
        fclose(f);
        return FILE_NOT_READ;
    }
    char* buffer = (char*)malloc((size_t)size + 1);
    if (!buffer || fread(buffer, 1, (size_t)size, f) != (size_t)size)
    {
        free(buffer);
        fclose(f);
        return FILE_NOT_READ;
    }
    fclose(f);
    buffer[size] = 0;
    *data = buffer;
    *len = (size_t)size;
    return FILE_LOADED;
}

/* ---------------------------------------------------------------------------------------- text */

/*
    Takes the first line off a zero-terminated text, in place: puts a zero where the line ends and returns the line.
    *rest becomes what follows it, or NULL after the last line. A CR ahead of the line end stays in the line.
*/
static char* split_line(char** rest)
{
    char* line = *rest;
    char* newline = strchr(line, '\n');
    if (newline)
    {
        *newline++ = 0;
    }
    *rest = newline;
    return line;
}

/* ---------------------------------------------------------------------------------------- lists of strings */

/*
    A growing list of copies of strings. Start one with {0}. item[count] is NULL once anything has been added, so item
    can serve as an argument vector.
*/
typedef struct
{
    char** item;                    /* the copies */
    int count;                      /* how many there are */
    int capacity;                   /* the pointers that item has room for, the closing NULL included */
} STRLIST;

/* adds a copy of the first len characters of s; false when there is no memory for it */
static int strlist_add_part(STRLIST* list, const char* s, size_t len)
{
    if (list->count + 2 > list->capacity)
    {
        int capacity = list->capacity ? list->capacity * 2 : 256;
        char** item = (char**)realloc(list->item, (size_t)capacity * sizeof(char*));
        if (!item)
        {
            return 0;
        }
        list->item = item;
        list->capacity = capacity;
    }
    char* copy = (char*)malloc(len + 1);
    if (!copy)
    {
        return 0;
    }
    memcpy(copy, s, len);
    copy[len] = 0;
    list->item[list->count++] = copy;
    list->item[list->count] = NULL;
    return 1;
}

static int strlist_add(STRLIST* list, const char* s)
{
    return strlist_add_part(list, s, strlen(s));
}

#endif
