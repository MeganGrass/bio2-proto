/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  tools\cpe2exe.c
 */

/*
    Builds a PS-X EXE from the PSYLINK CPE of the main executable.

    usage: cpe2exe PSX.CPE PSX.EXE [MAINEND_HEX]
      MAINEND_HEX (optional): first address after the main image. Chunks at or above it are overlay
      payloads and are skipped. The makefile passes 80100000, the prototype's overlay load address.
      Without it the main image is the run of chunks from the lowest address up to the first gap
      over 1 MB.

    The header is the prototype's layout: "PS-X EXE", pc0, gp0, t_addr, t_size, initial sp
    0x801ffff0 at 0x30, region string at 0x4c. The image starts at 0x80010000 and its length is
    rounded up to a multiple of 0x800; what no chunk loads is zero.

    The prototype keeps its zero-filled .bss inside the EXE. The tool also reads PSX.MAP (next to
    the CPE) and extends the image to the highest stop address of its rows with 6 columns and "bss"
    in column 5. In the map that PSYLINK 2.37 writes, column 5 of a section row is the group's name,
    and makefile.link has no group "bss", so no row counts: the image reaches the end of .bss
    because the CPE has chunks of zeros there.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "toolutil.h"

typedef unsigned char u8;
typedef unsigned int u32;

#define TADDR       0x80010000u         /* where the image is loaded */
#define STACK_TOP   0x801ffff0u         /* the initial stack pointer */
#define REGION      "Sony Computer Entertainment Inc. for Japan area"
#define HDR_SIZE    0x800u
#define MAIN_GAP    0x100000            /* a gap over this ends the main image, if no end is given */

/* the CPE record types */
#define CPE_END             0
#define CPE_CHUNK           1           /* u32 address, u32 size, the bytes */
#define CPE_SET_REGISTER    3           /* u16 register, u32 value */
#define CPE_UNIT            8           /* one byte */
#define CPE_REGISTER_PC     0x90
#define CPE_REGISTER_GP     0x8c

/* bytes that the CPE loads at an address */
typedef struct
{
    u32 addr;
    u32 size;
    const u8* data;
} CHUNK;

/* what a CPE file holds */
typedef struct
{
    CHUNK* chunk;
    size_t count, capacity;
    u32 pc0, gp0;                       /* the registers it sets */
} PROGRAM;

static void die(const char* msg)
{
    fprintf(stderr, "%s\n", msg);
    exit(1);
}

static u32 rd32(const u8* p)
{
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

static u32 rd16(const u8* p)
{
    return (u32)p[0] | ((u32)p[1] << 8);
}

static void put32(u8* p, u32 v)
{
    p[0] = (u8)v;
    p[1] = (u8)(v >> 8);
    p[2] = (u8)(v >> 16);
    p[3] = (u8)(v >> 24);
}

/* ---------------------------------------------------------------------------------------- reading the CPE */

static void add_chunk(PROGRAM* program, CHUNK chunk)
{
    if (program->count == program->capacity)
    {
        program->capacity = program->capacity ? program->capacity * 2 : 256;
        CHUNK* grown = (CHUNK*)realloc(program->chunk, program->capacity * sizeof(CHUNK));
        if (!grown)
        {
            die("out of memory");
        }
        program->chunk = grown;
    }
    program->chunk[program->count++] = chunk;
}

/* reads the records of a CPE file of len bytes; false at a record of an unknown type, which it names */
static int read_records(const u8* d, size_t len, PROGRAM* program)
{
    size_t p = 4;                       /* after "CPE" and the version byte */
    while (p < len)
    {
        u8 type = d[p++];
        if (type == CPE_CHUNK)
        {
            CHUNK chunk;
            if (p + 8 > len)
            {
                die("truncated CPE");
            }
            chunk.addr = rd32(d + p);
            chunk.size = rd32(d + p + 4);
            p += 8;
            if (p + chunk.size > len)
            {
                die("truncated CPE chunk");
            }
            chunk.data = d + p;
            p += chunk.size;
            add_chunk(program, chunk);
        }
        else if (type == CPE_SET_REGISTER)
        {
            if (p + 6 <= len)           /* a record that the end of the file cuts off sets nothing */
            {
                u32 reg = rd16(d + p);
                u32 value = rd32(d + p + 2);
                if (reg == CPE_REGISTER_PC)
                {
                    program->pc0 = value;
                }
                if (reg == CPE_REGISTER_GP)
                {
                    program->gp0 = value;
                }
            }
            p += 6;
        }
        else if (type == CPE_UNIT)
        {
            p += 1;
        }
        else if (type == CPE_END)
        {
            break;
        }
        else
        {
            fprintf(stderr, "unknown CPE record %u\n", (unsigned)type);
            return 0;
        }
    }
    return 1;
}

/* ---------------------------------------------------------------------------------------- the main image */

static int compare_addresses(const void* a, const void* b)
{
    const CHUNK* x = (const CHUNK*)a;
    const CHUNK* y = (const CHUNK*)b;
    return (x->addr > y->addr) - (x->addr < y->addr);
}

/* the end of the run of chunks from the lowest address up to the first gap over MAIN_GAP; sorts the chunks */
static u32 end_before_first_gap(PROGRAM* program)
{
    qsort(program->chunk, program->count, sizeof(CHUNK), compare_addresses);
    if (program->count == 0)
    {
        die("no chunks");
    }
    u32 end = program->chunk[0].addr + program->chunk[0].size;
    for (size_t i = 1; i < program->count; i++)
    {
        const CHUNK* chunk = &program->chunk[i];
        if (chunk->addr > end && chunk->addr - end > MAIN_GAP)
        {
            break;
        }
        u32 chunk_end = chunk->addr + chunk->size;
        if (chunk_end > end)
        {
            end = chunk_end;
        }
    }
    return end;
}

/*
    PSX.MAP next to the CPE: the highest (column 2, a stop address, + 1) over rows with 6 columns and "bss" in column
    5, or 0 if there is no such row or no map (see the head of this file)
*/
static u32 map_bss_end(const char* cpe_path)
{
    char map_path[1024];
    const char* separator = last_separator(cpe_path);
    size_t folder_len = separator ? (size_t)(separator - cpe_path) + 1 : 0;
    memcpy(map_path, cpe_path, folder_len);
    strcpy(map_path + folder_len, "PSX.MAP");

    FILE* f = fopen(map_path, "r");
    if (!f)
    {
        return 0;
    }
    char line[512];
    u32 bss_end = 0;
    while (fgets(line, sizeof line, f))
    {
        char column[7][64];
        int columns = sscanf(line, "%63s %63s %63s %63s %63s %63s %63s", column[0], column[1], column[2], column[3],
            column[4], column[5], column[6]);
        if (columns != 6 || strcmp(column[4], "bss") != 0)
        {
            continue;
        }
        u32 end = (u32)strtoul(column[1], NULL, 16) + 1;
        if (end > bss_end)
        {
            bss_end = end;
        }
    }
    fclose(f);
    return bss_end;
}

/*
    the addresses that the main image covers: those of the chunks that start below main_end, with the end raised to
    map_bss_end()'s result if that is higher
*/
typedef struct
{
    u32 lowest, end;
    size_t chunks;                      /* the chunks that belong to it */
} EXTENT;

static EXTENT main_extent(const PROGRAM* program, u32 main_end, u32 bss_end)
{
    EXTENT extent = { 0xFFFFFFFFu, 0, 0 };
    for (size_t i = 0; i < program->count; i++)
    {
        const CHUNK* chunk = &program->chunk[i];
        if (chunk->addr >= main_end)
        {
            continue;
        }
        extent.chunks++;
        if (chunk->addr < extent.lowest)
        {
            extent.lowest = chunk->addr;
        }
        if (chunk->addr + chunk->size > extent.end)
        {
            extent.end = chunk->addr + chunk->size;
        }
    }
    if (bss_end > extent.end)
    {
        extent.end = bss_end;
    }
    return extent;
}

/* size bytes from TADDR on: the chunks below main_end, and zero everywhere else */
static u8* build_image(const PROGRAM* program, u32 main_end, u32 size)
{
    u8* image = (u8*)calloc(size, 1);
    if (!image)
    {
        die("out of memory");
    }
    for (size_t i = 0; i < program->count; i++)
    {
        const CHUNK* chunk = &program->chunk[i];
        if (chunk->addr < main_end)
        {
            memcpy(image + (chunk->addr - TADDR), chunk->data, chunk->size);
        }
    }
    return image;
}

/*
    The header: "PS-X EXE", 8 zero bytes, then pc0, gp0, t_addr, t_size, d_addr, d_size, b_addr, b_size, sp, fp, and
    the region string.
*/
static void build_header(u8* header, const PROGRAM* program, u32 size)
{
    memset(header, 0, HDR_SIZE);
    memcpy(header, "PS-X EXE", 8);
    put32(header + 16, program->pc0);
    put32(header + 20, program->gp0);
    put32(header + 24, TADDR);
    put32(header + 28, size);
    put32(header + 48, STACK_TOP);
    memcpy(header + 0x4c, REGION, strlen(REGION));
}

/* writes the header and the size bytes of the image to path; if not all of it gets there, says so, deletes the file */
static int write_exe(const char* path, const u8* header, const u8* image, u32 size)
{
    FILE* out = fopen(path, "wb");
    if (!out)
    {
        fprintf(stderr, "%s: cannot write\n", path);
        return 0;
    }
    int written = fwrite(header, 1, HDR_SIZE, out) == HDR_SIZE && fwrite(image, 1, size, out) == size;
    if (fclose(out) != 0 || !written)       /* fclose writes what is still buffered */
    {
        fprintf(stderr, "%s: cannot write\n", path);
        if (remove(path) != 0)
        {
            fprintf(stderr, "%s: cannot delete the incomplete file\n", path);
        }
        return 0;
    }
    return 1;
}

int main(int argc, char** argv)
{
    if (argc < 3)
    {
        die("usage: cpe2exe PSX.CPE OUT [MAINEND_HEX]");
    }
    u32 main_end = argc >= 4 ? (u32)strtoul(argv[3], NULL, 16) : 0;

    char* cpe = NULL;
    size_t cpe_len = 0;
    if (load_file(argv[1], &cpe, &cpe_len) != FILE_LOADED)
    {
        fprintf(stderr, "%s: cannot read\n", argv[1]);
        return 1;
    }
    if (cpe_len < 4 || memcmp(cpe, "CPE", 3) != 0)
    {
        die("not a CPE file");
    }
    PROGRAM program = {0};
    if (!read_records((const u8*)cpe, cpe_len, &program))
    {
        return 1;
    }
    if (!main_end)
    {
        main_end = end_before_first_gap(&program);
    }

    EXTENT extent = main_extent(&program, main_end, map_bss_end(argv[1]));
    if (extent.chunks == 0)
    {
        fprintf(stderr, "%s: no chunk below %08x, so there is no main image\n", argv[1], main_end);
        return 1;
    }
    if (extent.lowest < TADDR)
    {
        fprintf(stderr, "image starts at %08x, below %08x\n", extent.lowest, TADDR);
        return 1;
    }
    u32 size = (extent.end - TADDR + 0x7FF) & ~0x7FFu;
    u8* image = build_image(&program, main_end, size);
    u8 header[HDR_SIZE];
    build_header(header, &program, size);

    if (!write_exe(argv[2], header, image, size))
    {
        return 1;
    }

    printf("%s: pc0 %08x  t_addr %08x  t_size %06x  (%u of %u chunks, %u bytes)\n", argv[2], program.pc0, TADDR, size,
        (unsigned)extent.chunks, (unsigned)program.count, (unsigned)(HDR_SIZE + size));
    return 0;
}
