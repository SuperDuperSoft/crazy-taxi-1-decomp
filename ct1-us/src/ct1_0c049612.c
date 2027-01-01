/* @unit 0C049612-0C04AE88 +r01 -round=zero -macsave=1 -extra=a=400 +align-long-pools */
/* Crazy Taxi 1 US 0C049612-0C04AE88: the Goi debug tool, second half of Sega's file: distance along a route, course map, light, camera, camera path and kind of replay.
   The first half is in ct1_0c048b80.c. +align-long-pools: this part starts 2 bytes past a longword. */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;
typedef struct { int no; VEC pos; } ENTRY;
typedef struct { int on, push; char pad[44]; } PAD;

extern char D_0c46bab8[];
extern void nlPushMatrix(void *);
extern void nlPopMatrix(int);
extern void nlTranslateV(VEC *);
extern void nlRotateAY(int);
extern void nlRotateAX(int);
extern void nlScale(float, float, float);
extern void nlObjPut(void *);
extern int abs(int);
extern int D_0c2a37ac;
extern ENTRY D_0c2a2b2c[200];
extern int D_0c2a37b0;
extern int D_0c2a37b4;
extern float D_0c2a37b8;
extern PAD D_0c1ebf6c[];
extern char D_0c0c20ac[];
extern char D_0c0c20c8[];
extern VEC D_0c2a3f80;
extern float D_0c2a3f8c;
extern VEC D_0c0a35e8;
extern VEC D_0c2a3f3c;
extern VEC D_0c1775c0;
extern unsigned short D_0c1775d8;
extern unsigned short D_0c1775da;
extern void nlCalcVector(VEC *, VEC *);
extern float nlLength(VEC *, VEC *);
extern float nlFastCos(int);
extern float nlFastSin(int);
extern void nlObjPutSetLightDirectionV(VEC *);
extern void nlObjPutSetGlobalAmbience(float);
extern void nlLocate(int, int);
extern void nlPrintf(char *, ...);
extern void nlSubVector(VEC *, VEC *);
extern void nlAddVector(VEC *, VEC *);
extern float nlScalor(VEC *);
extern void nlPushUnitMatrix(void);

typedef struct { float dist; unsigned short next[2]; unsigned short prev; } LINK;
typedef struct { VEC *point; int *num; LINK *link; } LINE;      /* one line of the course */

extern LINE *D_0c2a4350;

extern int D_0c2a2b18;          /* frames a key has been held */
extern int D_0c2a4354;          /* number of lines */
extern int D_0c2a3f70, D_0c2a3f74;      /* line and point of the course map */
extern int D_0c2a3f78, D_0c2a3f7c;      /* line and point of the single point */
extern int D_0c1ec050;          /* frame counter */
extern char D_0c5b4960[];
extern char D_0c0bfc00[];     /* names of the lines */
extern char D_0c0c208c[];
extern char D_0c0c209c[];
extern void nlTranslate(float, float, float);
extern void nlTranslateNV(VEC *);
extern void nlObjPutSetFadeColor(float, float, float);
extern void ResetFadeColor(void);
extern void nlObjPutUseViewMatrix(void *);

typedef struct { float m[4][4]; } MATRIX;
typedef struct { char pad[0x78]; VEC pos; char pad2[0x30]; MATRIX mtx; char pad3[0x3bc - 0xf4]; } OBJ;
typedef struct { int flag; VEC pos; VEC tgt; int time; } CAMDATA;
void goiToolCamera(int mode);
extern int getGoiToolSelect(int *);
extern void nlInvertMatrix(MATRIX *);
extern void nlLoadMatrix(MATRIX *);
extern void nlGetAverageVector(VEC *, VEC *, float, float, VEC *);
extern void TOANG(float, float, float, unsigned short *, unsigned short *);
extern CAMDATA D_0c2a37bc[60];
extern int D_0c0f18d8;          /* kind of replay */
extern int D_0c0f18dc;          /* its length */
extern int D_0c1ebf2c;
extern CAMDATA D_0c0a3600[], D_0c0b1700[];
extern int D_0c0f2cf0[], D_0c0f2e88[];
extern CAMDATA *D_0c2a3f68;
extern int *D_0c2a3f6c;
extern int D_0c2a3f48;
extern int D_0c2a3f4c;
extern int D_0c2a3f50;
extern int D_0c2a3f54;
extern OBJ D_0c2a3f90;
extern OBJ *D_0c29f7f0;
extern int D_0c2a2b20;
extern int D_0c0f3028;
extern float D_0c177624;
extern char D_0c0bfb80[][32];
extern char D_0c0bf800[][32];
extern char D_0c0c2088[];
extern char D_0c0c20dc[];
extern char D_0c0c20ec[];
extern char D_0c0c20fc[];
extern char D_0c0c210c[];
extern char D_0c0c2114[];
extern char D_0c0c2118[];
extern char D_0c0c212c[];
extern char D_0c0c2140[];
extern char D_0c0c2154[];
extern char D_0c0c2168[];
extern char D_0c0c217c[];

void goiToolPointEntry(int no, VEC *pos);
void goiToolCourseMap(int mode);
void goiToolCoursePoint(int mode);
void goiToolLight(int mode);

void DispVector(VEC *dir, VEC *pos, float scale, int type);

int getShortRootPoint(int from, int to, int num)
{
    int d = to - from;

    if (abs(d) <= (num - 1) >> 1) return d;
    else if (to > from) return to - from - num;
    return to - from + num;
}

int getRootDistance(VEC *point, int num, VEC *pos, int from, VEC *pos2, int to, float *dist)
{
    int d;
    VEC v;

    d = getShortRootPoint(from, to, num);
    if (abs(d) <= 1) {
        *dist = nlLength(pos, pos2);
    } else {
        if (d < 0) v = point[(to + 1) % num];
        else v = point[(to - 1) % num];
        v.x += pos->x - point[from].x;
        v.y += pos->y - point[from].y;
        v.z += pos->z - point[from].z;
        *dist = (float)(abs(d) - 1) * 300.0f + nlLength(&v, pos2);
    }
    return d;
}

void goiToolPointEntry(int no, VEC *pos)
{
    if (no < 0) {
        D_0c2a37ac = 0;
        return;
    }
    if (D_0c2a37ac >= 200) return;
    D_0c2a2b2c[D_0c2a37ac].no = no;
    D_0c2a2b2c[D_0c2a37ac].pos = *pos;
    D_0c2a37ac++;
}

void goiToolCourseMap(int mode)
{
    int i, j, num;
    VEC *point;
    float size, big, small;

    if (mode == 0) {
        D_0c2a3f70 = D_0c2a3f74 = 0;
        return;
    }
    if (D_0c2a2b18 < 30) {
        D_0c2a3f70 += ((D_0c1ebf6c[1].push & 16) && D_0c2a3f70 < D_0c2a4354 - 1) - ((D_0c1ebf6c[1].push & 32) && D_0c2a3f70 > 0);
    } else {
        D_0c2a3f70 += ((D_0c1ebf6c[1].on & 16) && D_0c2a3f70 < D_0c2a4354 - 1) - ((D_0c1ebf6c[1].on & 32) && D_0c2a3f70 > 0);
    }
    point = D_0c2a4350[D_0c2a3f70].point;
    num = *D_0c2a4350[D_0c2a3f70].num;
    if (D_0c2a2b18 < 30) {
        D_0c2a3f74 += ((D_0c1ebf6c[1].push & 128) && D_0c2a3f74 < num - 1) - ((D_0c1ebf6c[1].push & 64) && D_0c2a3f74 > 0);
    } else {
        D_0c2a3f74 += ((D_0c1ebf6c[1].on & 128) && D_0c2a3f74 < num - 1) - ((D_0c1ebf6c[1].on & 64) && D_0c2a3f74 > 0);
    }
    D_0c2a3f74 %= num;
    nlPushUnitMatrix();
    nlTranslate(0.0f, 0.0f, -10.0f);
    nlRotateAX(0x4000);
    if (D_0c1ebf6c[0].on & 8) {
        size = 0.0015f;
        nlScale(size, size, size);
        nlTranslateNV(&point[D_0c2a3f74]);
    } else {
        size = 0.0004f;
        nlScale(size, size, size);
    }
    small = 5.0f;
    big = 2.0f;
    for (i = 0; i < D_0c2a4354; i++) {
        if (D_0c2a3f70 >= 1 || i == D_0c2a3f70) {
            point = D_0c2a4350[i].point;
            num = *D_0c2a4350[i].num;
            if (i == D_0c2a3f70) nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
            for (j = 0; j < num; j += 5) {
                nlPushMatrix(0);
                nlTranslateV(&point[j]);
                nlScale(small, small, small);
                nlObjPut(D_0c5b4960);
                if (!(D_0c1ebf6c[0].on & 8)) if (j == D_0c2a3f74) if (!(D_0c1ec050 & 0x18)) {
                    nlTranslate(0.0f, 0.1f, 0.0f);
                    nlScale(big, big, big);
                    nlObjPut(D_0c5b4960);
                }
                nlPopMatrix(1);
                if (num > 3000) j += 2;
                if (num > 2000) j += 2;
                if (num > 1000) j += 2;
                if (num > 500) j += 2;
            }
            ResetFadeColor();
        }
    }
    nlPopMatrix(1);
    nlLocate(30, 40);
    nlPrintf(D_0c0c208c, D_0c2a3f70, D_0c0bfc00 + D_0c2a3f70 * 32);
    nlPrintf(D_0c0c209c, D_0c2a3f74, *D_0c2a4350[D_0c2a3f70].num);
}

void goiToolCoursePoint(int mode)
{
    int num;
    VEC *point;

    if (mode == 0) {
        D_0c2a3f78 = D_0c2a3f7c = 0;
        return;
    }
    if (D_0c2a2b18 < 30) {
        D_0c2a3f78 += ((D_0c1ebf6c[1].push & 16) && D_0c2a3f78 < D_0c2a4354 - 1) - ((D_0c1ebf6c[1].push & 32) && D_0c2a3f78 > 0);
    } else {
        D_0c2a3f78 += ((D_0c1ebf6c[1].on & 16) && D_0c2a3f78 < D_0c2a4354 - 1) - ((D_0c1ebf6c[1].on & 32) && D_0c2a3f78 > 0);
    }
    point = D_0c2a4350[D_0c2a3f78].point;
    num = *D_0c2a4350[D_0c2a3f78].num;
    if (D_0c2a2b18 < 30) {
        D_0c2a3f7c += ((D_0c1ebf6c[1].push & 128) && D_0c2a3f7c < num - 1) - ((D_0c1ebf6c[1].push & 64) && D_0c2a3f7c > 0);
    } else {
        D_0c2a3f7c += ((D_0c1ebf6c[1].on & 128) && D_0c2a3f7c < num - 1) - ((D_0c1ebf6c[1].on & 64) && D_0c2a3f7c > 0);
    }
    D_0c2a3f7c %= num;
    nlPushMatrix(0);
    nlTranslateV(&point[D_0c2a3f7c]);
    nlRotateAY(D_0c1ec050 << 10);
    nlScale(40.0f, 40.0f, 40.0f);
    nlRotateAX(0xC000);
    nlTranslate(0.0f, 0.0f, 0.1f);
    nlObjPutUseViewMatrix(D_0c46bab8);
    nlPopMatrix(1);
    nlLocate(30, 40);
    nlPrintf(D_0c0c208c, D_0c2a3f78, D_0c0bfc00 + D_0c2a3f78 * 32);
    nlPrintf(D_0c0c209c, D_0c2a3f7c, *D_0c2a4350[D_0c2a3f78].num);
}

void goiToolLight(int mode)
{
    VEC dir, pos;
    PAD *pad;
    int key;

    if (mode == 0) {
        D_0c2a37b0 = 0x2200;
        D_0c2a37b4 = 0x2900;
        D_0c2a37b8 = 0.65f;
    } else {

        if (D_0c1ebf6c[0].on & 4) {
            D_0c2a37b8 += (float)(((D_0c1ebf6c[0].on & 0x10) && D_0c2a37b8 < 1.0f) - ((D_0c1ebf6c[0].on & 0x20) && D_0c2a37b8 > 0.0f)) * 0.01f;
        } else {
            D_0c2a37b0 += (((D_0c1ebf6c[0].on & 0x10) != 0) - ((D_0c1ebf6c[0].on & 0x20) != 0)) * 128;
            D_0c2a37b4 += (((D_0c1ebf6c[0].on & 0x80) != 0) - ((D_0c1ebf6c[0].on & 0x40) != 0)) * 128;
            D_0c2a37b0 &= 0xFFFF;
            D_0c2a37b4 &= 0xFFFF;
        }
        dir.x = nlFastCos(D_0c2a37b0) * nlFastSin(D_0c2a37b4);
        dir.y = nlFastSin(D_0c2a37b0);
        dir.z = nlFastCos(D_0c2a37b0) * nlFastCos(D_0c2a37b4);
        nlObjPutSetLightDirectionV(&dir);
        nlObjPutSetGlobalAmbience(D_0c2a37b8);
        pos.x = 0.0f;
        pos.y = 20.0f;
        pos.z = -50.0f;
        DispVector(&dir, &pos, 1.0f, 1);
        nlLocate(30, 40);
        nlPrintf(D_0c0c20ac, D_0c2a37b0, D_0c2a37b4, D_0c2a37b8);
    }
}

#define RAD2ANG(r) ((int)((r) * 65536.0f / 6.28318531f + 0.5f) & 0xFFFF)

void goiToolCamera(int mode)
{
    VEC w, v;
    int key;


    if (mode == 0) {
        D_0c2a3f80 = D_0c0a35e8;
        D_0c2a3f8c = 0.0f;
    } else {
        D_0c2a3f80.y -= (float)((((key = D_0c1ebf6c[0].on) & 0x80) && D_0c2a3f80.y > -0.08f) - ((key & 0x40) && D_0c2a3f80.y < 0.08f)) * 0.004f;
        D_0c2a3f80.y *= 0.8f;
        D_0c2a3f80.x += (float)((((key = D_0c1ebf6c[0].on) & 0x20) && D_0c2a3f80.x < 0.06f) - ((key & 0x10) && D_0c2a3f80.x > -0.06f)) * 0.004f;
        D_0c2a3f80.x *= 0.8f;
        D_0c2a3f8c += (float)((((key = D_0c1ebf6c[0].on) & 4) && D_0c2a3f8c < 8.0f) - ((key & 2) && D_0c2a3f8c > -8.0f)) * 0.4f;
        D_0c2a3f8c *= 0.8f;
        v = D_0c2a3f3c;
        nlSubVector(&v, &D_0c1775c0);
        nlPushUnitMatrix();
        nlRotateAY(D_0c1775da + RAD2ANG(D_0c2a3f80.y));
        nlRotateAX(D_0c1775d8 + RAD2ANG(D_0c2a3f80.x));
        w.x = w.y = 0.0f;
        w.z = -D_0c2a3f8c;
        nlCalcVector(&w, &w);
        nlAddVector(&D_0c1775c0, &w);
        w.x = w.y = 0.0f;
        w.z = -nlScalor(&v);
        nlCalcVector(&w, &w);
        nlAddVector(&w, &D_0c1775c0);
        D_0c2a3f3c = w;
        nlPopMatrix(1);
        nlLocate(1, 50);
        nlPrintf(D_0c0c20c8, D_0c1775c0.x, D_0c1775c0.y, D_0c1775c0.z);
    }
}

/* editor for a path of up to 60 cameras.
   The lines with 0U and "while (0) ;" make no code: they give the compiler Sega's choice of registers. */
void goiToolCamData(int mode)
{
    int tmp;
    VEC tgt;
    VEC sTgt;
    VEC pos;
    VEC sPos;
    VEC prevTgt;
    MATRIX inv;
    int i;

    if (mode == 0) {
        goiToolCamera(0);
        D_0c2a3f4c = D_0c2a3f50 = D_0c2a3f54 = 0;
        D_0c2a3f48 = 1;
        D_0c2a3f3c = D_0c1775c0;
        D_0c2a3f3c.z += 10.0f;
        if (0U) { nlCalcVector(&pos, &pos); nlCalcVector(&pos, &pos); }
        while (0) ;
        for (i = 0; i < 60; i++) {
            D_0c2a37bc[i].flag = 0;
            D_0c2a37bc[i].pos = D_0c0a35e8;
            D_0c2a37bc[i].tgt = D_0c0a35e8;
            D_0c2a37bc[i].time = -1;
        }
        D_0c2a3f90 = *D_0c29f7f0;
        return;
    }

    if (D_0c2a2b20 == 0) {
        tmp = 1;
        if (getGoiToolSelect(&tmp) == 16) {
            tmp = 2;
            if (getGoiToolSelect(&tmp) == 0) {
                if (D_0c2a37bc[D_0c2a3f4c].flag & 1)
                  if (D_0c2a3f50 >= D_0c2a37bc[D_0c2a3f4c].time)
                    if (D_0c2a37bc[D_0c2a3f4c + 1].flag & 1) {
                    if (++D_0c2a3f4c >= 60) {
                        D_0c2a3f4c = 0;
                    }
                    D_0c2a3f50 = 0;
                }
            }
        }
    }

    inv = D_0c29f7f0->mtx;
    nlInvertMatrix(&inv);

    if (D_0c1ebf6c[1].push & 0x10) {
        if (++D_0c2a3f4c >= 60) {
            D_0c2a3f4c = 0;
        }
    } else if (D_0c1ebf6c[1].push & 0x20) {
        if (--D_0c2a3f4c < 0) {
            D_0c2a3f4c = 59;
        }
    }

    sPos = D_0c2a37bc[D_0c2a3f4c].pos;
    sTgt = D_0c2a37bc[D_0c2a3f4c].tgt;
    if (D_0c2a37bc[D_0c2a3f4c].flag & 8) {
        if (D_0c2a37bc[D_0c2a3f4c].flag & 16) {
            nlPushUnitMatrix();
            nlLoadMatrix(&D_0c29f7f0->mtx);
            nlCalcVector(&sPos, &sPos);
            nlCalcVector(&sTgt, &sTgt);
            nlPopMatrix(1);
        }
        nlAddVector(&sPos, &D_0c2a3f90.pos);
        nlAddVector(&sTgt, &D_0c2a3f90.pos);
    }

    if ((D_0c1ebf6c[1].push & 0x10) || (D_0c1ebf6c[1].push & 0x20)) {
        if ((D_0c1ebf6c[1].push & 0x20) && (D_0c2a37bc[D_0c2a3f4c].flag & 1)) {
            D_0c1775c0 = sPos;
            D_0c2a3f3c = sTgt;
        }
        D_0c2a3f50 = 0;
        D_0c2a3f48 = 1;
    }

    pos = D_0c1775c0;
    tgt = D_0c2a3f3c;
    if (D_0c2a37bc[D_0c2a3f4c].flag & 8) {
        nlSubVector(&pos, &D_0c2a3f90.pos);
        nlSubVector(&tgt, &D_0c2a3f90.pos);
        if (D_0c2a37bc[D_0c2a3f4c].flag & 16) {
            nlPushUnitMatrix();
            nlLoadMatrix(&inv);
            nlCalcVector(&pos, &pos);
            nlCalcVector(&tgt, &tgt);
            nlPopMatrix(1);
        }
    }

    switch (D_0c2a3f48) {
    case 1:
        if (D_0c1ebf6c[0].push & 8) {
            D_0c2a3f54 = 20;
        }
        if (D_0c2a3f54 != 0) {
            if (--D_0c2a3f54 == 0) {
                D_0c2a3f48++;
            }
            nlLocate(44, 41);
            nlPrintf(D_0c0c20dc);
            break;
        }
        {
            int cur = D_0c2a37bc[D_0c2a3f4c].flag;
            D_0c0f3028 += ((D_0c1ebf6c[0].push & 0x20) && D_0c0f3028 < 4) - ((D_0c1ebf6c[0].push & 0x10) && D_0c0f3028 > 0);
            if (D_0c1ebf6c[0].push & 0x80) {
                if (0U) D_0c2a37bc[D_0c2a3f4c].flag |= 1;
                switch (D_0c0f3028) {
                case 0:
                    D_0c2a37bc[D_0c2a3f4c].flag &= ~2;
                    D_0c2a37bc[D_0c2a3f4c].flag |= (cur + 2) & 2;
                    break;
                case 1:
                    D_0c2a37bc[D_0c2a3f4c].flag &= ~4;
                    D_0c2a37bc[D_0c2a3f4c].flag |= (cur + 4) & 4;
                    break;
                case 2:
                    if (D_0c2a37bc[D_0c2a3f4c].flag & 8) {
                        D_0c2a37bc[D_0c2a3f4c].flag &= ~8;
                        nlAddVector(&pos, &D_0c2a3f90.pos);
                        nlAddVector(&tgt, &D_0c2a3f90.pos);
                    } else {
                        D_0c2a37bc[D_0c2a3f4c].flag |= 8;
                        nlSubVector(&pos, &D_0c2a3f90.pos);
                        nlSubVector(&tgt, &D_0c2a3f90.pos);
                    }
                    break;
                case 3:
                    if (D_0c2a37bc[D_0c2a3f4c].flag & 16) {
                        D_0c2a37bc[D_0c2a3f4c].flag &= ~16;
                        nlPushUnitMatrix();
                        nlLoadMatrix(&D_0c29f7f0->mtx);
                    } else {
                        D_0c2a37bc[D_0c2a3f4c].flag |= 16;
                        nlPushUnitMatrix();
                        nlLoadMatrix(&inv);
                    }
                    nlCalcVector(&pos, &pos);
                    nlCalcVector(&tgt, &tgt);
                    nlPopMatrix(1);
                    break;
                case 4:
                    D_0c2a37bc[D_0c2a3f4c].flag &= ~32;
                    D_0c2a37bc[D_0c2a3f4c].flag |= (cur + 32) & 32;
                    break;
                }
                if (0U) D_0c2a37bc[D_0c2a3f4c].flag = 1;
                tmp = D_0c2a37bc[D_0c2a3f4c - 1].flag & 8;
                tmp ^= D_0c2a37bc[D_0c2a3f4c].flag & 8;
                if (tmp) {
                    D_0c2a37bc[D_0c2a3f4c].flag &= ~2;
                }
                if (!(D_0c2a37bc[D_0c2a3f4c].flag & 8) && (D_0c2a37bc[D_0c2a3f4c].flag & 16)) {
                    D_0c2a37bc[D_0c2a3f4c].flag &= ~16;
                    nlPushUnitMatrix();
                    nlLoadMatrix(&D_0c29f7f0->mtx);
                    nlCalcVector(&pos, &pos);
                    nlCalcVector(&tgt, &tgt);
                    nlPopMatrix(1);
                }
            }
        }
        break;
    case 2:
        if (D_0c1ebf6c[0].push & 8) {
            D_0c2a37bc[D_0c2a3f4c].pos = D_0c1775c0;
            D_0c2a37bc[D_0c2a3f4c].tgt = D_0c2a3f3c;
            if (D_0c2a37bc[D_0c2a3f4c].flag & 8) {
                nlSubVector(&D_0c2a37bc[D_0c2a3f4c].pos, &D_0c2a3f90.pos);
                nlSubVector(&D_0c2a37bc[D_0c2a3f4c].tgt, &D_0c2a3f90.pos);
                if (D_0c2a37bc[D_0c2a3f4c].flag & 16) {
                    nlPushUnitMatrix();
                    nlLoadMatrix(&inv);
                    nlCalcVector(&D_0c2a37bc[D_0c2a3f4c].pos, &D_0c2a37bc[D_0c2a3f4c].pos);
                    nlCalcVector(&D_0c2a37bc[D_0c2a3f4c].tgt, &D_0c2a37bc[D_0c2a3f4c].tgt);
                    nlPopMatrix(1);
                }
            }
            D_0c2a3f54 = 20;
        }
        if (D_0c2a3f54 != 0) {
            if (--D_0c2a3f54 == 0) {
                D_0c2a3f48++;
            }
            nlLocate(44, 41);
            nlPrintf(D_0c0c20ec);
            break;
        }
        if (0U) { nlCalcVector(&pos, &pos); nlCalcVector(&pos, &pos); nlCalcVector(&pos, &pos); }
        prevTgt = D_0c2a3f3c;
        goiToolCamera(1);
        pos = D_0c1775c0;
        tgt = D_0c2a3f3c;
        if (D_0c2a37bc[D_0c2a3f4c].flag & 4) {
            nlSubVector(&prevTgt, &tgt);
            nlSubVector(&pos, &prevTgt);
        }
        if (D_0c2a37bc[D_0c2a3f4c].flag & 8) {
            nlSubVector(&pos, &D_0c2a3f90.pos);
            nlSubVector(&tgt, &D_0c2a3f90.pos);
            if (D_0c2a37bc[D_0c2a3f4c].flag & 16) {
                nlPushUnitMatrix();
                nlLoadMatrix(&inv);
                nlCalcVector(&pos, &pos);
                nlCalcVector(&tgt, &tgt);
                nlPopMatrix(1);
            }
        }
        break;
    case 3:
        if (D_0c1ebf6c[0].push & 8) {
            D_0c2a37bc[D_0c2a3f4c].time = D_0c2a3f50;
            D_0c2a37bc[D_0c2a3f4c].flag |= 1;
            D_0c2a3f54 = 20;
        }
        if (D_0c2a3f54 != 0) {
            if (--D_0c2a3f54 == 0) {
                D_0c2a3f48 = 1;
            }
            nlLocate(44, 41);
            nlPrintf(D_0c0c20fc);
        }
        break;
    case 0:
        tmp = 2;
        if (getGoiToolSelect(&tmp) == 0 && (D_0c2a37bc[D_0c2a3f4c].flag & 2)) {
            float t = 1.0f / (float)(D_0c2a37bc[D_0c2a3f4c].time - D_0c2a3f50);
            nlGetAverageVector(&D_0c2a37bc[D_0c2a3f4c].pos, &pos, t, 1.0f - t, &pos);
            nlGetAverageVector(&D_0c2a37bc[D_0c2a3f4c].tgt, &tgt, t, 1.0f - t, &tgt);
        } else {
            pos = D_0c2a37bc[D_0c2a3f4c].pos;
            tgt = D_0c2a37bc[D_0c2a3f4c].tgt;
        }
        D_0c2a3f50++;
        break;

    }

    if (D_0c2a37bc[D_0c2a3f4c].flag & 8) {
        if (D_0c2a37bc[D_0c2a3f4c].flag & 16) {
            nlPushUnitMatrix();
            nlLoadMatrix(&D_0c29f7f0->mtx);
            nlCalcVector(&pos, &pos);
            nlCalcVector(&tgt, &tgt);
            nlPopMatrix(1);
        }
        nlAddVector(&pos, &D_0c29f7f0->pos);
        nlAddVector(&tgt, &D_0c29f7f0->pos);
    }
    if (D_0c2a37bc[D_0c2a3f4c].flag & 4) {
        tgt = D_0c29f7f0->pos;
    }
    if (D_0c2a37bc[D_0c2a3f4c].flag & 32) {
        float d = nlLength(&pos, &tgt);
        d -= 50.0f;
        if (d > 550.0f) {
            d = 550.0f;
        }
        if (d < 0.0f) {
            d = 0.0f;
        }
        D_0c177624 = ((550.0f - d) / 550.0f) * ((550.0f - d) / 550.0f) * 35.0f + 5.0f;
    } else {
        D_0c177624 = 46.0f;
    }
    D_0c1775c0 = pos;
    D_0c2a3f3c = tgt;
    nlSubVector(&tgt, &pos);
    TOANG(tgt.x, tgt.y, -tgt.z, &D_0c1775da - 1, &D_0c1775da);
    D_0c2a3f90 = *D_0c29f7f0;

    if (D_0c2a2b20 == 1) {
        if (D_0c2a3f48 == 1) {
            nlLocate(31, D_0c0f3028 + 42);
            if (D_0c1ec050 & 24) {
                nlPrintf(D_0c0c2088);
            }
        }
        nlLocate(30, 40);
        if (D_0c1ec050 & 16) {
            nlPrintf(D_0c0c210c, (char *)D_0c0bfb80 + D_0c2a3f48 * 32);
        } else {
            nlPrintf(D_0c0c2114);
        }
        nlPrintf(D_0c0c2118, D_0c2a3f4c, 60);
        nlPrintf(D_0c0c212c, D_0c0bf800[(D_0c2a37bc[D_0c2a3f4c].flag >> 1) & 1]);
        nlPrintf(D_0c0c2140, D_0c0bf800[(D_0c2a37bc[D_0c2a3f4c].flag >> 2) & 1]);
        nlPrintf(D_0c0c2154, D_0c0bf800[(D_0c2a37bc[D_0c2a3f4c].flag >> 3) & 1]);
        nlPrintf(D_0c0c2168, D_0c0bf800[(D_0c2a37bc[D_0c2a3f4c].flag >> 4) & 1]);
        nlPrintf(D_0c0c217c, D_0c0bf800[(D_0c2a37bc[D_0c2a3f4c].flag >> 5) & 1], D_0c177624);
    }
}

void setReplayType(int type)
{
    D_0c0f18d8 = type;
    if (D_0c0f18d8 == 1) D_0c0f18dc = 5400;
    else if (D_0c0f18d8 == 2) D_0c0f18dc = 5400;
    else if (D_0c0f18d8 == 3) D_0c0f18dc = 5400;
    else D_0c0f18dc = 5400;
    if (D_0c1ebf2c == 0) {
        D_0c2a3f68 = D_0c0a3600;
        D_0c2a3f6c = D_0c0f2cf0;
    } else {
        D_0c2a3f68 = D_0c0b1700;
        D_0c2a3f6c = D_0c0f2e88;
    }
}
