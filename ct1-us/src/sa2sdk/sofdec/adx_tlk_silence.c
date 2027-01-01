/* @unit 0C15036C-0C15046C +r13 +sa2sdkflags -goptimize +gap=EE +inc=sdk_sa2/sdk/include +inc=sdk_sa2/sdk */
/* ADXT_InsertSilence of reshaped's Sonic Adventure 2 sdk/sofdec/adx_tlk.c (see sdk_sa2/ORIGIN.md), without the test for no input joint.
   It starts at its own four byte boundary with its own literal pool, and is built with -goptimize, as Crazy Taxi 2's: without it the function
   copies two zeros from a register instead of loading them. +gap=EE writes the filler that the original linker left before the pool. */
#include <adx_tlk.h>
#include <cri_adxt.h>
#include <sg_xpt.h>
#include <sj.h>
#include <string.h>

/* ADX data's block: BLK_SIZE bytes a channel for BLK_SMPL samples */
#define BLK_SIZE 18
#define BLK_SMPL 32

Sint32 ADXT_InsertSilence(ADXT adxt, Sint32 nch, Sint32 nsmpl)
{
    SJ sj;
    SJCK ck;
    SJCK rest;
    Sint32 nbyte;
    Sint32 len;
    Sint32 total;
    Sint32 nblk;
    Sint32 blksize;

    sj = adxt->sji;
    nblk = nsmpl / BLK_SMPL;
    blksize = nch * BLK_SIZE;
    nbyte = blksize * nblk;
    total = 0;
    SJ_GetChunk(sj, SJ_LIN_FREE, nbyte, &ck);
    len = ck.len / blksize * blksize;
    memset(ck.data, 0, len);
    SJ_SplitChunk(&ck, len, &ck, &rest);
    SJ_PutChunk(sj, SJ_LIN_DATA, &ck);
    SJ_UngetChunk(sj, SJ_LIN_FREE, &rest);
    nbyte -= len;
    total += len;
    SJ_GetChunk(sj, SJ_LIN_FREE, nbyte, &ck);
    len = ck.len / blksize * blksize;
    memset(ck.data, 0, len);
    SJ_SplitChunk(&ck, len, &ck, &rest);
    SJ_PutChunk(sj, SJ_LIN_DATA, &ck);
    SJ_UngetChunk(sj, SJ_LIN_FREE, &rest);
    total += len;
    return total / blksize * BLK_SMPL;
}
