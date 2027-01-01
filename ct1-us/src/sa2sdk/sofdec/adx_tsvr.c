/* @unit 0C166C7C-0C16748C +r13 +sa2sdkflags +csym=0C1742D8 +abs=_ADXAMP_SetSfreq=0C1659A0,_ADXCRS_Lock=0C1659D0,_ADXCRS_Unlock=0C1659F8,_ADXERR_CallErrFunc=0C165DC6,_ADXRNA_GetNumData=0C165E5E,_ADXRNA_GetNumRoom=0C165E64,_ADXRNA_SetBitPerSmpl=0C165E94,_ADXRNA_SetNumChan=0C165E7C,_ADXRNA_SetOutPan=0C165E8E,_ADXRNA_SetOutVol=0C165E88,_ADXRNA_SetPlaySw=0C165E52,_ADXRNA_SetSfreq=0C165E82,_ADXRNA_SetStmHdInfo=0C165EC8,_ADXRNA_SetTotalNumSmpl=0C165EC0,_ADXRNA_SetTransSw=0C165E4C,_ADXSJD_EntryTrapFunc=0C166584,_ADXSJD_GetBlkSmpl=0C1665DE,_ADXSJD_GetDecNumSmpl=0C16656E,_ADXSJD_GetFormat=0C1665AE,_ADXSJD_GetLpEndOfst=0C16664A,_ADXSJD_GetLpEndPos=0C16663E,_ADXSJD_GetLpStartOfst=0C166632,_ADXSJD_GetLpStartPos=0C166626,_ADXSJD_GetNumChan=0C1665C6,_ADXSJD_GetNumLoop=0C16660E,_ADXSJD_GetOutBps=0C1665D2,_ADXSJD_GetSfreq=0C1665BA,_ADXSJD_GetSpsdInfo=0C166656,_ADXSJD_GetStat=0C1660B0,_ADXSJD_GetTotalNumSmpl=0C1665F6,_ADXSJD_SetDecPos=0C166572,_ADXSJD_SetMaxDecSmpl=0C1660C4,_ADXSJD_SetTrapCnt=0C166596,_ADXSJD_SetTrapDtLen=0C1665A2,_ADXSJD_SetTrapNumSmpl=0C16658E,_ADXSJD_Stop=0C1660DE,_ADXSTM_EntryEosFunc=0C1669C8,_ADXSTM_GetStat=0C166B8C,_ADXSTM_Seek=0C166988,_ADXSTM_SetEos=0C1669CE,_ADXSTM_Start=0C1668C2,_ADXSTM_Stop=0C1668EC,_ADXT_GetNumChan=0C14FFB2,_ADXT_Stop=0C14FE2E,__divls=0C0806D4,__modls=0C080830,_adxt_start_sj=0C14FD06,_memset=0C080C1C +inc=sdk_sa2/sdk/include +inc=sdk_sa2/sdk */
/* reshaped's sdk/sofdec/adx_tsvr.c, this game's version put together from two of their copies: up to adxt_stat_decinfo as in Sonic Adventure
   (reshaped/sonic-adventure), the rest as in Jet Set Radio (reshaped/jet-set-radio), which is newer. Changed: the channel count error and the
   amplitude monitor in adxt_stat_decinfo, and in ADXT_ExecErrChk no timer and ADXT_EWAIT_NOTPLY for ADXT_EWAIT_PREP. adxt_stat_prep has
   sizeof(Sint16) for ADXT_SMPL_LEN. */
/* the ADX talk server's work on one stream: a step for each state, the loop's
 * two callbacks, and the error check after each step */
#include <adx_amp.h>
#include <adx_bsc.h>
#include <adx_crs.h>
#include <adx_dcd.h>
#include <adx_errs.h>
#include <adx_rnas.h>
#include <adx_sjd.h>
#include <adx_stmc.h>
#include <adx_tlk.h>
#include <cri_adxt.h>
#include <mw_rna.h>
#include <sg_xpt.h>
#include <shinobi.h>
#include <sj.h>
#include <string.h>

void ADXERR_CallErrFunc(char *fmt, ...);

#define ADXT_SCT_SIZE 2048
/* a stream's channels: the left and the right */
#define ADXT_CH_L 0
#define ADXT_CH_R 1
/* a stream's input is short below ADXT_MIN_BUFDATA bytes. before play, the error takes ADXT_EWAIT_NOTPLY times as many checks */
#define ADXT_MIN_BUFDATA 64
#define ADXT_EWAIT_NOTPLY 4
/* the seconds without progress that are an error */
#define ADXT_STALL_SECONDS 5
/* the output joints count as empty below this many bytes */
#define ADXT_TRANSFER_BYTES 32
/* an end sector no disc stream reaches */
#define ADXT_NO_EOS 0x7fffffff

/* the decoder's trap, which runs once decoding reaches the loop's end. it drops
 * the lp_skiplen bytes that follow the loop's end in the input. it then sets
 * the decoder to decode the loop again and to trap at its end. a memory
 * stream's input starts again at the loop's start */
void adxt_trap_entry(void *obj)
{
    ADXT adxt = (ADXT)obj;
    ADXSJD sjd = adxt->sjd;
    SJ sji = adxt->sji;
    Sint32 lpspos;
    Sint32 lpsofst;
    Sint32 lpepos;
    SJCK ck;

    lpspos = ADXSJD_GetLpStartPos(sjd);
    lpsofst = ADXSJD_GetLpStartOfst(sjd);
    lpepos = ADXSJD_GetLpEndPos(sjd);
    ADXSJD_GetLpEndOfst(sjd);
    sji->vtbl->GetChunk(sji, SJ_LIN_DATA, adxt->lp_skiplen, &ck);
    if (ck.len < adxt->lp_skiplen) {
        ADXERR_CallErrFunc("E8101201: not enough data (adxt_trap_entry)\n");
    }
    sji->vtbl->PutChunk(sji, SJ_LIN_FREE, &ck);
    ADXSJD_SetTrapCnt(sjd, 0);
    ADXSJD_SetTrapNumSmpl(sjd, lpepos - lpspos);
    ADXSJD_SetTrapDtLen(sjd, lpsofst);
    ADXSJD_SetDecPos(sjd, lpspos);
    if (adxt->pmode == ADXT_PMODE_MEM) {
        sji->vtbl->Reset(sji);
        sji->vtbl->GetChunk(sji, SJ_LIN_DATA, lpsofst, &ck);
        sji->vtbl->PutChunk(sji, SJ_LIN_FREE, &ck);
    }
    adxt->lpcnt++;
}

/* a disc stream's end callback, which runs once its reads reach the end of the
 * sector the loop ends in. it seeks back to the sector that holds the loop's
 * start */
void adxt_eos_entry(void *obj)
{
    ADXT adxt = (ADXT)obj;
    ADXSTM stm = adxt->stm;
    ADXSJD sjd = adxt->sjd;
    Sint32 lpsofst;

    lpsofst = ADXSJD_GetLpStartOfst(sjd);
    ADXSTM_Seek(stm, lpsofst / ADXT_SCT_SIZE);
}

void adxt_set_outpan(ADXT adxt)
{
    Sint32 nch = ADXSJD_GetNumChan(adxt->sjd);

    if (nch == 1) {
        if (adxt->outpan[ADXT_CH_L] == ADXT_PAN_AUTO) {
            ADXRNA_SetOutPan(adxt->rna, ADXT_CH_L, ADXT_PAN_CENTER);
        } else {
            ADXRNA_SetOutPan(adxt->rna, ADXT_CH_L, adxt->outpan[ADXT_CH_L]);
        }
    } else {
        if (adxt->outpan[ADXT_CH_L] == ADXT_PAN_AUTO) {
            ADXRNA_SetOutPan(adxt->rna, ADXT_CH_L, ADXT_PAN_LEFT);
        } else {
            ADXRNA_SetOutPan(adxt->rna, ADXT_CH_L, adxt->outpan[ADXT_CH_L]);
        }
        if (adxt->outpan[ADXT_CH_R] == ADXT_PAN_AUTO) {
            ADXRNA_SetOutPan(adxt->rna, ADXT_CH_R, ADXT_PAN_RIGHT);
        } else {
            ADXRNA_SetOutPan(adxt->rna, ADXT_CH_R, adxt->outpan[ADXT_CH_R]);
        }
    }
}

/* set the stream up once the decoder has read its header. a step decodes at
 * most the samples that play in 3 server calls, or in 1.5 without a loop. the
 * limit rises to the next multiple of two blocks' samples above it. with a
 * loop, the decoder traps at the loop's end. a disc stream's reads then stop
 * at the end of the sector the loop ends in, and without a loop, at the
 * stream's end. the sound output then takes the stream's format */
void adxt_stat_decinfo(ADXT adxt)
{
    ADXSJD sjd = adxt->sjd;
    /* @hack spelling: the sector size through sctsize, a local, which loads
     * it into R12 once (MOV.W at 0x8c66e77c) for every use. with
     * ADXT_SCT_SIZE in each use, the function is 8 bytes shorter and 205 of
     * 211 words differ */
    Sint32 sctsize = ADXT_SCT_SIZE;
    Sint32 stat;
    Sint32 sfreq;
    Sint32 nloop;
    Sint32 blksmpl;
    Sint32 lpeofst;
    Sint32 nch;
    Sint32 total;
    /* @hack spelling: eossct, bps and loopend through locals, which keeps
     * lpeofst in R4, and sfreq, nch and total at @(4,R15), @R15 and @(8,R15)
     * (0x8c66e832, 0x8c66e8b2 to 0x8c66e8c2). with each call's result passed
     * straight on, lpeofst takes R11, sfreq and total trade slots and 6 of 211
     * words differ. with any one passed straight on, 6 to 8 differ */
    Sint32 eossct;
    Sint32 bps;
    Sint32 loopend;

    stat = ADXSJD_GetStat(sjd);
    if (stat != ADXSJD_STAT_DECODE) {
        return;
    }
    nch = ADXSJD_GetNumChan(sjd);
    if (nch > adxt->maxnch) {
        ADXERR_CallErrFunc("E9081001: can't play %d ch data (maxch=%d) [adxt_stat_decinfo]\n",
                           nch, adxt->maxnch);
        ADXT_Stop(adxt);
        return;
    }
    sfreq = ADXSJD_GetSfreq(sjd);
    nloop = ADXSJD_GetNumLoop(sjd);
    if (nloop > 0) {
        adxt->maxdecsmpl = sfreq / adxt->svrfreq * 3;
    } else {
        adxt->maxdecsmpl = sfreq / adxt->svrfreq * 3 / 2;
    }
    blksmpl = ADXSJD_GetBlkSmpl(sjd) * 2;
    adxt->maxdecsmpl = (adxt->maxdecsmpl + blksmpl) / blksmpl * blksmpl;
    ADXSJD_SetMaxDecSmpl(sjd, adxt->maxdecsmpl);
    if (nloop > 0) {
        if (adxt->pmode == ADXT_PMODE_MEM) {
            adxt->lp_skiplen = 0;
        } else {
            lpeofst = ADXSJD_GetLpEndOfst(sjd);
            /* the bytes from the loop's end to the end of its sector, which
             * the reads bring in and the trap drops */
            adxt->lp_skiplen = sctsize - (lpeofst % sctsize);
            adxt->lp_skiplen %= sctsize;
            eossct = (lpeofst + sctsize - 1) / sctsize;
            ADXSTM_SetEos(adxt->stm, eossct);
            ADXSTM_EntryEosFunc(adxt->stm, adxt_eos_entry, adxt);
        }
        loopend = ADXSJD_GetLpEndPos(sjd);
        ADXSJD_SetTrapNumSmpl(sjd, loopend);
        ADXSJD_SetTrapDtLen(sjd, 0);
        ADXSJD_SetTrapCnt(sjd, 0);
        ADXSJD_EntryTrapFunc(sjd, adxt_trap_entry, adxt);
    } else {
        if (adxt->stm != NULL) {
            ADXSTM_SetEos(adxt->stm, ADXT_NO_EOS);
        }
    }
    sfreq = ADXSJD_GetSfreq(sjd);
    nch = ADXSJD_GetNumChan(sjd);
    total = ADXSJD_GetTotalNumSmpl(sjd);
    bps = ADXSJD_GetOutBps(sjd);
    ADXRNA_SetBitPerSmpl(adxt->rna, bps);
    ADXRNA_SetSfreq(adxt->rna, sfreq);
    ADXRNA_SetNumChan(adxt->rna, nch);
    ADXRNA_SetTotalNumSmpl(adxt->rna, total);
    ADXRNA_SetOutVol(adxt->rna, adxt->outvol);
    adxt_set_outpan(adxt);
    if (adxt->amp != NULL) {
        ADXAMP_SetSfreq(adxt->amp, sfreq);
    }
    if (ADXSJD_GetFormat(sjd) == ADXB_FORMAT_SPSD) {
        ADXRNA_SetStmHdInfo(adxt->rna, ADXSJD_GetSpsdInfo(sjd));
    }
    ADXRNA_SetTransSw(adxt->rna, 1);
    adxt->stat = ADXT_STAT_PREP;
}

/* start play, unless pstwait_flag leaves that to the caller, and set
 * pstready_flag. both happen on the first pass, since ADXRNA_GetNumRoom's 0
 * always passes the room test */
void adxt_stat_prep(ADXT adxt)
{
    ADXSJD sjd = adxt->sjd;
    ADXRNA rna = adxt->rna;
    Sint32 ndata;
    Sint32 nroom;
    Sint32 nch;
    Sint32 i, bytes;
    SJ sjo;
    SJCK ck;

    ndata = ADXRNA_GetNumData(rna);
    nroom = ADXRNA_GetNumRoom(rna);
    if (ndata >= adxt->maxdecsmpl || nroom <= ADXSJD_GetBlkSmpl(sjd) ||
        ADXSJD_GetStat(adxt->sjd) == ADXSJD_STAT_DECEND) {
        if (adxt->pstwait_flag == 0) {
            if (adxt->pause_flag == 0) {
                ADXRNA_SetPlaySw(rna, 1);
            }
            adxt->stat = ADXT_STAT_PLAYING;
        }
        adxt->pstready_flag = 1;
    }
    if (ADXSJD_GetStat(adxt->sjd) == ADXSJD_STAT_DECEND) {
        nch = ADXT_GetNumChan(adxt);
        bytes = adxt->maxdecsmpl * nch * sizeof(Sint16);
        for (i = 0; i < nch; i++) {
            sjo = adxt->sjo[i];
            sjo->vtbl->GetChunk(sjo, SJ_LIN_FREE, bytes, &ck);
            memset(ck.data, 0, ck.len);
            sjo->vtbl->PutChunk(sjo, SJ_LIN_DATA, &ck);
        }
    }
}

/* end the stream's decoding once the decoder is done and no output joint
 * holds data */
void adxt_stat_playing(ADXT adxt)
{
    Sint32 i;
    Sint32 nch;

    if (ADXSJD_GetStat(adxt->sjd) == ADXSJD_STAT_DECEND) {
        nch = ADXSJD_GetNumChan(adxt->sjd);
        for (i = 0; i < nch; i++) {
            if (adxt->sjo[i]->vtbl->GetNumData(adxt->sjo[i], SJ_LIN_DATA) >=
                ADXT_TRANSFER_BYTES) {
                break;
            }
        }
        if (i == nch) {
            ADXRNA_SetTransSw(adxt->rna, 0);
            adxt->stat = ADXT_STAT_DECEND;
        }
    }
}

void adxt_stat_decend(ADXT adxt)
{
    if (ADXRNA_GetNumData(adxt->rna) <= 0) {
        ADXRNA_SetPlaySw(adxt->rna, 0);
        adxt->stat = ADXT_STAT_PLAYEND;
    }
}

void adxt_stat_playend(ADXT adxt)
{
}

/* replay the stream: stop its output and decoding, empty the output joints,
 * and decode again from the input. a disc stream's input is emptied and read
 * again from its first sector. any other input goes on from where it stands */
void adxt_RcvrReplay(ADXT adxt)
{
    Sint32 i;

    ADXCRS_Lock();
    ADXRNA_SetTransSw(adxt->rna, 0);
    ADXRNA_SetPlaySw(adxt->rna, 0);
    ADXSJD_Stop(adxt->sjd);
    if (adxt->stm != NULL) {
        ADXSTM_Stop(adxt->stm);
        adxt->sji->vtbl->Reset(adxt->sji);
    }
    for (i = 0; i < adxt->maxnch; i++) {
        adxt->sjo[i]->vtbl->Reset(adxt->sjo[i]);
    }
    if (adxt->stm != NULL) {
        ADXSTM_Seek(adxt->stm, 0);
        ADXSTM_Start(adxt->stm);
    }
    adxt_start_sj(adxt, adxt->sji);
    ADXCRS_Unlock();
}

/* check the stream after a step, and recover from an error as autorcvr says.
 * after the recovery, any mode but ADXT_RMODE_NOACT clears the error */
void ADXT_ExecErrChk(ADXT adxt)
{
    /* adxt->stat is a state, not a character */
    /* NOLINTNEXTLINE(bugprone-signed-char-misuse) */
    Sint32 stat = adxt->stat;
    Sint32 pos;
    Sint32 ndata;

    if (stat == ADXT_STAT_PLAYING && adxt->pause_flag == 0 &&
        ADXSJD_GetStat(adxt->sjd) != ADXSJD_STAT_DECEND) {
        pos = ADXSJD_GetDecNumSmpl(adxt->sjd);
        if (adxt->edecpos == pos) {
            adxt->edeccnt++;
            if (adxt->edeccnt > adxt->svrfreq * ADXT_STALL_SECONDS) {
                adxt->ercode = ADXT_ERR_SNDBLK;
            }
        } else {
            adxt->edeccnt = 0;
        }
        adxt->edecpos = pos;
        if (adxt->ercode != ADXT_ERR_OK) {
            /* ADXT_RMODE_REPLAY stops a stuck player rather than replay it */
            if (adxt->autorcvr == ADXT_RMODE_STOP ||
                adxt->autorcvr == ADXT_RMODE_REPLAY) {
                ADXT_Stop(adxt);
            }
            if (adxt->autorcvr != ADXT_RMODE_NOACT) {
                adxt->ercode = ADXT_ERR_OK;
                adxt->edeccnt = 0;
            }
        }
    } else {
        adxt->edeccnt = 0;
    }
    if (stat >= ADXT_STAT_DECINFO && stat <= ADXT_STAT_PLAYING &&
        adxt->pause_flag == 0 &&
        ADXSJD_GetStat(adxt->sjd) != ADXSJD_STAT_DECEND) {
        if (adxt->sji != NULL) {
            ndata = adxt->sji->vtbl->GetNumData(adxt->sji, SJ_LIN_DATA);
        } else {
            ndata = 0;
        }
        if (ndata < ADXT_MIN_BUFDATA) {
            adxt->eshrtcnt++;
            if (stat == ADXT_STAT_PLAYING) {
                if (adxt->eshrtcnt > adxt->svrfreq * ADXT_STALL_SECONDS) {
                    adxt->ercode = ADXT_ERR_SHRTBUF;
                }
            } else {
                if (adxt->eshrtcnt >
                    adxt->svrfreq * ADXT_STALL_SECONDS * ADXT_EWAIT_NOTPLY) {
                    adxt->ercode = ADXT_ERR_SHRTBUF;
                }
            }
            if (adxt->ercode != ADXT_ERR_OK) {
                if (adxt->autorcvr == ADXT_RMODE_STOP) {
                    ADXT_Stop(adxt);
                } else if (adxt->autorcvr == ADXT_RMODE_REPLAY) {
                    adxt_RcvrReplay(adxt);
                }
                if (adxt->autorcvr != ADXT_RMODE_NOACT) {
                    adxt->ercode = ADXT_ERR_OK;
                    adxt->eshrtcnt = 0;
                }
            }
        } else {
            adxt->eshrtcnt = 0;
        }
    } else {
        adxt->eshrtcnt = 0;
    }
    /* a disc stream's failed read takes autorcvr's recovery, but sets no
     * error code */
    if (adxt->stm != NULL) {
        if (ADXSTM_GetStat(adxt->stm) == ADXSTM_STAT_ERROR) {
            if (adxt->autorcvr == ADXT_RMODE_STOP) {
                ADXT_Stop(adxt);
            } else if (adxt->autorcvr == ADXT_RMODE_REPLAY) {
                adxt_RcvrReplay(adxt);
            }
            if (adxt->autorcvr != ADXT_RMODE_NOACT) {
                adxt->ercode = ADXT_ERR_OK;
                adxt->eshrtcnt = 0;
            }
        }
    }
}

void ADXT_ExecHndl(ADXT adxt)
{
    if (adxt->stat == ADXT_STAT_PLAYING) {
        adxt_stat_playing(adxt);
    } else if (adxt->stat == ADXT_STAT_DECINFO) {
        adxt_stat_decinfo(adxt);
    } else if (adxt->stat == ADXT_STAT_PREP) {
        adxt_stat_prep(adxt);
    } else if (adxt->stat == ADXT_STAT_DECEND) {
        adxt_stat_decend(adxt);
    } else if (adxt->stat == ADXT_STAT_PLAYEND) {
        adxt_stat_playend(adxt);
    }
    ADXT_ExecErrChk(adxt);
}
