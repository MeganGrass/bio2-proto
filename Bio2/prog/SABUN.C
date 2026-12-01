/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SABUN.C
 */

#define SABUN_C
#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "SABUN.H"
#include "DEF\GTE.H"

// globals without an initialiser
SVECTOR SA_sv0;             // vector of the first frame being blended
SVECTOR SA_sv1;             // vector of the second frame being blended
SHORT* S_dat0;              // read position or table of the first frame
SHORT* S_dat1;              // read position or table of the second frame
UCHAR* kodata;              // next child part number
UCHAR* ko_link_ptr;         // start of the skeleton's child table
ULONG* pT_head;             // pTmd of the part
SVECTOR* pOrg_sv;           // vertex being written
ULONG* link_ptr;            // child table entry of the part: child count (low half), list offset
UCHAR Sa_unk_a9[0x20];      // unknown; no code names it
UCHAR Sa_unk_k9[4];         // unknown; no code names it

VOID Sa_dat_set(ENEMY_WORK* pEm, ULONG* pSa)
{
    ULONG* pBits;                   // the mask word at the head of the file
    PARTS_W* pParts;               // part being set up
    ULONG i;                        // part number
    UCHAR n;                        // parts left

    pEm->pSa_dat = pSa;
    pBits = pSa;
    if (*pBits != 0)
    {
        i = 0;
        pSa += 3;           // past the header, to the first part's entry
        pParts = pEm->pSin_parts_ptr;
        n = pEm->pTmd[-1] >> 1;     // one part for every two TMD objects, as PartsWork_set counts
        // bit i of the mask: part i has the next two-word entry
        do
        {
            pParts->Key_rot.pad = 0;
            pParts->unk80 = 0;
            pParts->pSa_dat_head = 0;
            if (*pBits & (1 << i))
            {
                pParts->pSa_dat_head = (USHORT*)pSa;
                pSa += 2;
            }
            i++;
            pParts++;
        } while (--n != 0);
    }
}

VOID Sa_parts_mod(PARTS_W* pP_ptr)
{
    PARTS_W* pO;                    // the enemy's part works
    ULONG i;                        // vertices left, then linked parts left
    LONG P0;                        // weight of the first frame, 0x1000 - P1
    LONG P1;                        // weight of the second frame

    // the vertex count and table of the part's triangle object, TMD_HEAD's first two words
    pT_head = (ULONG*)pP_ptr->Model.pTmd;
    i = pT_head[1];
    pOrg_sv = (SVECTOR*)pT_head[0];
    P1 = pP_ptr->Key_rot.pad;
    // halfword 0 of the part's entry: offset of its first frame in the file; halfword 2: bytes
    // from there to the second frame. A frame is x, y, z (3 SHORTs) for each vertex
    S_dat0 = (SHORT*)(*pP_ptr->pSa_dat_head + (ULONG)G.pEm->pSa_dat);
    S_dat1 = S_dat0 + (SHORT)pP_ptr->pSa_dat_head[2] / 2;

    SA_sv0.vx = *S_dat0++;
    SA_sv0.vy = *S_dat0++;
    SA_sv0.vz = *S_dat0++;
    P0 = 0x1000 - P1;

    // vertex = (frame0 * P0 + frame1 * P1) >> 12: the GTE's GPF starts the sum with the first
    // term and GPL adds the second. The next first-frame vector is fetched before the result
    // is stored
    do
    {
        gte_lddp(P0);
        gte_ldsv(&SA_sv0);
        gte_gpf12();
        SA_sv1.vx = *S_dat1++;
        SA_sv1.vy = *S_dat1++;
        SA_sv1.vz = *S_dat1++;
        gte_lddp(P1);
        gte_ldsv(&SA_sv1);
        gte_gpl12();
        SA_sv0.vx = *S_dat0++;
        SA_sv0.vy = *S_dat0++;
        SA_sv0.vz = *S_dat0++;
        gte_stsv(pOrg_sv);
        pOrg_sv++;
    } while (--i != 0);

    // The part's children ("ko") move with its shape. Its entry in the skeleton's child table is
    // one word: low half the number of children, high half the offset of their list of part
    // numbers from the start of the table
    ko_link_ptr = (UCHAR*)G.pEm->pKan_t_ptr + (G.pEm->pKan_t_ptr->Link_ofs & 0xFFFC);
    link_ptr = (ULONG*)ko_link_ptr;
    link_ptr += pP_ptr->Parts_no;
    kodata = ko_link_ptr + (*link_ptr >> 16);
    // header word 1 of the file: offset of the first frame of part positions; word 2: bytes
    // from there to the second. A frame is indexed by part number
    S_dat0 = (SHORT*)(G.pEm->pSa_dat[1] + (ULONG)G.pEm->pSa_dat);
    S_dat1 = (SHORT*)((ULONG)S_dat0 + G.pEm->pSa_dat[2]);
    i = *link_ptr & 0xFFFF;
    pO = G.pEm->pSin_parts_ptr;

    // the same blend, written to each child's position relative to its parent (M.t)
    while (i-- != 0)
    {
        SA_sv0.vx = S_dat0[*kodata * 3];
        SA_sv0.vy = S_dat0[*kodata * 3 + 1];
        SA_sv0.vz = S_dat0[*kodata * 3 + 2];
        gte_lddp(P0);
        gte_ldsv(&SA_sv0);
        gte_gpf12();
        SA_sv1.vx = S_dat1[*kodata * 3];
        SA_sv1.vy = S_dat1[*kodata * 3 + 1];
        SA_sv1.vz = S_dat1[*kodata * 3 + 2];
        gte_lddp(P1);
        gte_ldsv(&SA_sv1);
        gte_gpl12();
        gte_stlvl((VECTOR*)pO[*kodata].M.t);
        kodata++;
    }
}

VOID Sa_vec_blend(ULONG* pHdr, LONG Rate)
{
    SVECTOR* pDst;                  // output vector, never set
    SVECTOR* pA;                    // first source vector, never set
    SVECTOR* pB;                    // second source vector, never set
    ULONG Num = pHdr[1];            // vectors left
    LONG Inv = 0x1000 - Rate;       // weight of pB, 0x1000 - Rate

    do
    {
        gte_LoadAverageShort12(pA, pB, Rate, Inv, pDst);
        pA++;
        pB++;
        pDst++;
    } while (--Num != 0);
}
