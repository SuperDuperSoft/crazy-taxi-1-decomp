/* @unit 0C06AFFC-0C06BAD8 @data 0C0D4A28-0C0D4B20 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Customers (tagPASSENGER): the entry of state 3. arg picks the motion, its frame and the part tracks.
 * Motions sit at fixed addresses outside the program, so they are numbers here: case 3 uses the same numbers as case labels. */

typedef struct tagNLpoint3 { float x, y, z; } NLpoint3;

typedef struct { int no; float time; } TRACK;

typedef struct tagPASSENGER {
    int chara;              /* 0x000 */
    NLpoint3 pos;           /* 0x004 */
    int f010;               /* 0x010 */
    NLpoint3 dir;           /* 0x014 */
    int state;              /* 0x020 */
    int substate;           /* 0x024 */
    int f028;               /* 0x028 */
    int f02c;               /* 0x02c */
    int f030;               /* 0x030 */
    int *f034;              /* 0x034 */
    float f038;             /* 0x038 */
    char fcv[0xCC];         /* 0x03c tagFCVIPBUFFER */
    float f108;             /* 0x108 */
    float f10c;             /* 0x10c */
    int *f110;              /* 0x110 */
    float f114;             /* 0x114 */
    void *f118;             /* 0x118 */
    float walkSpeed;        /* 0x11c */
    float runSpeed;         /* 0x120 */
    TRACK *f124;            /* 0x124 */
    TRACK *f128;            /* 0x128 */
    int f12c;               /* 0x12c */
    int f130;               /* 0x130 */
    NLpoint3 f134;          /* 0x134 */
    int f140;               /* 0x140 */
    int f144;               /* 0x144 */
    unsigned int kind : 3;  /* 0x148, from the most significant bit */
    unsigned int motA : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;    /* side of the car */
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int b9 : 2;    /* picks the set of motions in state 4 */
    unsigned int b11 : 1;
    unsigned int b12 : 2;
    unsigned int b14 : 1;
    unsigned int b15 : 1;
    unsigned int b16 : 1;
    unsigned int b17 : 1;
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int b21 : 2;
    unsigned int b23 : 1;
    unsigned int b24 : 1;
    unsigned int b25 : 1;
    unsigned int b26 : 6;
    int f14c;               /* 0x14c */
    unsigned int f150 : 32; /* 0x150 */
    int rideon;             /* 0x154 */
} tagPASSENGER;

typedef struct {
    char pad000[0x86];
    short dir;                      /* 0x086 */
} CAR;

#define COUNT(a) (sizeof(a) / sizeof(a[0]))

/* motions */
#define mot_0c8f2698 ((int *)0x0C8F2698)
#define mot_0c8f3a6c ((int *)0x0C8F3A6C)
#define mot_0c8f5680 ((int *)0x0C8F5680)
#define mot_0c8f7644 ((int *)0x0C8F7644)
#define mot_0c8f96e8 ((int *)0x0C8F96E8)
#define mot_0c8faeec ((int *)0x0C8FAEEC)
#define mot_0c8fc580 ((int *)0x0C8FC580)
#define mot_0c8fd474 ((int *)0x0C8FD474)
#define mot_0c8fe818 ((int *)0x0C8FE818)
#define mot_0c8ff7fc ((int *)0x0C8FF7FC)
#define mot_0c900390 ((int *)0x0C900390)
#define mot_0c901764 ((int *)0x0C901764)
#define mot_0c902298 ((int *)0x0C902298)
#define mot_0c9032dc ((int *)0x0C9032DC)
#define mot_0c903e20 ((int *)0x0C903E20)
#define mot_0c904da4 ((int *)0x0C904DA4)
#define mot_0c9057e8 ((int *)0x0C9057E8)
#define mot_0c90682c ((int *)0x0C90682C)
#define mot_0c907360 ((int *)0x0C907360)
#define mot_0c9082e4 ((int *)0x0C9082E4)
#define mot_0c908cf8 ((int *)0x0C908CF8)
#define mot_0c909d3c ((int *)0x0C909D3C)
#define mot_0c90a900 ((int *)0x0C90A900)
#define mot_0c90b914 ((int *)0x0C90B914)
#define mot_0c90c478 ((int *)0x0C90C478)
#define mot_0c90d5dc ((int *)0x0C90D5DC)
#define mot_0c90e230 ((int *)0x0C90E230)
#define mot_0c90f424 ((int *)0x0C90F424)
#define mot_0c9100a8 ((int *)0x0C9100A8)
#define mot_0c91150c ((int *)0x0C91150C)
#define mot_0c912130 ((int *)0x0C912130)
#define mot_0c913174 ((int *)0x0C913174)
#define mot_0c913cc8 ((int *)0x0C913CC8)
#define mot_0c914f1c ((int *)0x0C914F1C)
#define mot_0c916e40 ((int *)0x0C916E40)
#define mot_0c917e84 ((int *)0x0C917E84)
#define mot_0c918988 ((int *)0x0C918988)
#define mot_0c91984c ((int *)0x0C91984C)
#define mot_0c91a5c0 ((int *)0x0C91A5C0)
#define mot_0c91b2d4 ((int *)0x0C91B2D4)
#define mot_0c91bd48 ((int *)0x0C91BD48)
#define mot_0c91c4bc ((int *)0x0C91C4BC)
#define mot_0c91d170 ((int *)0x0C91D170)
#define mot_0c91e924 ((int *)0x0C91E924)
#define mot_0c91fd28 ((int *)0x0C91FD28)
#define mot_0c92160c ((int *)0x0C92160C)
#define mot_0c923610 ((int *)0x0C923610)
#define mot_0c924e04 ((int *)0x0C924E04)
#define mot_0c926538 ((int *)0x0C926538)
#define mot_0c92796c ((int *)0x0C92796C)
#define mot_0c929130 ((int *)0x0C929130)
#define mot_0c92a7a4 ((int *)0x0C92A7A4)
#define mot_0c92bb18 ((int *)0x0C92BB18)
#define mot_0c92d18c ((int *)0x0C92D18C)
#define mot_0c92e500 ((int *)0x0C92E500)
#define mot_0c92fc64 ((int *)0x0C92FC64)
#define mot_0c9323f8 ((int *)0x0C9323F8)
#define mot_0c934ccc ((int *)0x0C934CCC)
#define mot_0c937750 ((int *)0x0C937750)
#define mot_0c93a1a4 ((int *)0x0C93A1A4)
#define mot_0c93cd68 ((int *)0x0C93CD68)
#define mot_0c93f94c ((int *)0x0C93F94C)
#define mot_0c9424c0 ((int *)0x0C9424C0)
#define mot_0c945094 ((int *)0x0C945094)
#define mot_0c9726f4 ((int *)0x0C9726F4)
#define mot_0c972e68 ((int *)0x0C972E68)
#define mot_0c9735dc ((int *)0x0C9735DC)
#define mot_0c973fb0 ((int *)0x0C973FB0)
#define mot_0c974724 ((int *)0x0C974724)
#define mot_0c974e98 ((int *)0x0C974E98)
#define mot_0c9756dc ((int *)0x0C9756DC)
#define mot_0c976110 ((int *)0x0C976110)
#define mot_0c976ba4 ((int *)0x0C976BA4)
#define mot_0c9777e8 ((int *)0x0C9777E8)
#define mot_0c97842c ((int *)0x0C97842C)
#define mot_0c979010 ((int *)0x0C979010)
#define mot_0c979f64 ((int *)0x0C979F64)
#define mot_0c97ad18 ((int *)0x0C97AD18)
#define mot_0c97b9cc ((int *)0x0C97B9CC)
#define mot_0c97c860 ((int *)0x0C97C860)
#define mot_0c97dd54 ((int *)0x0C97DD54)

extern CAR D_0c176e4c[];            /* Car_Data */
extern int MiniGame_No;
extern int D_0c1ebf30;
extern int D_0c0e37e0;
extern int D_0c2ab7d8;              /* number of the combo */
extern TRACK D_0c0d1ec8[];
extern TRACK D_0c0d1ee0[];
extern TRACK D_0c0d4580[];
extern TRACK D_0c0d4588[];
extern TRACK D_0c0d4590[];
extern TRACK D_0c0d45a0[];
extern TRACK D_0c0d45b0[];
extern TRACK D_0c0d45c0[];
extern TRACK D_0c0d45d0[];
extern TRACK D_0c0d45e0[];
extern TRACK D_0c0d45f0[];
extern TRACK D_0c0d4600[];
extern TRACK D_0c0d4610[];
extern TRACK D_0c0d4620[];
extern TRACK D_0c0d4630[];
extern TRACK D_0c0d4658[];
extern TRACK D_0c0d4670[];
extern TRACK D_0c0d4688[];
extern TRACK D_0c0d46a0[];
extern TRACK D_0c0d46b0[];
extern TRACK D_0c0d46c0[];
extern TRACK D_0c0d46d0[];
extern TRACK D_0c0d46e0[];
extern TRACK D_0c0d46f0[];

int extRand(void);
void FcvStoreBuffer(int *motion, float frame, void *buf);
void Drv_StartAction(int no, int a, int b);
void Chat_TellDestination(tagPASSENGER *p);
void Chat_Direction(tagPASSENGER *p);
void Chat_Iraira(tagPASSENGER *p, int a, int b);

void psgEnterState3(tagPASSENGER *p, int arg)
{
    int *sit[4] = { mot_0c9726f4, mot_0c91bd48, mot_0c973fb0, mot_0c974724 };
    TRACK *sit1[4] = { D_0c0d4580, D_0c0d1ee0, D_0c0d1ee0, D_0c0d4580 };
    TRACK *sit2[4] = { D_0c0d4580, D_0c0d1ee0, D_0c0d4580, D_0c0d1ee0 };     /* not used */
    int *angry[2] = { mot_0c91e924, mot_0c91fd28 };
    int *late[2] = { mot_0c92160c, mot_0c923610 };
    TRACK *late1[2] = { D_0c0d4580, D_0c0d4670 };
    TRACK *late2[2] = { D_0c0d4588, D_0c0d4688 };
    int *look[1] = { mot_0c91d170 };
    TRACK *look1[1] = { D_0c0d4580 };
    TRACK *look2[1] = { D_0c0d4588 };
    int *nod[1] = { mot_0c91c4bc };
    TRACK *nod1[1] = { D_0c0d4580 };
    TRACK *nod2[1] = { D_0c0d4588 };
    int *shake[4] = { mot_0c92fc64, mot_0c934ccc, mot_0c93a1a4, mot_0c93f94c };     /* not used */
    int *rage[4] = { mot_0c9323f8, mot_0c937750, mot_0c93cd68, mot_0c9424c0 };
    int *scare[5] = { mot_0c8f3a6c, mot_0c8f5680, mot_0c8f7644, mot_0c8f96e8, mot_0c8faeec };
    int *joy[11] = { mot_0c8fc580, mot_0c8fd474, mot_0c9735dc, mot_0c974e98, mot_0c9756dc, mot_0c976110, mot_0c976ba4, mot_0c9777e8, mot_0c97842c, mot_0c979010, mot_0c97ad18 };
    int *combo[4] = { mot_0c97b9cc, mot_0c97dd54, mot_0c97c860, mot_0c8f2698 };
    TRACK *combo1[4] = { D_0c0d46a0, D_0c0d46c0, D_0c0d46e0, D_0c0d4580 };
    TRACK *combo2[4] = { D_0c0d46b0, D_0c0d46d0, D_0c0d46f0, D_0c0d4588 };
    unsigned short ang;
    int i;

    switch (arg) {
    case 0:
        if (p->b12 == 0) {
            if (p->motA)
                p->f034 = mot_0c9726f4;
            else
                p->f034 = mot_0c972e68;
        } else
            p->f034 = sit[p->b12];
        p->f124 = *(sit1 + p->b12);
        p->f128 = *(sit1 + p->b12);
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        break;
    case 1:
        {
            CAR *car = D_0c176e4c;

            ang = *(short *)p->f028 - car->dir + 0x1000;
        }
        if (p->b8) {
            if (D_0c1ebf30 == 2 && (MiniGame_No == 4 || MiniGame_No == 12 || MiniGame_No == 15)) {
                p->f110 = mot_0c912130;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d45b0;
            } else if (ang > 0xe000) {
                p->f110 = mot_0c916e40;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d4600;
            } else if (ang > 0xc000) {
                p->f110 = mot_0c91a5c0;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d45e0;
            } else if (ang > 0xa000) {
                p->f110 = mot_0c9100a8;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d4620;
            } else if (ang > 0x8000) {
                p->f110 = mot_0c90c478;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d45c0;
            } else if (ang > 0x6000) {
                p->f110 = mot_0c90e230;
                p->f124 = D_0c0d4610;
                p->f128 = D_0c0d1ec8;
            } else if (ang > 0x4000) {
                p->f110 = mot_0c918988;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d45d0;
            } else if (ang > 0x2000) {
                p->f110 = mot_0c913cc8;
                p->f124 = D_0c0d45f0;
                p->f128 = D_0c0d1ec8;
            } else {
                p->f110 = mot_0c912130;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d45b0;
            }
        } else {
            if (D_0c1ebf30 == 2 && (MiniGame_No == 4 || MiniGame_No == 12 || MiniGame_No == 15)) {
                p->f110 = mot_0c903e20;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d4590;
            } else if (ang > 0xe000) {
                p->f110 = mot_0c907360;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d4590;
            } else if (ang > 0xc000) {
                p->f110 = mot_0c90a900;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d4590;
            } else if (ang > 0xa000) {
                p->f110 = mot_0c902298;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d4590;
            } else if (ang > 0x8000) {
                p->f110 = mot_0c8fe818;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d4590;
            } else if (ang > 0x6000) {
                p->f110 = mot_0c900390;
                p->f124 = D_0c0d4590;
                p->f128 = D_0c0d1ec8;
            } else if (ang > 0x4000) {
                p->f110 = mot_0c908cf8;
                p->f124 = D_0c0d4590;
                p->f128 = D_0c0d1ec8;
            } else if (ang > 0x2000) {
                p->f110 = mot_0c9057e8;
                p->f124 = D_0c0d4590;
                p->f128 = D_0c0d1ec8;
            } else {
                p->f110 = mot_0c903e20;
                p->f124 = D_0c0d1ec8;
                p->f128 = D_0c0d4590;
            }
        }
        p->f114 = 10.0f;
        FcvStoreBuffer(p->f110, p->f114, p->f118);
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 10.0f;
        p->b21 = 0;
        if (p->b7)
            Chat_TellDestination(p);
        else
            Chat_Direction(p);
        break;
    case 2:
        break;
    case 3:
        switch ((int)p->f034) {
        case 0x0C907360:
            p->f034 = mot_0c9082e4;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d45a0;
            break;
        case 0x0C90A900:
            p->f034 = mot_0c90b914;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d45a0;
            break;
        case 0x0C902298:
            p->f034 = mot_0c9032dc;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d45a0;
            break;
        case 0x0C8FE818:
            p->f034 = mot_0c8ff7fc;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d45a0;
            break;
        case 0x0C900390:
            p->f034 = mot_0c901764;
            p->f124 = D_0c0d45a0;
            p->f128 = D_0c0d1ec8;
            break;
        case 0x0C908CF8:
            p->f034 = mot_0c909d3c;
            p->f124 = D_0c0d45a0;
            p->f128 = D_0c0d1ec8;
            break;
        case 0x0C9057E8:
            p->f034 = mot_0c90682c;
            p->f124 = D_0c0d45a0;
            p->f128 = D_0c0d1ec8;
            break;
        case 0x0C903E20:
            p->f034 = mot_0c904da4;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d45a0;
            break;
        case 0x0C916E40:
            p->f034 = mot_0c917e84;     /* the tracks stay as they are */
            break;
        case 0x0C91A5C0:
            p->f034 = mot_0c91b2d4;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d4630;
            break;
        case 0x0C9100A8:
            p->f034 = mot_0c91150c;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d4630;
            break;
        case 0x0C90C478:
            p->f034 = mot_0c90d5dc;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d4630;
            break;
        case 0x0C90E230:
            p->f034 = mot_0c90f424;
            p->f124 = D_0c0d4630;
            p->f128 = D_0c0d1ec8;
            break;
        case 0x0C918988:
            p->f034 = mot_0c91984c;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d4630;
            break;
        case 0x0C913CC8:
            p->f034 = mot_0c914f1c;
            p->f124 = D_0c0d4630;
            p->f128 = D_0c0d1ec8;
            break;
        case 0x0C912130:
            p->f034 = mot_0c913174;
            p->f124 = D_0c0d1ec8;
            p->f128 = D_0c0d4630;
            break;
        }
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        break;
    case 4:
        p->f034 = mot_0c945094;
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        Chat_Iraira(p, 1, 0);
        break;
    case 5:
        p->f034 = angry[extRand() % COUNT(angry)];
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        Chat_Iraira(p, 1, 1);
        break;
    case 6:
        i = extRand() % COUNT(late);
        p->f034 = late[i];
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = *(late1 + i);
        p->f128 = late2[i];
        Chat_Iraira(p, 1, 1);
        break;
    case 7:
        i = extRand() % COUNT(look);
        p->f034 = look[i];
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = look1[i];
        p->f128 = look2[i];
        break;
    case 8:
        i = extRand() % COUNT(nod);
        p->f034 = *(nod + i);
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = nod1[i];
        p->f128 = *(nod2 + i);
        break;
    case 9:
        ang = *(short *)p->f028 - D_0c176e4c[0].dir + 0x1000;
        if (ang > 0xe000) {
            p->f034 = mot_0c92bb18;
            p->f124 = D_0c0d4580;
            p->f128 = D_0c0d4658;
        } else if (ang > 0xc000) {
            p->f034 = mot_0c92e500;
            p->f124 = D_0c0d4580;
            p->f128 = D_0c0d4658;
        } else if (ang > 0xa000) {
            p->f034 = mot_0c92796c;
            p->f124 = D_0c0d4580;
            p->f128 = D_0c0d4658;
        } else if (ang > 0x8000) {
            p->f034 = mot_0c924e04;
            p->f124 = D_0c0d4580;
            p->f128 = D_0c0d4658;
        } else if (ang > 0x6000) {
            p->f034 = mot_0c926538;
            p->f124 = D_0c0d45f0;
            p->f128 = D_0c0d4588;
        } else if (ang > 0x4000) {
            p->f034 = mot_0c92d18c;
            p->f124 = D_0c0d45f0;
            p->f128 = D_0c0d4588;
        } else if (ang > 0x2000) {
            p->f034 = mot_0c92a7a4;
            p->f124 = D_0c0d45f0;
            p->f128 = D_0c0d4588;
        } else {
            p->f034 = mot_0c929130;
            p->f124 = D_0c0d4580;
            p->f128 = D_0c0d4658;
        }
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        Drv_StartAction(7, 0, 0);
        Chat_Iraira(p, 0, 0);
        break;
    case 10:
        i = extRand() % COUNT(rage);
        p->f034 = *(rage + i);
        p->f038 = 0.0f;
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        Chat_Iraira(p, 2, 2);
        break;
    case 11:
        p->f110 = mot_0c979f64;
        p->f114 = 0.0f;
        FcvStoreBuffer(p->f110, p->f114, p->f118);
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 15.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        break;
    case 12:
        p->f034 = p->f110 = mot_0c979f64;
        p->f038 = p->f114 = 73.0f;
        FcvStoreBuffer(p->f110, p->f114, p->f118);
        p->b16 = 0;
        p->f108 = 0.0f;
        p->f10c = 0.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        break;
    case 13:
        p->f110 = scare[D_0c0e37e0 % COUNT(scare)];
        p->f114 = 0.0f;
        FcvStoreBuffer(p->f110, p->f114, p->f118);
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 15.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        break;
    case 14:
        p->f110 = joy[D_0c0e37e0 % COUNT(joy)];
        p->f114 = 0.0f;
        FcvStoreBuffer(p->f110, p->f114, p->f118);
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 5.0f;
        p->b21 = 0;
        p->f124 = D_0c0d4580;
        p->f128 = D_0c0d4588;
        break;
    case 15:
        p->f110 = combo[D_0c2ab7d8];
        if (D_0c2ab7d8 == 3)
            Drv_StartAction(8, 0, 0);
        p->f114 = 0.0f;
        FcvStoreBuffer(p->f110, p->f114, p->f118);
        p->b16 = 1;
        p->f108 = 0.0f;
        p->f10c = 5.0f;
        p->b21 = 0;
        p->f124 = *(combo1 + D_0c2ab7d8);
        p->f128 = *(combo2 + D_0c2ab7d8);
        break;
    }
}
