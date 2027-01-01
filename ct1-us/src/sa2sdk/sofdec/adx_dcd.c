/* @unit 0C165A28-0C165D88 +r13 +sa2sdkflags +abs=__divls=0C0806D4,_cos=0C0875A4 +inc=sdk_sa2/sdk/include +inc=sdk_sa2/sdk */
/* reshaped's sdk/sofdec/adx_dcd.c, this game's version put together from two of their copies: ADX_GetCoefficient and ADX_DecodeInfoExLoop as in
   Sonic Adventure 2 (see sdk_sa2/ORIGIN.md), ADX_DecodeInfo and ADX_DecodeInfoExADPCM2 as in Sonic Adventure (reshaped/sonic-adventure). The
   functions that Sonic Adventure 2 adds are not in this game. */
/* ADX header readers, and the coefficients of the filter that predicts each
 * sample from the two before it */
#include <math.h>
#include <mathf.h>
#include <sg_xpt.h>
#include <adx_dcd.h>

#define INFO_CODE 0x0080
#define TWO_PI 6.283185307F
#define BYTE_BITS 8
/* found's value until ADX_ScanInfoCode finds a mark */
#define NOT_FOUND 0x7fffffff
/* 1.0 in the fixed point of k0 and k1 */
#define COEF_ONE ((float)(1 << ADX_COEF_BITS))
/* the bytes of a block's header, which its samples follow */
#define BLK_HDR_LEN 2

typedef struct {
    Uint16 mark;
    Sint16 dtofs;
    Sint8 enc;
    Sint8 blklen;
    Sint8 bps;
    Sint8 nch;
    Sint32 sfreq;
    Sint32 total;
    Uint16 cof;
    Sint8 ver;
    Sint8 rev;
    Sint16 ins_nsmpl;
    Sint16 nloop;
    Sint16 reserved;
    Sint16 type;
    Sint32 start_pos;
    Sint32 start_ofst;
    Sint32 end_pos;
    Sint32 end_ofst;
} ADX_HDR;
#define HDR(hdr) ((const ADX_HDR *)(hdr))

#define ADX_SWAP16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))
#define ADX_SWAP32(x)                                                          \
    ((Uint8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) |    \
     ((x) << 24))

void ADX_GetCoefficient(Sint32 cof, Sint32 sfreq, Sint16 *k0, Sint16 *k1)
{
    Float a;
    Float b;
    Float c;

    a = sqrtf(2.0F) - cos(TWO_PI * cof / sfreq);
    b = sqrtf(2.0F) - 1.0F;
    c = (a - sqrtf((a + b) * (a - b))) / b;
    *k0 = (Sint16)(c * (2.0F * COEF_ONE));
    *k1 = (Sint16)(-(c * c * COEF_ONE));
}

Sint32 ADX_DecodeInfo(Sint8 *hdr, Sint32 hdrsize, Sint16 *dtofs,
                      Sint8 *enc, Sint8 *bps, Sint8 *blklen, Sint8 *nch,
                      Sint32 *sfreq, Sint32 *total, Sint32 *blksmpl)
{
    /* @hack spelling: the fields after the offset read as data[pos], where data
     * is a copy of hdr and pos a cursor in R4 (MOV.B @(R0,R14),R3 at
     * 0x8c66cf7c). read through HDR(hdr), the function is 36 bytes shorter
     * and 130 of 133 words differ */
    const Sint8 *data = hdr;
    Uint16 mark;
    Sint32 pos;

    if (hdrsize < ADX_HDR_INFO_LEN) {
        return -1;
    }
    mark = ADX_SWAP16(HDR(hdr)->mark);
    if (mark != ADX_MARK) {
        return -2;
    }
    *dtofs = ADX_SWAP16(HDR(data)->dtofs) + ADX_DTOFS_BASE;
    pos = ADX_DTOFS_BASE;
    *enc = data[pos++];
    *blklen = data[pos++];
    *bps = data[pos++];
    *nch = data[pos++];
    *sfreq = ADX_SWAP32(*(const Sint32 *)(data + pos));
    pos += 4;
    *total = ADX_SWAP32(*(const Sint32 *)(data + pos));
    *blksmpl = (*blklen - 2) * 8 / *bps;
    return 0;
}

Sint32 ADX_DecodeInfoExADPCM2(const Sint8 *hdr, Sint32 hdrsize, Sint16 *cof)
{
    Sint32 dtofs;
    Uint16 mark;

    if (hdrsize < ADX_HDR_COF_LEN) {
        return -1;
    }
    mark = ADX_SWAP16(HDR(hdr)->mark);
    if (mark != ADX_MARK) {
        return -2;
    }
    dtofs = ADX_SWAP16(HDR(hdr)->dtofs);
    if (dtofs < ADX_HDR_COF_LEN - ADX_DTOFS_BASE) {
        return -1;
    }
    *cof = ADX_SWAP16(HDR(hdr)->cof);
    return 0;
}

Sint32 ADX_DecodeInfoExLoop(const Sint8 *hdr, Sint32 hdrsize, Sint32 *ins_nsmpl,
                            Sint16 *nloop, Sint16 *type, Sint32 *start_pos,
                            Sint32 *start_ofst, Sint32 *end_pos,
                            Sint32 *end_ofst)
{
    /* @hack spelling: ADX_HDR_LOOP_LEN through len, which the data's offset
     * then reuses, where the constant in the test and the offset in a local
     * of its own would do */
    Sint32 len;
    Uint16 mark;

    *nloop = 0;
    len = ADX_HDR_LOOP_LEN;
    if (hdrsize < len) {
        return -1;
    }
    mark = ADX_SWAP16(HDR(hdr)->mark);
    if (mark != ADX_MARK) {
        return -2;
    }
    len = ADX_SWAP16(HDR(hdr)->dtofs);
    if (len < ADX_HDR_LOOP_LEN - ADX_DTOFS_BASE) {
        return -1;
    }
    *ins_nsmpl = ADX_SWAP16(HDR(hdr)->ins_nsmpl);
    *nloop = ADX_SWAP16(HDR(hdr)->nloop);
    if (*nloop != 1) {
        return -2;
    }
    *type = ADX_SWAP16(HDR(hdr)->type);
    *start_pos = ADX_SWAP32(HDR(hdr)->start_pos);
    *start_ofst = ADX_SWAP32(HDR(hdr)->start_ofst);
    *end_pos = ADX_SWAP32(HDR(hdr)->end_pos);
    *end_ofst = ADX_SWAP32(HDR(hdr)->end_ofst);
    return 0;
}
