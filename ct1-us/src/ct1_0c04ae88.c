/* @unit 0C04AE88-0C04C328 @data 0C0C21C4-0C0C22CC -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C04AE88-0C04C328: recording and playing back a drive, the drives of the demo and the ending, which course parts they load,
 * the course tables. */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    int frame;
    int camera_only;
    int car;
    int camera;
    int point;
    int b;
    int c;
    int d;
} REPLAYCHANGE;

typedef struct {
    char pad0[40];
    int f40, f44;
    char pad48[36];
    int f84;
    char pad88[20];
    int f108, f112, f116;
    VEC3 pos;
    char pad132[0x338];
} CARDATA;

typedef struct {
    char pad0[27];
    char f27, f28, f29, f30, f31, f32;
} PAD;

typedef struct {
    int type;
    CARDATA data;
} REPLAYCAR;

typedef struct {
    float x, y, z;
    unsigned int flags;
    int random;
} REPLAYDATA;

typedef struct {
    char pad0[0x18];
    float height;
    int kind;
} COLLISION;

typedef struct {
    int spline;
    int *count;
    int *flag;
} COURSETABLE;

typedef struct {
    COURSETABLE *table;
    int second;
} COURSESET;

extern int D_0c1ebf2c;
extern int D_0c1ebf54;
extern PAD D_0c1ebf6c;
extern float D_0c1ec014, D_0c1ec018, D_0c1ec01c;
extern int D_0c2a3f5c;
extern int D_0c2a3f60;
extern int D_0c2a2b10;
extern int D_0c0f18dc;
extern int D_0c0f18e4;
extern int D_0c176e48;
extern int D_0c1ec05c;
extern int D_0c2a2b14;
extern int D_0c177208;
extern int D_0c1ebf5c;
extern int D_0c0f18ec;
extern int D_0c0f18e8;
extern int D_0c0f18e0;
extern int D_0c2a3f64;
extern VEC3 *D_0c29f7e8;
extern VEC3 *D_0c2a3f6c;
extern REPLAYCAR *D_0c2a3f68;
extern CARDATA D_0c176e4c[];
extern REPLAYCHANGE D_0c0f18f0[], D_0c0f1df0[], D_0c0f22f0[], D_0c0f27f0[];
extern COURSESET D_0c0c718c[];
extern COURSETABLE *D_0c2a4350;
extern int D_0c2a4354;
extern int D_0c0f3030[], D_0c0f3048[], D_0c0f3058[], D_0c0f3064[], D_0c0f3070[], D_0c0f308c[], D_0c0f30a4[], D_0c0f30c8[], D_0c0f30d8[], D_0c0f30e0[], D_0c0f30ec[], D_0c0f3100[], D_0c0f3108[], D_0c0f3114[], D_0c0f3128[], D_0c0f313c[], D_0c0f3148[], D_0c0f3158[], D_0c0f3168[], D_0c0f3174[], D_0c0f317c[], D_0c0f318c[], D_0c0f31a0[], D_0c0f31b4[], D_0c0f31c4[], D_0c0f31dc[], D_0c0f31ec[], D_0c0f31f8[], D_0c0f3200[], D_0c0f3210[], D_0c0f321c[], D_0c0f322c[], D_0c0f3238[], D_0c0f3244[], D_0c0f3254[], D_0c0f3268[];

extern int extRand(void);
extern int nlRand(void);
extern int CheckKyakuArea(VEC3 *pos, int no);
extern void nlSubVector(VEC3 *a, VEC3 *b);
extern void nlAddVector(VEC3 *a, VEC3 *b);
extern void nlScaleUnitVector(VEC3 *a, VEC3 *b, float scale);
extern COLLISION *GetCollision2D(VEC3 *pos, float height);
extern void gdc_CourseReq(int no, int a, int b);

typedef struct {
    int on;
    int trigger;
} KEYS;

typedef struct {
    char pad0[17];
    unsigned char f17, f18;
} GAMEDATA;

extern char D_0c0c2088[];
extern int D_0c0f18d0, D_0c0f18d4, D_0c0f18d8;
extern int D_0c0f3274, D_0c0f3278, D_0c0f327c, D_0c0f3280, D_0c0f3284, D_0c0f3288, D_0c0f328c;
extern char D_0c1ec07c;
extern int D_0c2aa4a8, D_0c2a2b18, D_0c1ebf60, D_0c1ec050;
extern VEC3 D_0c1775c0;
extern GAMEDATA D_0c176744;
extern KEYS D_0c1ebfa0[];
extern int D_0c5acfb0;

extern int getGoiToolFlag(int mask);
extern void gdc_CoursePointLoadReq(VEC3 pos, float range);
extern void SetAdvCamera(VEC3 *pos, int camera);
extern void camSetMode(int mode);
extern void camSnapToCar(int no);
extern void Initialize_Replay_Part(void);
extern void EndPsg_ClearIpBuff(void);
extern int EndPsg_Start(int type, int b, int c, int d);
extern void setReplayType(int type);
extern void nlLocate(int x, int y);
extern void nlPrintf(char *fmt, ...);
extern void nlPushUnitMatrix(void);
extern void nlSetTranslate(VEC3 *pos);
extern void nlRotateAY(int ang);
extern void nlObjPutUseViewMatrix(int *model);
extern void nlPopMatrix(int n);

#define REPLAYBUFFER ((REPLAYDATA *)0x0c30c000)

int replay(int mode)
{
    REPLAYCHANGE *change;
    REPLAYDATA *data;
    int result;
    int no;

    if (mode == 0) return D_0c2a3f5c;
    data = &REPLAYBUFFER[D_0c2a3f60];
    if (mode != 5) {
        D_0c2a3f5c = mode;
    } else if (D_0c2a3f5c == 1) {
        D_0c2a3f60 = 0;
    } else if (D_0c2a3f5c == 3 || D_0c2a3f5c == 4) {
        if (D_0c2a3f60 < D_0c0f18dc) {
            D_0c1ec014 = data->x;
            D_0c1ec018 = data->y;
            D_0c1ec01c = data->z;
            if ((short)(data->flags >> 16) & 0x20) D_0c1ebf6c.f27 = 1;
            else D_0c1ebf6c.f27 = 0;
            if ((short)(data->flags >> 16) & 0x10) D_0c1ebf6c.f28 = 1;
            else D_0c1ebf6c.f28 = 0;
            if (data->flags & 0x20) D_0c1ebf6c.f31 = 1;
            else D_0c1ebf6c.f31 = 0;
            if (data->flags & 0x10) D_0c1ebf6c.f32 = 1;
            else D_0c1ebf6c.f32 = 0;
            if (extRand() != data->random) ;
            D_0c2a3f60++;
        }
    } else if (D_0c2a3f5c == 2) {
        result = 0;
        if (D_0c1ebf54 == 1 && D_0c2a2b10 == 0) {
            if (D_0c2a3f60 == 0) {
                D_0c0f18e0 = -1;
                D_0c0f18e4 = 180;
                D_0c0f18e8 = -1;
            }
            no = D_0c0f18e0;
            if (no < 0) {
                result = 1;
            }
            if (no >= 11) {
                result = 2;
            } else if (D_0c0f18e4 == 0) {
                if (D_0c0f18e8 != -1 && CheckKyakuArea(&D_0c176e4c[0].pos, D_0c0f18e8)) {
                    if (++D_0c0f18e0 >= 11) {
                        result = 2;
                    } else {
                        if (D_0c1ebf2c == 0) {
                            change = D_0c0f22f0 + D_0c0f18e0;
                        } else {
                            change = D_0c0f27f0 + D_0c0f18e0;
                        }
                        change->frame = D_0c2a3f60;
                        change->camera_only = 0;
                        change->car = D_0c0f18e0 + 40;
                        change->camera = 4;
                        change->point = D_0c0f18e0 + 23;
                        change->b = D_0c0f18e8;
                        change->c = nlRand() % 3;
                        change->d = 12345;
                        D_0c2a3f68[change->car].type = D_0c177208;
                        D_0c2a3f68[change->car].data = D_0c176e4c[0];
                        D_0c0f18e4 = 300;
                        D_0c0f18e8 = -1;
                        result = 0;
                    }
                } else {
                    result = 2;
                }
            } else {
                D_0c0f18e4--;
            }
        }
        if (D_0c2a3f60 < D_0c0f18dc && result == 0) {
            data->x = D_0c1ec014;
            data->y = D_0c1ec018;
            data->z = D_0c1ec01c;
            data->flags = 0;
            if (D_0c1ebf6c.f27) data->flags |= 0x200000;
            if (D_0c1ebf6c.f28) data->flags |= 0x100000;
            if (D_0c1ebf6c.f31) data->flags |= 0x20;
            if (D_0c1ebf6c.f32) data->flags |= 0x10;
            data->random = extRand();
            D_0c2a3f60++;
        } else if (result == 1) {
            D_0c2a3f60++;
        }
    }
    return D_0c2a3f5c;
}

VEC3 getReplayPoint(void)
{
    VEC3 point;

    point = D_0c29f7e8[D_0c2a3f64];
    return point;
}

void cycleAdvCheck(void)
{
    if (D_0c177208 >= 4) {
        D_0c2a2b14 = 2;
        D_0c1ebf5c = 1;
    } else {
        D_0c2a2b14 = 0;
    }
}

int getKyakuOffFlag(void)
{
    return D_0c0f18ec;
}

void getReplayGetOffNo(int no)
{
    D_0c0f18e8 = no;
}

void getReplayPassenger(int point, int b, int c, int d, VEC3 *pos)
{
    VEC3 p;
    COLLISION *col;
    REPLAYCHANGE *change;

    if (D_0c0f18e0 < 11) {
        if (D_0c1ebf2c == 0) change = &D_0c0f22f0[D_0c0f18e0];
        else change = &D_0c0f27f0[D_0c0f18e0];
        change->point = point;
        change->b = b;
        change->c = c;
        change->d = d;
        p = *pos;
        p.y = D_0c176e4c[0].pos.y;
        nlSubVector(&p, &D_0c176e4c[0].pos);
        nlScaleUnitVector(&p, &p, 50.0f);
        nlAddVector(&p, &D_0c176e4c[0].pos);
        col = GetCollision2D(&p, 10.0f);
        if (col->kind != -1 && p.y < col->height) p.y = col->height;
        p.y += 4.0f;
        D_0c2a3f6c[b] = p;
    }
}

int getReplayChangePos(int type, int no, VEC3 *pos)
{
    REPLAYCHANGE *change;
    int max;

    if (type == 1) {
        change = D_0c0f18f0;
        max = 40;
    } else if (type == 2) {
        change = D_0c0f1df0;
        max = 40;
    } else if (type == 3) {
        if (D_0c1ebf2c == 0) change = D_0c0f22f0;
        else change = D_0c0f27f0;
        max = 40;
    }
    if (no > max) return 0;
    *pos = D_0c2a3f68[change[no].car].data.pos;
    return 1;
}

void gdc_CourseAdvLoadSub(int *list, int a)
{
    while (*list != -1) {
        gdc_CourseReq(*list++, a, 0);
    }
}

void gdc_CourseAdvLoadReq(int data, REPLAYCHANGE *change, int no)
{
    VEC3 pos;

    D_0c176e48 = 1;
    if (D_0c1ebf2c == 0) {
        switch (no) {
        case 6:
            if (D_0c1ec05c >= change->frame - 60) {
                gdc_CourseAdvLoadSub(D_0c0f3048, 1);
            }
            if (D_0c1ec05c >= change->frame - 90) {
                gdc_CourseAdvLoadSub(D_0c0f3030, 0);
            }
            break;
        case 9:
            if (D_0c1ec05c >= change->frame - 120) {
                gdc_CourseAdvLoadSub(D_0c0f3058, 0);
                gdc_CourseAdvLoadSub(D_0c0f3064, 1);
            }
            break;
        case 10:
            if (D_0c1ec05c >= change->frame - 195) {
                D_0c176e48 = -1;
                gdc_CourseAdvLoadSub(D_0c0f3070, 0);
                gdc_CourseAdvLoadSub(D_0c0f308c, 1);
            }
            break;
        case 11:
            if (D_0c1ec05c >= change->frame - 160) {
                D_0c176e48 = -1;
                gdc_CourseAdvLoadSub(D_0c0f30a4, 0);
            }
            if (D_0c1ec05c >= change->frame - 90) {
                gdc_CourseAdvLoadSub(D_0c0f30c8, 0);
            }
            break;
        case 12:
            if (D_0c1ec05c < change->frame - 150) {
                D_0c176e48 = 2;
            }
            if (D_0c1ec05c >= change->frame - 60) {
                gdc_CourseAdvLoadSub(D_0c0f30d8, 0);
                gdc_CourseAdvLoadSub(D_0c0f30e0, 1);
            }
            break;
        case 21:
            if (D_0c1ec05c >= change->frame - 120) {
                gdc_CourseAdvLoadSub(D_0c0f30ec, 0);
                gdc_CourseAdvLoadSub(D_0c0f3100, 1);
            }
            break;
        case 23:
            if (D_0c1ec05c >= change->frame - 60) {
                gdc_CourseAdvLoadSub(D_0c0f3108, 0);
            }
            break;
        case 24:
            if (D_0c1ec05c >= change->frame - 60) {
                gdc_CourseAdvLoadSub(D_0c0f3114, 0);
            }
            break;
        case 25:
            if (D_0c1ec05c >= change->frame - 60) {
                gdc_CourseAdvLoadSub(D_0c0f3128, 0);
                gdc_CourseAdvLoadSub(D_0c0f313c, 1);
            }
            break;
        case 27:
            if (D_0c1ec05c >= change->frame - 60) {
                gdc_CourseAdvLoadSub(D_0c0f3148, 0);
                gdc_CourseAdvLoadSub(D_0c0f3158, 1);
            }
            break;
        case 28:
            if (D_0c1ec05c >= change->frame - 120) {
                gdc_CourseAdvLoadSub(D_0c0f3168, 0);
            }
            break;
        }
    } else switch (D_0c1ebf2c) {
    case 1:

        switch (no) {
        case 4:
            if (D_0c1ec05c >= change->frame - 180) {
                D_0c176e48 = -1;
                gdc_CourseAdvLoadSub(D_0c0f3174, 0);
                gdc_CourseAdvLoadSub(D_0c0f317c, 1);
            }
            if (D_0c1ec05c >= change->frame - 120) {
                gdc_CourseAdvLoadSub(D_0c0f318c, 0);
                gdc_CourseAdvLoadSub(D_0c0f31a0, 1);
            }
            break;
        case 5:
            if (D_0c1ec05c >= change->frame - 40) {
                D_0c176e48 = -1;
            }
            break;
        case 7:
            if (D_0c1ec05c >= change->frame - 60) {
                gdc_CourseAdvLoadSub(D_0c0f31b4, 0);
            }
            break;
        case 9:
            if (D_0c1ec05c >= change->frame - 60) {
                gdc_CourseAdvLoadSub(D_0c0f31c4, 0);
                gdc_CourseAdvLoadSub(D_0c0f31dc, 1);
            }
            break;
        case 10:
            if (D_0c1ec05c >= change->frame - 30) {
                gdc_CourseAdvLoadSub(D_0c0f31ec, 1);
            }
            break;
        case 14:
            if (D_0c1ec05c >= change->frame - 60) {
                gdc_CourseAdvLoadSub(D_0c0f31f8, 0);
                gdc_CourseAdvLoadSub(D_0c0f3200, 1);
            }
            break;
        case 18:
            if (D_0c1ec05c >= change->frame - 60) {
                gdc_CourseAdvLoadSub(D_0c0f3210, 0);
                gdc_CourseAdvLoadSub(D_0c0f321c, 1);
            }
            break;
        case 21:
            if (D_0c1ec05c >= change->frame - 60) {
                D_0c176e48 = -1;
                gdc_CourseAdvLoadSub(D_0c0f322c, 0);
                gdc_CourseAdvLoadSub(D_0c0f3238, 1);
            }
            break;
        case 30:
            if (D_0c1ec05c >= change->frame - 90) {
                gdc_CourseAdvLoadSub(D_0c0f3244, 0);
            }
            break;
        case 31:
            if (D_0c1ec05c >= change->frame - 60) {
                gdc_CourseAdvLoadSub(D_0c0f3254, 0);
                gdc_CourseAdvLoadSub(D_0c0f3268, 1);
            }
            break;
        }
    }
}

/* the camera and car changes of a recorded drive, played at their frames; with tool switch 2000 on, the editor for the recordings.
 * -2 keeps the car and the scene flag, -1 puts them back; 1 and 2 are the demo drives, 3 the ending */
int replayChangeControl(int mode)
{
    char title[2][32] = {"replayADV ", "recCarData"};
    int lines[2] = {5, 3};
    REPLAYCHANGE *change;
    int max;
    int key;
    int point;
    int i;

    if (mode == -2) {
        D_0c0f3274 = D_0c177208;
        D_0c0f3278 = D_0c1ec07c = 1;
        return;
    } else if (mode == -1) {
        D_0c177208 = D_0c0f3274;
        D_0c1ec07c = D_0c0f3278;
        D_0c2a3f60 = D_0c1ec05c = 0;
        D_0c0f327c = 0;
        return;
    } else if (mode == 1) {
        change = D_0c0f18f0;
        max = 40;
    } else if (mode == 2) {
        change = D_0c0f1df0;
        max = 40;
    } else if (mode == 3) {
        if (D_0c1ebf2c == 0) change = D_0c0f22f0;
        else change = D_0c0f27f0;
        max = 40;
    }
    if (D_0c2a2b10 == 1 && D_0c0f327c > 0 && D_0c0f327c <= 11) D_0c0f18ec = 1;
    else D_0c0f18ec = 0;
    if (getGoiToolFlag(0x2000) == 0) {
        if (D_0c0f18d0 & 1) {
            if (D_0c2a3f60 == 0) D_0c0f18d4 = 1;
            return 0;
        }
        if (D_0c2a3f60 == 0) D_0c1ec05c = 0;
        if (D_0c0f327c == 0 && D_0c2a2b10 == 1 && ((D_0c2aa4a8 == 0 ? 1 : 0) || D_0c2aa4a8 == 10)) D_0c176e4c[0].f84 = 1;
        change += D_0c0f327c;
        if (D_0c2a2b10 == 1) {
            D_0c176e48 = 3;
            if (D_0c1ec05c >= change->frame - 200) {
                VEC3 *pos = &D_0c2a3f6c[change->b];

                if (D_0c0f327c == 11) gdc_CoursePointLoadReq(*pos, 850.0f);
                else gdc_CoursePointLoadReq(*pos, 450.0f);
            }
            if (D_0c1ec05c >= change->frame - 150) {
                VEC3 *pos = &D_0c2a3f6c[change->b];

                if (D_0c0f327c == 11) gdc_CoursePointLoadReq(*pos, 1700.0f);
                else gdc_CoursePointLoadReq(*pos, 900.0f);
            }
        } else {
            gdc_CourseAdvLoadReq((int)D_0c2a3f68, change, D_0c0f327c);
        }
        if (D_0c1ec05c >= change->frame) {
            D_0c0f327c++;
            if (change->camera_only == 1) {
                if (change->camera == 0) {
                    SetAdvCamera(&D_0c1775c0, 0);
                    camSetMode(0);
                } else {
                    SetAdvCamera(&D_0c1775c0, change->camera);
                }
            } else {
                D_0c2a3f60 = change->frame;
                if (D_0c2a2b10 == 0) {
                    if (D_0c2a2b14 == 0) D_0c177208 = D_0c2a3f68[change->car].type;
                    else D_0c177208 = D_0c2a3f68[change->car].type + 4;
                }
                D_0c1ec07c = 1;
                {
                    void (*init)(void) = Initialize_Replay_Part;
                    init();
                }
                {
                int keep[5];
                keep[0] = D_0c176e4c[0].f40;
                keep[1] = D_0c176e4c[0].f44;
                keep[2] = D_0c176e4c[0].f108;
                keep[3] = D_0c176e4c[0].f112;
                keep[4] = D_0c176e4c[0].f116;
                D_0c176e4c[0] = D_0c2a3f68[change->car].data;
                D_0c176e4c[0].f40 = keep[0];
                D_0c176e4c[0].f44 = keep[1];
                D_0c176e4c[0].f108 = keep[2];
                D_0c176e4c[0].f112 = keep[3];
                D_0c176e4c[0].f116 = keep[4];
                }
                camSnapToCar(0);
                if (change->camera == 0) {
                    SetAdvCamera(&D_0c1775c0, 0);
                    camSetMode(0);
                } else if (change->camera == -1) {
                    SetAdvCamera(&D_0c1775c0, 0);
                    camSetMode(6);
                } else {
                    VEC3 *table = D_0c2a3f6c;

                    SetAdvCamera(&table[change->b], change->camera);
                }
                if (change->point >= 23) {
                    EndPsg_ClearIpBuff();
                    if (D_0c1ebf54 != 0) {
                        EndPsg_Start(change->point, change->b, change->c, change->d);
                    } else {
                        point = change->point;
                        if (D_0c0f327c == 6) point += D_0c176744.f18;
                        else if (D_0c0f327c == 22) point += D_0c176744.f17;
                        else point += nlRand() % 31;
                        EndPsg_Start(point, change->b, change->c, change->d);
                    }
                }
                return 1;
            }
        }
    } else {
        if (D_0c2a2b18 < 30) key = D_0c1ebfa0[0].trigger;
        else key = D_0c1ebfa0[0].on;
        D_0c0f328c += ((key & 0x80) && D_0c0f328c < 1) - ((key & 0x40) && D_0c0f328c > 0);
        if (D_0c0f328c == 0) {
            D_0c0f3288 += ((key & 0x20) && D_0c0f3288 < lines[D_0c0f3284] - 1) - ((key & 0x10) && D_0c0f3288 > 0);
        } else {
            switch (D_0c0f3284) {
            case 0:
                switch (D_0c0f3288) {
                case 0:
                    D_0c0f3284 += ((key & 0x10) && D_0c0f3284 < 1) - ((key & 0x20) && D_0c0f3284 > 0);
                    break;
                case 1:
                    D_0c0f327c += ((key & 0x10) && D_0c0f327c < max - 1) - ((key & 0x20) && D_0c0f327c > 0);
                    break;
                case 2:
                    change[D_0c0f327c].camera_only += ((key & 0x10) && change[D_0c0f327c].camera_only < 1) - ((key & 0x20) && change[D_0c0f327c].camera_only > 0);
                    break;
                case 3:
                    {
                        REPLAYCHANGE *now = &change[D_0c0f327c];

                        now->car += ((key & 0x10) && now->car < 59) - ((key & 0x20) && now->car > 0);
                    }
                    break;
                case 4:
                    change[D_0c0f327c].frame += ((key & 0x10) && change[D_0c0f327c].frame < D_0c0f18dc - 1) - ((key & 0x20) && change[D_0c0f327c].frame > 0);
                    break;
                }
                break;
            case 1:
                switch (D_0c0f3288) {
                case 0:
                    D_0c0f3284 += ((key & 0x10) && D_0c0f3284 < 1) - ((key & 0x20) && D_0c0f3284 > 0);
                    break;
                case 1:
                    D_0c177208 += ((key & 0x10) && D_0c177208 < 7) - ((key & 0x20) && D_0c177208 > 0);
                    break;
                case 2:
                    D_0c0f3280 += ((key & 0x10) && D_0c0f3280 < 59) - ((key & 0x20) && D_0c0f3280 > 0);
                    if (D_0c1ebfa0[0].trigger & 0x10000) {
                        D_0c2a3f68[D_0c0f3280].type = D_0c177208;
                        D_0c2a3f68[D_0c0f3280].data = D_0c176e4c[0];
                    }
                    break;
                }
                break;
            }
        }
        if ((D_0c1ebfa0[0].trigger & 0x200) || (D_0c1ebfa0[0].trigger & 0x20000)) {
            if (D_0c0f3284 == 0) {
                if (mode == 1) setReplayType(1);
                else if (mode == 2) setReplayType(2);
                D_0c2a3f60 = change[D_0c0f327c].frame;
                D_0c1ec05c = D_0c2a3f60;
                D_0c177208 = D_0c2a3f68[change[D_0c0f327c].car].type;
            } else if (D_0c0f3284 == 1) {
                setReplayType(0);
                D_0c2a3f60 = D_0c1ec05c = 0;
            }
            D_0c1ec07c = 1;
            if (D_0c1ebfa0[0].trigger & 0x200) replay(3);
            else replay(2);
            {
                void (*init)(void) = Initialize_Replay_Part;

                init();
            }
            if (D_0c0f3284 == 0) {
                {
                int keep[5];
                keep[0] = D_0c176e4c[0].f40;
                keep[1] = D_0c176e4c[0].f44;
                keep[2] = D_0c176e4c[0].f108;
                keep[3] = D_0c176e4c[0].f112;
                keep[4] = D_0c176e4c[0].f116;
                D_0c176e4c[0] = D_0c2a3f68[change[D_0c0f327c].car].data;
                D_0c176e4c[0].f40 = keep[0];
                D_0c176e4c[0].f44 = keep[1];
                D_0c176e4c[0].f108 = keep[2];
                D_0c176e4c[0].f112 = keep[3];
                D_0c176e4c[0].f116 = keep[4];
                }
            }
            SetAdvCamera(&D_0c1775c0, 0);
            camSetMode(0);
            return 1;
        }
        if (D_0c0f3284 == 0) {
            for (i = 0; i < max; i++) {
                if (D_0c2a3f60 == (&change[i])->frame - 1) if (change[i].camera_only == 0) {
                    replay(4);
                    camSetMode(6);
                }
            }
        }
        D_0c1ebf60--;
        nlLocate(30, 55);
        nlPrintf(" %s [%d]\n", title[D_0c0f3284], D_0c0f18d8);
        switch (D_0c0f3284) {
        case 0:
            nlPrintf("    changeNo.%d \n", D_0c0f327c);
            nlPrintf("  camChgOnly:%d \n", change[D_0c0f327c].camera_only);
            nlPrintf("  startCarNo:%d[carType:%d] \n", change[D_0c0f327c].car, D_0c2a3f68[change[D_0c0f327c].car].type);
            {
                int next;

                if (D_0c0f327c + 1 < max) next = change[D_0c0f327c + 1].frame;
                else next = D_0c0f18dc;
                nlPrintf("     frameNo:%d/%d(%d->%d) \n", D_0c2a3f60, D_0c2a3f60 - change[D_0c0f327c].frame, change[D_0c0f327c].frame, next);
            }
            break;
        case 1:
            nlPrintf("     carType:%d \n", D_0c177208);
            nlPrintf("      dataNo.%d(carType:%d) \n", D_0c0f3280, D_0c2a3f68[D_0c0f3280].type);
            nlPrintf("  Car_Data[]_size->%d \n", sizeof(CARDATA));
            break;
        }
        if (D_0c0f328c == 0 || (D_0c1ec050 & 8)) {
            nlLocate(30, D_0c0f3288 + 55);
            nlPrintf(D_0c0c2088);
        }
        nlPushUnitMatrix();
        nlSetTranslate(&D_0c2a3f6c[11]);
        nlRotateAY(D_0c1ec050 << 6);
        nlObjPutUseViewMatrix(&D_0c5acfb0);
        nlPopMatrix(1);
    }
    return 0;
}

void CourseTableSet(int no)
{
    D_0c2a4350 = D_0c0c718c[no].table;
    D_0c2a4354 = D_0c0c718c[no].second;
}

COURSETABLE *CourseTableGet(int no)
{
    return &D_0c2a4350[no];
}

int *CourseControlGet(int no)
{
    return D_0c2a4350[no].flag;
}

int CourseSplineGet(int no)
{
    return D_0c2a4350[no].spline;
}

int CourseSplineNumGet(int no)
{
    return *D_0c2a4350[no].count;
}

int CourseFlagGet(int no)
{
    return *D_0c2a4350[no].flag;
}
