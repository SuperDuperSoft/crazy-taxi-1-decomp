/* @unit 0C06CB98-0C06D4AC @data 0C0D4DC4-0C0D4DE0 -macsave=1 -extra=a=400 -round=zero +r01 +tail=psgFileRest */
/* Crazy Taxi 1 US 0C06CB98-0C06D4AC: the event of a customer (Psg_Execute: waiting, riding, time is up, getting off), the customer of now,
 * and the table of frame states. Part of the same source file as ct1_0c06a3d4.c to ct1_0c06d5f4.c. */

typedef struct tagNLpoint3 { float x, y, z; } NLpoint3;
typedef struct { int x, y, z; } ANGLE;
typedef struct {                    /* 0xCC, one pose */
    NLpoint3 pos[5];
    ANGLE ang[12];                  /* 0x3c */
} tagFCVIPBUFFER;
typedef struct { int no; float time; } TRACK;
typedef struct {                    /* event of a waiting customer */
    int pad000[5];
    int *f014;                      /* 0x014 */
    char pad018[0x178 - 0x18];
    float vy;                       /* 0x178, the marker bounces */
    float y;                        /* 0x17c */
    unsigned short ang;             /* 0x180 */
    char pad182[0x194 - 0x182];
    float far;                      /* 0x194, 0 to 1: colour */
    int *f198;                      /* 0x198 */
} WAITING;
typedef struct tagPASSENGER {
    int chara;                      /* 0x000 */
    NLpoint3 pos;                   /* 0x004 */
    int f010;                       /* 0x010, direction */
    NLpoint3 dir;                   /* 0x014 */
    int state;                      /* 0x020 */
    int substate;                   /* 0x024 */
    int f028;                       /* 0x028, a place, a direction or a number */
    int f02c;                       /* 0x02c */
    int f030;                       /* 0x030 */
    int *f034;                      /* 0x034, motion: frames, joints, table of root places */
    float f038;                     /* 0x038, frame */
    tagFCVIPBUFFER fcv;             /* 0x03c */
    float f108;                     /* 0x108 */
    float f10c;                     /* 0x10c */
    int *f110;                      /* 0x110 */
    float f114;                     /* 0x114 */
    tagFCVIPBUFFER *f118;           /* 0x118 */
    float walkSpeed;                /* 0x11c */
    float runSpeed;                 /* 0x120 */
    TRACK *f124;                    /* 0x124, times of a model part */
    TRACK *f128;                    /* 0x128 */
    int f12c;                       /* 0x12c */
    int f130;                       /* 0x130 */
    NLpoint3 f134;                  /* 0x134 */
    int f140;                       /* 0x140 */
    WAITING *f144;                  /* 0x144 */
    unsigned int kind : 3;          /* 0x148, from the most significant bit */
    unsigned int motA : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;            /* side of the car */
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int b9 : 2;
    unsigned int b11 : 1;
    unsigned int b12 : 2;
    unsigned int b14 : 1;           /* the sound of this motion was sent */
    unsigned int b15 : 1;
    unsigned int b16 : 1;           /* moving over to the next motion */
    unsigned int b17 : 1;           /* standing */
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int b21 : 2;
    unsigned int b23 : 1;
    unsigned int b24 : 1;           /* the ride may go on */
    unsigned int b25 : 1;
    unsigned int b26 : 6;
    int f14c;                       /* 0x14c */
    unsigned int f150 : 32;         /* 0x150 */
    int rideon;                     /* 0x154 */
} tagPASSENGER;
typedef struct {
    char pad000[0x20];
    int hit;                        /* 0x020, bits: what the car ran into */
    char pad024[0x30];
    int driving;                    /* 0x054 */
    int small;                      /* 0x058 */
    char pad05c[0x1c];
    NLpoint3 pos;                   /* 0x078 */
    short f084;                     /* 0x084 */
    short dir;                      /* 0x086 */
    char pad088[0xb4 - 0x88];
    float mat[16];                  /* 0x0b4 */
    char pad0f4[0x15c - 0xf4];
    float speed;                    /* 0x15c */
    char pad160[0x198 - 0x160];
    short f198;                     /* 0x198 */
} CAR;
typedef struct { float up; ANGLE a, b; } SWING;    /* speeds of a seated customer */
typedef struct { char pad00[33]; char f21; char pad22[10]; unsigned char port; char pad2d[3]; } PAD;
extern CAR D_0c176e4c[];            /* Car_Data */
extern PAD D_0c1ebf6c[];
extern SWING D_0c2ab710[7];
extern int D_0c2aaa28;
extern unsigned char RideonCamFlag; /* one bit per customer: the camera has shown him getting on */
extern int CourseMode;
extern int MiniGame_No;
extern int D_0c1ec4b4;              /* time left */
extern int D_0c1ec4ec;
extern int D_0c1ec4f4;
int IsBoyFriend(int kind, int n);
void Drv_StartAction(int no, int a, int b);
void SetLandmark(int m);
void Start_Proposal(int no, int a, NLpoint3 pos);
void psgSetState(tagPASSENGER *p, int state, int a, int b);
void psgEnterState3(tagPASSENGER *p, int arg);
void Psg_SetPosPtr(tagPASSENGER *p, NLpoint3 *pos);
void psgFreeIpBuff(tagPASSENGER *p);
typedef struct {
    int f000;                       /* 0x000 */
    char pad004[0xc];
    int mode;                       /* 0x010 */
    char pad014[0x1d8 - 0x14];
    tagPASSENGER *psg;              /* 0x1d8 */
    char pad1dc[3];
    unsigned char f1df_0 : 1;       /* 0x1df */
    unsigned char f1df_1 : 1;
    unsigned char f1df_2 : 1;
    unsigned char f1df_3 : 1;
    unsigned char f1df_4 : 1;
    unsigned char f1df_5 : 1;
    unsigned char choin : 1;
    unsigned char f1df_7 : 1;
    NLpoint3 side, up, front;       /* 0x1e0, axes of the car */
    NLpoint3 pos;                   /* 0x204 */
} DRIVER;
typedef struct { int pad[8]; NLpoint3 pos; int pad2c[4]; int state, substate; } BOYFRIEND;
typedef void (*PsgFrameFunc)(tagPASSENGER *p);
typedef struct {                    /* a place of the stage: a stop or a goal */
    int state;                      /* 0x00 */
    NLpoint3 pos;                   /* 0x04 */
    int f10;
    float radius;                   /* 0x14 */
} PLACE;
typedef struct {
    int state;                      /* 0x00, 5: the taxi has stopped for the customer */
    int f04;
    NLpoint3 pos;                   /* 0x08 */
} STOP;
typedef struct {                    /* event of a customer */
    char pad000[0x14];
    STOP *stop;                     /* 0x014 */
    int f018;
    tagPASSENGER psg;               /* 0x01c */
    int step;                       /* 0x174 */
    char pad178[0x198 - 0x178];
    PLACE *goal;                    /* 0x198 */
} PSGEVENT;
extern DRIVER TaxiDriver;
extern BOYFRIEND *D_0c177254[5];
extern int D_0c1775e0;              /* camera */
extern int D_0c1ebf54;
extern int D_0c2aa4a8;
extern int D_0c2ab7dc[];
extern tagPASSENGER *D_0c2ab7f8;    /* the customer of now */
extern int D_0c2a6e00[];
extern int D_0c0e37dc;
extern int D_0c2a2b10;
extern float D_0c13dbdc, D_0c13dbe0, D_0c13dbe4, D_0c13dbe8;    /* stand-wait distances, far to near */
void psgFrame(tagPASSENGER *p);
float drvAccelDot(void);
void psgCallEnter(tagPASSENGER *p, int state, int arg);
void nlProjectScreen3D(NLpoint3 *pos, NLpoint3 *out);
void camRestore(void);
void camPlayScript(tagPASSENGER *p, int no);
void Start_Party_Remain_Voice(void);
void Start_Remain_Icon_Flash(void);
void Chat_Crush(tagPASSENGER *p, int n);
void psgTimeDispInit();
void psgTimeDispExec();
int psgRoadCheck(tagPASSENGER *p);
void psgFrameState0(tagPASSENGER *p);
void psgFrameState1(tagPASSENGER *p);
void psgFrameState2(tagPASSENGER *p);
void psgFrameState3(tagPASSENGER *p);
void psgFrameState4(tagPASSENGER *p);
void psgFrameState5(tagPASSENGER *p);
void psgFrameState6(tagPASSENGER *p);
void psgSetCurrent(tagPASSENGER *p);

void Psg_Execute(PSGEVENT *task, float dist)
{
    PSGEVENT *e = task;
    tagPASSENGER *p = &e->psg;
    NLpoint3 scr;
    float a;
    int n;

    switch (e->step) {
    case 0:                         /* placed: start waiting */
        if (p->f144 == 0)
            p->f144 = (WAITING *)task;
        psgSetState(p, 0, 0, 0);
        Psg_SetPosPtr(p, &e->stop->pos);
        break;
    case 1:                         /* waiting: hail the taxi as it comes near */
        nlProjectScreen3D(&p->pos, &scr);
        if (scr.x > 0.0f)
            p->b11 = 0;
        else
            p->b11 = 1;
        switch (p->state) {
        case 0:
            if (CourseMode == 2 && MiniGame_No == 8 && IsBoyFriend(p->chara, 0) == 0
                && D_0c177254[p->rideon % 5]->state == 4 && D_0c177254[p->rideon % 5]->substate == 2) {
                p->b18 = 1;
                Start_Proposal(p->rideon, 1, p->pos);
                return;
            }
            if ((e->stop->state != 4 && e->stop->state != 5) || (CourseMode == 2 && MiniGame_No == 8 && IsBoyFriend(p->chara, 0) == 0)) {
                if (D_0c13dbe8 > dist)
                    psgSetState(p, 1, (int)&e->stop->pos, 0);
                else if (D_0c13dbe4 > dist) {
                    if (p->substate != 2) {
                        p->substate = 2;
                        psgCallEnter(p, p->state, p->substate);
                    }
                } else if (D_0c13dbe0 > dist) {
                    if (p->substate != 1) {
                        p->substate = 1;
                        psgCallEnter(p, p->state, p->substate);
                    }
                } else if (D_0c13dbdc > dist) {
                    if (p->substate != 0) {
                        p->substate = 0;
                        psgCallEnter(p, p->state, p->substate);
                    }
                }
            }
            break;
        case 1:
            if (CourseMode == 2 && MiniGame_No == 8 && IsBoyFriend(p->chara, 0) == 0
                && D_0c177254[p->rideon % 5]->state == 4) {
                p->b18 = 1;
                Start_Proposal(p->rideon, 1, p->pos);
            }
            break;
        }
        if (e->stop->state == 5) {
            if (TaxiDriver.mode != 2) {
                if (D_0c1ebf54 == 1 && D_0c1775e0 != 9 && D_0c2a2b10 == 0) {
                    if (D_0c1775e0 == 10)
                        camRestore();
                    if (RideonCamFlag == 0 && !(CourseMode == 2 && MiniGame_No == 10) && !(CourseMode == 2 && MiniGame_No == 11)
                        && (!(CourseMode == 2 && MiniGame_No == 8) || (CourseMode == 2 && MiniGame_No == 8 && D_0c2a6e00[p->rideon] == 0))) {
                        camPlayScript(p, 0);
                        RideonCamFlag |= 1 << p->rideon;
                        if (CourseMode == 2 && MiniGame_No == 8)
                            D_0c2a6e00[p->rideon] = 1;
                    }
                }
            }
            if (p->state != 2) {
                D_0c2aaa28 |= 1;
                if (p->substate != 2) {
                    psgSetState(p, 2, 0, 0);
                    Drv_StartAction(2, (int)p, 0);
                    TaxiDriver.psg = p;
                    if (D_0c1ebf54 == 1) {
                        p->b23 = 1;
                        D_0c0e37dc = p->f140;
                        SetLandmark(0);
                    }
                }
            }
        }
        break;
    case 2:                         /* riding */
        if (p->state != 3) {
            p->f130 = 0;
            p->b7 = 1;
            TaxiDriver.f1df_5 = 1;
            D_0c2ab710[(char)p->rideon].up = 0.0f;
            D_0c2ab710[(char)p->rideon].a.x = 0;
            D_0c2ab710[(char)p->rideon].a.y = D_0c2ab710[(char)p->rideon].a.z = D_0c2ab710[(char)p->rideon].b.x = 0;
            D_0c2ab710[(char)p->rideon].b.y = D_0c2ab710[(char)p->rideon].b.z = 0;
            psgSetState(p, 3, (int)&D_0c2ab7dc, 0);
            SetLandmark(1);
            if (CourseMode == 2 && MiniGame_No == 14)
                Start_Party_Remain_Voice();
            if (D_0c1ebf54 == 1)
                psgTimeDispInit(p);
        } else {
            if (D_0c1ebf54 == 1)
                psgTimeDispExec(p);
            if (D_0c1ec4ec <= 0)
                p->b20 = 1;
            if (!p->b20) {
                if (D_0c1ec4ec >= D_0c1ec4f4) {
                    n = p->substate;
                    if (n == 13)
                        break;
                    if (n == 14)
                        break;
                    if (D_0c176e4c[0].hit) {
                        a = drvAccelDot();
                        if ((D_0c176e4c[0].hit & 0x7ffe) || (D_0c176e4c[0].hit & 0x80000000)) {
                            if (a < -6.0f) {
                                p->substate = 13;
                                psgEnterState3(p, p->substate);
                                Chat_Crush(p, 2);
                            } else if (a < -4.0f) {
                                p->substate = 13;
                                psgEnterState3(p, p->substate);
                                Chat_Crush(p, 1);
                            } else if (a < -2.0f)
                                Chat_Crush(p, 0);
                        } else {
                            if (D_0c176e4c[0].hit & 0x1f0000) {
                                p->substate = 14;
                                psgEnterState3(p, p->substate);
                                Chat_Crush(p, 0);
                            } else if (D_0c176e4c[0].hit & 0x20000) {
                                p->substate = 14;
                                psgEnterState3(p, p->substate);
                                Chat_Crush(p, 1);
                            }
                        }
                    } else if (p->substate == 12) {
                        ;
                    } else {
                        if (p->substate != 11 && D_0c2aa4a8 == 1) {
                            p->substate = 11;
                            psgEnterState3(p, 11);
                        } else if (p->substate == 11 && D_0c2aa4a8 != 1) {
                            p->substate = 12;
                            psgEnterState3(p, 12);
                        } else if (p->substate == 15 || p->b15) {
                            ;
                        } else if (p->substate != 11) {
                            if (p->substate != 12) {
                                if (p->substate != 1) {
                                    if (p->substate != 2) {
                                        if (p->substate != 3) {
                                            if ((p->f130 % 420 == 419 || p->b7 || (CourseMode != 2 && D_0c1ebf54 == 1 && D_0c1ebf6c[0].f21)) && p->b17) {
                                                p->substate = 1;
                                                RideonCamFlag &= ~(1 << p->rideon);
                                                if (dist > 1500.0f)
                                                    p->b8 = 0;
                                                else
                                                    p->b8 = 1;
                                                psgEnterState3(p, p->substate);
                                                p->b7 = 0;
                                                p->f130 = 0;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    p->f130++;
                    break;
                }
                if (D_0c1ec4ec <= D_0c1ec4f4 - 1) {
                    if (p->substate >= 4 && p->substate <= 10)
                        break;
                    p->substate = 4;
                    p->f130 = 0;
                    psgEnterState3(p, p->substate);
                    p->b7 = 0;
                    p->f130 = 0;
                }
            } else {
                if (e->goal->radius + 120.0f > dist || D_0c1ec4b4 <= 0)
                    p->b19 = 0;
                else {
                    p->b19 = 1;
                    TaxiDriver.psg = 0;
                    if (D_0c1ec4ec <= 1) {
                        p->b23 = 0;
                        SetLandmark(3);
                    }
                }
            }
        }
        break;
    case 3:                         /* time is up */
        if (D_0c1ec4ec <= D_0c1ec4f4 && p->state != 3) if (p->state != 5) {
            if (D_0c1ebf54 == 1)
                psgTimeDispExec(p);
            psgSetState(p, 5, (int)&D_0c2ab7dc, 0);
        }
        if (e->goal->radius + 120.0f > dist)
            p->b19 = 0;
        else {
            p->b19 = 1;
            TaxiDriver.psg = 0;
            if (D_0c1ec4ec <= 1) {
                p->b23 = 0;
                SetLandmark(3);
            }
        }
        break;
    case 4:                         /* there: getting off */
        if (p->state != 4) {
            D_0c2aaa28 |= 2;
            psgSetState(p, 4, (int)&e->goal->pos, 0);
            Drv_StartAction(4, (int)p, 0);
            if (D_0c1ebf54 == 1) {
                Start_Remain_Icon_Flash();
                if (!(CourseMode == 2 && MiniGame_No == 10))
                    camPlayScript(p, 1);
            }
            p->b23 = 0;
            SetLandmark(2);
            TaxiDriver.psg = 0;
        }
        break;
    case 5:
        break;
    case 6:
        psgFreeIpBuff(p);
        p->b23 = 0;
        break;
    }
    psgSetCurrent(p);
    psgFrame(p);
}

void psgSetCurrent(tagPASSENGER *p)
{
    D_0c2ab7f8 = p;
}

NLpoint3 *GetPsgPos(void)
{
    return &D_0c2ab7f8->pos;
}

void psgFrame(tagPASSENGER *p)
{
    PsgFrameFunc tbl[7] = { psgFrameState0, psgFrameState1, psgFrameState2, psgFrameState3, psgFrameState4, psgFrameState5, psgFrameState6 };
    PsgFrameFunc f;

    switch (p->state) {
    case 0:
    case 1:
        psgRoadCheck(p);
        break;
    }
    f = tbl[p->state];
    f(p);
}

/* Not in this unit (+tail): functions of the same source file. The compiler reloads their addresses at each call only when they are in
   the same file. psgFileRest keeps them out of bsr's reach, as they are in the game. */
#define W1 _builtin_sleep();
#define W4 W1 W1 W1 W1
#define W16 W4 W4 W4 W4
#define W64 W16 W16 W16 W16
#define W256 W64 W64 W64 W64
void psgFileRest(void)
{
    W256 W256 W256 W256 W256 W256 W256 W256 W256
}
void psgSetState(tagPASSENGER *p, int state, int a, int b)
{
}
void psgCallEnter(tagPASSENGER *p, int state, int arg)
{
}
void psgEnterState3(tagPASSENGER *p, int arg)
{
}
float drvAccelDot(void)
{
}
void Psg_SetPosPtr(tagPASSENGER *p, NLpoint3 *pos)
{
}
void psgFreeIpBuff(tagPASSENGER *p)
{
}
void psgTimeDispInit(void)
{
}
void psgTimeDispExec(void)
{
}
int psgRoadCheck(tagPASSENGER *p)
{
}
