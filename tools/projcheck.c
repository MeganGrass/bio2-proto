/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  tools\projcheck.c
 */

/*
    Checks the file lists of bio2-proto.vcxproj and bio2-proto.vcxproj.filters against the tree and against
    each other.

    Files that must be listed: everything under Bio2 (recursively); the .c, .h, .txt, .ini, .s and .inc files
    directly in tools (its subdirectories are not searched); in the project root makefile, makefile.link, the
    batch files and the .MD documents, except FUNCTION_MAP.MD, which does not belong in the project. The
    vcxproj may list other files too, as long as they exist.

    Reported, with exit code 1 if there is any of these:
      - an expected file on disk that the vcxproj does not list
      - a vcxproj entry whose file does not exist
      - an entry listed twice in the vcxproj
      - a vcxproj entry missing from the filters file, or a filters entry missing from the vcxproj
      - a <Filter> reference that no <Filter Include="..."> declares

    Names are compared case-insensitively. In the file paths of the two project files / and \ are treated alike.

    Exit code 2: a wrong command line, a project root that cannot be entered, a project file that cannot be read,
    or no memory.

    usage: projcheck [PROJECT_ROOT]      (default: the current directory)
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>
#include "toolutil.h"

#define PROJECT_FILE    "bio2-proto.vcxproj"
#define FILTERS_FILE    "bio2-proto.vcxproj.filters"

static int problems;

static void out_of_memory(void)
{
    fprintf(stderr, "projcheck: out of memory\n");
    exit(2);
}

static void list_add(STRLIST* list, const char* s)
{
    if (!strlist_add(list, s))
    {
        out_of_memory();
    }
}

/* adds the characters from begin up to end */
static void list_add_range(STRLIST* list, const char* begin, const char* end)
{
    if (!strlist_add_part(list, begin, (size_t)(end - begin)))
    {
        out_of_memory();
    }
}

static int list_has(const STRLIST* list, const char* s)
{
    for (int i = 0; i < list->count; i++)
    {
        if (_stricmp(list->item[i], s) == 0)
        {
            return 1;
        }
    }
    return 0;
}

static char* read_file(const char* path)
{
    char* text = NULL;
    size_t len;
    LOADRESULT result = load_file(path, &text, &len);
    if (result != FILE_LOADED)
    {
        fprintf(stderr, "projcheck: cannot %s %s\n", result == FILE_NOT_OPENED ? "open" : "read", path);
        exit(2);
    }
    return text;
}

/* ---------------------------------------------------------------------------------------- the project files */

/* turns every '/' into '\' */
static void normalize(char* s)
{
    for (; *s; s++)
    {
        if (*s == '/')
        {
            *s = '\\';
        }
    }
}

/* the name of the element that the text at p lies in */
static void element_of(const char* text, const char* p, char* name, size_t size)
{
    while (p > text && *p != '<')
    {
        p--;
    }
    size_t n = 0;
    for (p++; *p && !isspace((unsigned char)*p) && *p != '>' && n < size - 1; p++)
    {
        name[n++] = *p;
    }
    name[n] = 0;
}

/* every <Tag Include="path"> in a project or filters file, except ProjectConfiguration and Filter elements */
static void parse_items(const char* text, STRLIST* out)
{
    const char* p = text;
    while ((p = strstr(p, " Include=\"")) != NULL)
    {
        char element[64];
        element_of(text, p, element, sizeof element);
        p += strlen(" Include=\"");
        const char* end = strchr(p, '"');
        if (!end)
        {
            break;
        }
        if (strcmp(element, "ProjectConfiguration") != 0 && strcmp(element, "Filter") != 0)
        {
            list_add_range(out, p, end);
            normalize(out->item[out->count - 1]);
        }
        p = end;
    }
}

/* whatever stands between each open and the next close after it */
static void parse_between(const char* text, const char* open, const char* close, STRLIST* out)
{
    const char* p = text;
    while ((p = strstr(p, open)) != NULL)
    {
        p += strlen(open);
        const char* end = strstr(p, close);
        if (!end)
        {
            break;
        }
        list_add_range(out, p, end);
        p = end;
    }
}

/* ---------------------------------------------------------------------------------------- the tree */

/* true if the extension of name is one of exts, a list with commas */
static int has_ext(const char* name, const char* exts)
{
    const char* dot = strrchr(name, '.');
    if (!dot)
    {
        return 0;
    }
    dot++;
    while (*exts)
    {
        size_t n = strcspn(exts, ",");
        if (strlen(dot) == n && _strnicmp(dot, exts, n) == 0)
        {
            return 1;
        }
        exts += n;
        if (*exts == ',')
        {
            exts++;
        }
    }
    return 0;
}

/* dir is relative to the root, without trailing slash; recurse adds subdirectories, exts filters files (NULL = all) */
static void scan(const char* dir, int recurse, const char* exts, STRLIST* out)
{
    char pattern[MAX_PATH];
    WIN32_FIND_DATAA found;
    snprintf(pattern, sizeof pattern, "%s\\*", dir);
    HANDLE h = FindFirstFileA(pattern, &found);
    if (h == INVALID_HANDLE_VALUE)
    {
        return;
    }
    do
    {
        char path[MAX_PATH];
        if (strcmp(found.cFileName, ".") == 0 || strcmp(found.cFileName, "..") == 0)
        {
            continue;
        }
        snprintf(path, sizeof path, "%s\\%s", dir, found.cFileName);
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            if (recurse)
            {
                scan(path, 1, exts, out);
            }
        }
        else if (!exts || has_ext(found.cFileName, exts))
        {
            list_add(out, path);
        }
    } while (FindNextFileA(h, &found));
    FindClose(h);
}

/* the batch files and documents of the root, by their bare names, and the two makefiles */
static void add_root_files(STRLIST* out)
{
    STRLIST scanned = {0};
    scan(".", 0, "bat,md", &scanned);
    for (int i = 0; i < scanned.count; i++)
    {
        const char* name = scanned.item[i] + strlen(".\\");
        if (_stricmp(name, "FUNCTION_MAP.MD") != 0)
        {
            list_add(out, name);
        }
    }
    list_add(out, "makefile");
    list_add(out, "makefile.link");
}

/* the files that the project is to list */
static void find_files(STRLIST* out)
{
    scan("Bio2", 1, NULL, out);
    scan("tools", 0, "c,h,txt,ini,s,inc", out);
    add_root_files(out);
}

/* ---------------------------------------------------------------------------------------- the checks */

static void report(const char* what, const char* path)
{
    printf("projcheck: %s: %s\n", what, path);
    problems++;
}

static void check_unlisted(const STRLIST* on_disk, const STRLIST* in_project)
{
    for (int i = 0; i < on_disk->count; i++)
    {
        if (!list_has(in_project, on_disk->item[i]))
        {
            report("on disk but not in " PROJECT_FILE, on_disk->item[i]);
        }
    }
}

static int listed_before(const STRLIST* list, int index)
{
    for (int i = 0; i < index; i++)
    {
        if (_stricmp(list->item[index], list->item[i]) == 0)
        {
            return 1;
        }
    }
    return 0;
}

static void check_project_entries(const STRLIST* in_project, const STRLIST* in_filters)
{
    for (int i = 0; i < in_project->count; i++)
    {
        const char* entry = in_project->item[i];
        if (!file_exists(entry))
        {
            report("in " PROJECT_FILE " but not on disk", entry);
        }
        if (listed_before(in_project, i))
        {
            report("listed twice in " PROJECT_FILE, entry);
        }
        if (!list_has(in_filters, entry))
        {
            report("in " PROJECT_FILE " but not in " FILTERS_FILE, entry);
        }
    }
}

/* in_filters and in_project hold file paths; used and declared hold the names of filters */
static void check_filters(const STRLIST* in_filters, const STRLIST* in_project, const STRLIST* used,
    const STRLIST* declared)
{
    for (int i = 0; i < in_filters->count; i++)
    {
        if (!list_has(in_project, in_filters->item[i]))
        {
            report("in " FILTERS_FILE " but not in " PROJECT_FILE, in_filters->item[i]);
        }
    }
    for (int i = 0; i < used->count; i++)
    {
        if (!list_has(declared, used->item[i]))
        {
            report("filter used but never declared", used->item[i]);
        }
    }
}

int main(int argc, char** argv)
{
    if (argc > 2)
    {
        fprintf(stderr, "usage: projcheck [PROJECT_ROOT]\n");
        return 2;
    }
    if (argc == 2 && !SetCurrentDirectoryA(argv[1]))
    {
        fprintf(stderr, "projcheck: cannot enter %s\n", argv[1]);
        return 2;
    }

    char* project = read_file(PROJECT_FILE);
    char* filters = read_file(FILTERS_FILE);

    STRLIST in_project = {0}, in_filters = {0}, on_disk = {0}, declared = {0}, used = {0};
    parse_items(project, &in_project);
    parse_items(filters, &in_filters);
    parse_between(filters, "<Filter Include=\"", "\"", &declared);
    parse_between(filters, "<Filter>", "</Filter>", &used);
    find_files(&on_disk);

    check_unlisted(&on_disk, &in_project);
    check_project_entries(&in_project, &in_filters);
    check_filters(&in_filters, &in_project, &used, &declared);

    if (problems)
    {
        printf("projcheck: %d problem(s) -- update " PROJECT_FILE " and " FILTERS_FILE "\n", problems);
        return 1;
    }
    printf("projcheck: " PROJECT_FILE " and filters list all %d files\n", on_disk.count);
    return 0;
}
