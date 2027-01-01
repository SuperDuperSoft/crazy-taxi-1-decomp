/* @unit 0C026768-0C02883C @data 0C08A1B8-0C08A1E4 -macsave=1 -extra=a=400 -round=zero +r01 +tail=camSetAngles */
/* Crazy Taxi 1 US 0C026768-0C02883C: the camera of a car: set it up, move it once a frame in the view that is chosen (behind the car,
 * in the car, from above, free, turning, fixed places, and the views of other parts of the game), and set its view, place and target.
 * initCamera and the first draft of the views from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { short x, y, z; } ANG;
typedef struct { int x, y, z; } IVEC;
typedef struct {                /* one wheel, 0x84 bytes */
    char p0[0x2c];
    VEC pos;                    /* 2C */
    char p38[0x4c];
} WHEEL;
typedef struct {                /* 0x3BC bytes */
    char p0[0x6c];
    VEC *axle;                  /* 6C, places of the four wheels */
    char p70[8];
    VEC pos;                    /* 78 */
    ANG ang;                    /* 84 */
    char p8a[0x6a];
    short dir;                  /* F4, where it drives to */
    char pf6[0xa];
    float jump;                 /* 100, speed upwards */
    char p104[0x1c];
    int back;                   /* 120, reverse gear */
    char p124[0x38];
    float speed;                /* 15C */
    char p160[0x40];
    WHEEL wheel[4];             /* 1A0 */
    int dash;                   /* 3B0 */
    char p3b4[0x8];
} CAR;
typedef struct {                /* controller */
    int on, push;               /* buttons held, just pressed */
    char p8[0x23];
    unsigned char type;         /* 2B: 0 pad, 1 steering wheel, 2 fishing rod */
    char p2c[8];
} PAD;
typedef struct { VEC pos, speed, target; float pull, keep; } HOMING;
typedef struct { IVEC pos, speed, target; float pull, keep; } HOMINGANG;
typedef struct { VEC pos, n; float h; int kind; } RESULT;       /* the ground found */

extern CAR D_0c176e4c[4];
extern int D_0c1ebf54;
extern PAD D_0c1ebfd4[];
extern PAD D_0c1ebfa0[];
extern int D_0c177208;              /* driver */
extern int D_0c177210;              /* where the car is in course 1: 17 and up is the line */
extern int D_0c1ebf2c;              /* course; 2: small games */
extern int D_0c1ebf34;              /* number of the small game */
extern float D_0c0e3c30;            /* speed of D_0c177634 */
extern int D_0c0e37f0;              /* 1: the view can be changed */
extern float D_0c0e37f4;            /* width to height */
extern VEC *D_0c0e37f8;             /* place, angle and turn of what is looked at */
extern ANG *D_0c0e37fc;
extern VEC *D_0c0e3800;
extern float D_0c0e3804;            /* distance */
extern int D_0c0e3808, D_0c0e380c;
extern int D_0c0e3814;              /* 1: the view is new */
extern VEC D_0c0e3b54[5];           /* place in the car for each driver, and for all others */
extern VEC D_0c0e3818[11];          /* fixed places: course 0 */
extern VEC D_0c0e389c[11], D_0c0e3920[28], D_0c0e3a70[10];  /* course 1: street, below, on the line */
extern VEC D_0c0e3ae8[9];           /* the small game 3 */
typedef struct { VEC *pts; int *num; int p8; } LANE;
extern LANE *D_0c2a4350;
extern float D_0c0e3b90[];          /* how the camera follows the car: numbers by name, and its state */
enum { LIFT, BACK, DROP, KEEP, PULL, FAR, SLIDE, SPEED = 18, FALL };
extern float D_0c0e3c34;
extern VEC D_0c1775c0, D_0c1775cc;  /* place, target */
extern ANG D_0c1775d8;              /* angle */
extern int D_0c1775e0;              /* view */
extern float D_0c1775e4[];          /* matrix */
extern float D_0c177624;            /* angle of view */
extern ANG D_0c17762c;
extern float D_0c177634;
extern int D_0c177638;              /* how place, target and angle depend on each other */
extern VEC D_0c17763c;
extern HOMING D_0c177650, D_0c17767c;       /* place, target */
extern HOMINGANG D_0c1776a8;        /* angle */
extern int D_0c1776d4;
extern float D_0c1776d8;
extern short D_0c1776dc;
extern int D_0c1776e0, D_0c1776e4;
extern VEC D_0c095b68;              /* zero */
extern IVEC D_0c095b74;             /* zero */

extern int D_0c177628;
extern ANG D_0c08a49c, D_0c177648;

void InitHomingVector(HOMING *h, VEC *pos);
void nlPushUnitMatrix(void);
void nlTranslateV(VEC *v);
void nlTranslate(float x, float y, float z);
void nlGetTranslate(VEC *v);
void nlRotateAX(int a);
void nlRotateAY(int a);
void nlRotateAZ(int a);
void nlCalcPoint(VEC *in, VEC *out);
void nlCalcVector(VEC *in, VEC *out);
void nlInvertMatrix(float *m);
void nlGetMatrix(float *m);
void nlPushMatrix(float *m);
void nlPopMatrix(int n);
void nlUnitMatrix(void);
void nlMatrixMode(int mode);
void nlLoadMatrix(float *m);
void nlPerspectiveX(int ang, float aspect, float n, float f);
void nlLookAt(VEC *pos, VEC *target, int roll);
void nlAddVector(VEC *a, VEC *b);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
float nlLength(VEC *a, VEC *b);
float nlFastSin(int ang);        /* sine */
float nlFastCos(int ang);        /* cosine */
void SetNewClippingAngle(float ang);
void nlMakeModelViewMatrix(void);
void getNearLineIndexAll(VEC *pos);
float getNearLineIndex(int n, VEC *pts, int num, int *seg, VEC *pos);
void KyaCamera(int mode);
void ResetSpark(void);
void HomingAngle1(float rate, short to, short *ang);
void CalcHomingVector(HOMING *h);
void CalcHomingAngle(HOMINGANG *h);
void MultiRot4Vec(VEC *rot);
void GetAng4Mat(IVEC *a);
RESULT *GetCollision(VEC *pos, VEC *vel, float rest, float radius);
void camSnapToCar(int no);
void SetCameraMode(int mode);
void camSetEye(VEC *v, int mode);
void SetCameraPosRatio(float pull, float keep);
void camSetTarget(VEC *v, int mode);
void SetCameraTargetRatio(float pull, float keep);
void camSetAngles(int x, int y, int z, int mode);
void SetCameraAngleRatio(float pull, float keep);
void SetCameraDistance(float d, int a);

void initCamera(int no)
{
    CAR *car = &D_0c176e4c[no];
    VEC front = { 0.0f, 5.0f, 0.0f };

    D_0c177628 = 7;
    D_0c177624 = 60.0f;
    D_0c1775e0 = 0;
    D_0c0e3814 = 1;
    D_0c1775c0 = car->pos;
    D_0c1775d8 = car->ang;
    D_0c17762c = D_0c08a49c;
    D_0c177634 = 0.0f;
    D_0c1776d8 = 0.0f;
    D_0c1776dc = car->ang.y;
    D_0c1776e0 = 0;
    D_0c1776e4 = 0;
    D_0c0e37f4 = 4.0f / 3.0f;
    D_0c177638 = 1;
    D_0c0e3804 = 60.0f;
    D_0c0e37f8 = &car->pos;
    D_0c0e37fc = &car->ang;
    D_0c0e3800 = 0;
    D_0c17763c.x = 0.0f;
    D_0c17763c.y = 5.0f;
    D_0c17763c.z = 0.0f;
    D_0c177648.x = 0;
    D_0c177648.y = 0;
    D_0c177648.z = 0;
    camSnapToCar(no);
    InitHomingVector(&D_0c177650, &D_0c095b68);
    nlPushUnitMatrix();
    nlTranslateV(&D_0c1775c0);
    nlRotateAY((unsigned short)D_0c1775d8.y);
    nlRotateAX((unsigned short)D_0c1775d8.x);
    nlRotateAZ((unsigned short)D_0c1775d8.z);
    nlCalcPoint(&front, &D_0c177650.pos);
    nlInvertMatrix(0);
    nlGetMatrix(D_0c1775e4);
    nlPopMatrix(1);
    D_0c177650.target = D_0c177650.pos;
}

/* distance of the target in view 1, for each driver and for all others */
static const float FarDriver[5] = { 11.6f, 11.1f, 11.5f, 9.4f, 6.7f };

void camUpdate(int no)
{
    VEC v;
    CAR *car = &D_0c176e4c[no];

    if (D_0c1ebfd4->on & 8) D_0c0e37f0 = 1;
    if (D_0c1ebf54 == 1) if (D_0c0e37f0) {
        if (D_0c1ebfd4->push & 4) {
            D_0c1775e0 = 0;
            camSnapToCar(no);
            ResetSpark();
            D_0c0e3814 = 1;
        } else if (D_0c1ebfd4->push & 0x200) {
            D_0c1775e0 = 6;
            camSnapToCar(no);
            ResetSpark();
            D_0c0e3814 = 1;
        } else if (D_0c1ebfd4->push & 2) {
            D_0c1775e0 = 1;
            camSnapToCar(no);
            ResetSpark();
            D_0c0e3814 = 1;
        }
    }
    nlPushUnitMatrix();
    switch (D_0c1775e0) {
    case 0:
        D_0c177624 = 60.0f;
        if (D_0c0e3814) {
            D_0c177624 = 60.0f;
            D_0c17762c = car->ang;
            camSetAngles((unsigned short)car->ang.x, (unsigned short)car->ang.y, (unsigned short)car->ang.z, 0);
            nlPushUnitMatrix();
            nlTranslateV(&car->pos);
            nlRotateAY((unsigned short)D_0c17762c.y);
            nlRotateAX((unsigned short)D_0c17762c.x);
            v.x = 0.0f;
            v.y = 5.0f;
            v.z = 17.0f;
            nlCalcPoint(&v, &v);
            camSetTarget(&v, 0);
            SetCameraMode(1);
            nlPopMatrix(1);
            D_0c1776d4 = 40;
        }
        HomingAngle1(0.15f, car->ang.y, &D_0c17762c.y);
        if (car->dash == 4) {
            if (D_0c1776d8 == 0.0f) {
                if (car->speed > -0.1f && car->back) D_0c1776e4 = 1;
                else D_0c1776e4 = 0;
            }
            D_0c1776d8 += 0.01f;
            if (D_0c1776d8 > 0.15f) D_0c1776d8 = 0.15f;
        } else {
            D_0c1776d8 -= 0.01f;
            if (D_0c1776d8 < 0.0f) D_0c1776d8 = 0.0f;
        }
        if (car->speed > -0.1f && car->speed < 0.1f) {
            if (car->speed < 0.0f) HomingAngle1(0.15f, car->dir, &D_0c1776dc);
            else HomingAngle1(0.15f, car->dir, &D_0c1776dc);
        } else if (D_0c1776d8 == 0.0f) HomingAngle1(0.15f, car->dir, &D_0c1776dc);
        else if (car->speed < 0.0f && D_0c1776e4) D_0c1776dc = (unsigned short)(car->dir + 0x8000);
        else D_0c1776dc = car->dir;
        HomingAngle1(D_0c1776d8, D_0c1776dc, &D_0c17762c.y);
        HomingAngle1(0.1f, car->ang.x, &D_0c17762c.x);
        {
            VEC d;

            if (D_0c1776d8 == 0.0f) {
                if (D_0c1776e0) {
                    if (car->back && car->speed >= -0.1f) D_0c1776e0 = 0;
                } else {
                    if (!car->back && car->speed < 0.1f) D_0c1776e0 = 1;
                }
            }
            if (D_0c1776e0) {
                if (car->speed > 0.0f) D_0c0e3b90[SPEED] = 0.0f;
                else D_0c0e3b90[SPEED] = car->speed;
                D_0c177634 += (5.0f - D_0c0e3b90[SPEED] * 5.0f - D_0c177634) * 0.2f;
            } else {
                if (car->speed < 0.0f) D_0c0e3b90[SPEED] = 0.0f;
                else D_0c0e3b90[SPEED] = car->speed;
                D_0c0e3c30 = D_0c0e3b90[KEEP] * D_0c0e3c30 + (D_0c0e3b90[SPEED] - D_0c177634) * D_0c0e3b90[PULL];
                D_0c177634 += D_0c0e3c30;
            }
            nlTranslate(car->pos.x, car->pos.y, car->pos.z);
            nlRotateAY((unsigned short)D_0c17762c.y);
            nlRotateAX((unsigned short)D_0c17762c.x);
            D_0c0e3b90[FALL] = car->jump;
            if (D_0c0e3b90[FALL] > 0.0f) D_0c0e3b90[FALL] = 0.0f;
            v.x = 0.0f;
            if (D_0c1776e0) {
                v.y = 5.0f;
                v.z = 17.0f + D_0c0e3b90[SPEED] * D_0c0e3b90[SLIDE];
            } else {
                v.y = 5.0f + D_0c0e3b90[FALL] * D_0c0e3b90[DROP];
                v.z = 17.0f;
            }
            nlCalcPoint(&v, &D_0c17767c.target);
            if (D_0c1776e0) {
                v.y = 15.0f + D_0c177634 * 0.46666662f;
                v.z = D_0c0e3b90[SPEED] * D_0c0e3b90[FAR] - D_0c177634 - 60.0f;
            } else {
                v.y = D_0c177634 * (1.0f / 3.0f) + D_0c0e3b90[FALL] * D_0c0e3b90[LIFT] + 15.0f;
                v.z = D_0c0e3b90[FALL] * D_0c0e3b90[BACK] - D_0c177634 - 60.0f;
            }
            nlCalcPoint(&v, &v);
            nlSubVector3op(&d, &v, &D_0c17767c.target);
            v = D_0c17767c.target;
            GetCollision(&v, &d, 0.0f, 5.0f);
            camSetEye(&v, 2);
            if (D_0c1776d4 > 0) {
                if (D_0c1776d4 < 10) {
                    SetCameraPosRatio(0.2f, 0.0f);
                    SetCameraTargetRatio(0.2f, 0.0f);
                } else {
                    SetCameraPosRatio(0.1f, 0.0f);
                    SetCameraTargetRatio(0.1f, 0.0f);
                }
                D_0c1776d4--;
            } else {
                SetCameraPosRatio(0.5f, 0.1f);
                SetCameraTargetRatio(0.8f, 0.3f);
            }
            D_0c1776a8.target.z = car->ang.z * 0.25f;
            SetCameraAngleRatio(0.125f, 0.125f);
            CalcHomingAngle(&D_0c1776a8);
            SetCameraMode(1);
            break;
        }
    case 1:
        D_0c177624 = 40.0f;
        if (D_0c0e3814) {
            SetCameraAngleRatio(0.95f, 0.1f);
            SetCameraTargetRatio(1.0f, 0.1f);
            SetCameraDistance(120.0f, 0);
            SetCameraMode(2);
            if (D_0c177208 < 4) D_0c0e3804 = FarDriver[D_0c177208];
            else D_0c0e3804 = FarDriver[4];
        }
        nlTranslateV(&car->pos);
        nlRotateAY((unsigned short)car->ang.y);
        nlRotateAX((unsigned short)car->ang.x);
        nlRotateAZ((unsigned short)car->ang.z);
        if (D_0c177208 < 4) v = D_0c0e3b54[D_0c177208];
        else v = D_0c0e3b54[4];
        nlCalcPoint(&v, &v);
        camSetAngles(-(unsigned short)car->ang.x + 0xfe00, (unsigned short)car->ang.y + 0x8000, -(unsigned short)car->ang.z, 2);
        camSetTarget(&v, 2);
        SetCameraMode(2);
        break;
    case 2:
        if (D_0c0e3814) {
            D_0c177624 = 60.0f;
            SetCameraAngleRatio(0.6f, 0.1f);
            SetCameraTargetRatio(0.8f, 0.1f);
            SetCameraDistance(600.0f, 0);
            SetCameraMode(2);
        }
        if (D_0c1ebfd4->on & 4) D_0c0e3804 -= 5.0f;
        if (D_0c1ebfd4->on & 2) D_0c0e3804 += 5.0f;
        if (D_0c0e3804 < 300.0f) D_0c0e3804 = 300.0f;
        nlTranslateV(&car->pos);
        nlRotateAY((unsigned short)car->ang.y);
        nlRotateAX((unsigned short)car->ang.x);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 120.0f;
        nlCalcPoint(&v, &v);
        camSetAngles(0xcc00, (unsigned short)car->ang.y + 0x8000, 0, 2);
        camSetTarget(&v, 2);
        break;
    case 3:
        if (D_0c0e3814) SetCameraDistance(60.0f, 0);
        SetCameraMode(4);
        {
            VEC d = { 0.0f, 0.0f, 0.0f };
            int n;

            D_0c1775d8.x &= 0xff00;
            D_0c1775d8.y &= 0xff00;
            D_0c1775d8.z = 0;
            if (D_0c1ebfa0[0].on & 2) {
                if ((D_0c1ebfa0[0].on & 0x400) && (D_0c1ebfa0[0].on & 0x200)) {
                    if (D_0c1ebfa0[0].on & 0x10) D_0c0e3c34 += 0.2f;
                    if (D_0c1ebfa0[0].on & 0x20) D_0c0e3c34 -= 0.2f;
                } else {
                    if (D_0c1ebfa0[0].on & 0x80) d.x = 1.0f;
                    if (D_0c1ebfa0[0].on & 0x40) d.x = -1.0f;
                    if (D_0c1ebfa0[0].on & 0x10) d.y = 1.0f;
                    if (D_0c1ebfa0[0].on & 0x20) d.y = -1.0f;
                    if (D_0c1ebfa0[0].on & 0x400) d.z = -1.0f;
                    if (D_0c1ebfa0[0].on & 0x200) d.z = 1.0f;
                }
            } else {
                if (D_0c1ebfa0[0].on & 0x10) D_0c1775d8.x += 0x100;
                if (D_0c1ebfa0[0].on & 0x20) D_0c1775d8.x -= 0x100;
                if (D_0c1ebfa0[0].on & 0x80) D_0c1775d8.y -= 0x100;
                if (D_0c1ebfa0[0].on & 0x40) D_0c1775d8.y += 0x100;
                if (D_0c1ebfa0[0].on & 0x400) d.z = -10.0f;
                if (D_0c1ebfa0[0].on & 0x200) d.z = 10.0f;
                n = D_0c1775d8.x;
                n = n < -0x4000 ? -0x4000 : n > 0x4000 ? 0x4000 : n;
                D_0c1775d8.x = n;
            }
            if (D_0c1ebfa0[0].on & 0x400) {
                if ((D_0c1ebfa0[0].on & 0x10000) && (D_0c1ebfa0[0].on & 0x20000)) {
                    if (D_0c1ebfa0[0].on & 0x10) D_0c0e3c34 += 0.2f;
                    if (D_0c1ebfa0[0].on & 0x20) D_0c0e3c34 -= 0.2f;
                } else {
                    if (D_0c1ebfa0[0].on & 0x80) d.x = 1.0f;
                    if (D_0c1ebfa0[0].on & 0x40) d.x = -1.0f;
                    if (D_0c1ebfa0[0].on & 0x10) d.y = 1.0f;
                    if (D_0c1ebfa0[0].on & 0x20) d.y = -1.0f;
                    if (D_0c1ebfa0[0].on & 0x10000) d.z = -1.0f;
                    if (D_0c1ebfa0[0].on & 0x20000) d.z = 1.0f;
                }
            } else {
                if (D_0c1ebfa0[0].on & 0x10) D_0c1775d8.x += 0x100;
                if (D_0c1ebfa0[0].on & 0x20) D_0c1775d8.x -= 0x100;
                if (D_0c1ebfa0[0].on & 0x80) D_0c1775d8.y -= 0x100;
                if (D_0c1ebfa0[0].on & 0x40) D_0c1775d8.y += 0x100;
                if (D_0c1ebfa0[0].on & 0x10000) d.z = -10.0f;
                if (D_0c1ebfa0[0].on & 0x20000) d.z = 10.0f;
                n = D_0c1775d8.x;
                n = n < -0x4000 ? -0x4000 : n > 0x4000 ? 0x4000 : n;
                D_0c1775d8.x = n;
            }
            nlPushUnitMatrix();
            nlRotateAY((unsigned short)D_0c1775d8.y);
            nlRotateAX((unsigned short)D_0c1775d8.x);
            nlCalcVector(&d, &d);
            nlPopMatrix(1);
            nlAddVector(&D_0c1775c0, &d);
            D_0c177624 = D_0c0e3c34;
            break;
        }
    case 4:
    case 5:
        if (D_0c0e3814) {
            D_0c177624 = 60.0f;
            SetCameraAngleRatio(0.4f, 0.1f);
            SetCameraTargetRatio(0.8f, 0.1f);
            SetCameraDistance(60.0f, 0);
            SetCameraMode(2);
        }
        if (D_0c1ebfd4->on & 0x10) D_0c0e3808 -= 0x100;
        if (D_0c1ebfd4->on & 0x20) D_0c0e3808 += 0x100;
        if (D_0c1ebfd4->on & 0x80) D_0c0e380c -= 0x100;
        if (D_0c1ebfd4->on & 0x40) D_0c0e380c += 0x100;
        if (D_0c1ebfd4->on & 4) D_0c0e3804 -= 1.0f;
        if (D_0c1ebfd4->on & 2) D_0c0e3804 += 1.0f;
        if (D_0c0e3804 < 1.0f) D_0c0e3804 = 1.0f;
        D_0c0e3808 = D_0c0e3808 < -0x4000 ? -0x4000 : D_0c0e3808 > 0x4000 ? 0x4000 : D_0c0e3808;
        if (D_0c0e37f8) {
            if (D_0c1775e0 == 5) {
                if (D_0c0e3800) MultiRot4Vec(D_0c0e3800);
                else if (D_0c0e37fc) {
                    nlRotateAY((unsigned short)D_0c0e37fc->y);
                    nlRotateAX((unsigned short)D_0c0e37fc->x);
                    nlRotateAZ((unsigned short)D_0c0e37fc->z);
                }
            }
            nlRotateAY(D_0c0e380c);
            nlRotateAX(D_0c0e3808);
            D_0c17767c.target = *D_0c0e37f8;
            nlAddVector(&D_0c17767c.target, &D_0c17763c);
            GetAng4Mat(&D_0c1776a8.target);
        }
        D_0c17763c.x = 0.0f;
        D_0c17763c.y = 5.0f;
        D_0c17763c.z = 0.0f;
        break;
    case 6: {
            int i;
            int best;
            int unused;             /* has its place on the stack */
            VEC e;
            VEC dir;
            float dist;
            float len;

            D_0c1776a8.pos.z = 0;
            if (D_0c1ebf2c != 2 || D_0c1ebf34 != 3) {
                camSetTarget(&car->pos, 2);
                dist = nlLength(&D_0c177650.pos, &D_0c17767c.pos);
                if (dist > 980.0f) {
                    e = car->pos;
                    dir.x = nlFastSin((unsigned short)car->dir) * 950.0f;
                    dir.y = 0.0f;
                    dir.z = nlFastCos((unsigned short)car->dir) * 950.0f;
                    GetCollision(&e, &dir, 1.0f, 0.0f);
                    if (D_0c177210 >= 17) {
                        int k;
                        float h;
                        float min;
                        VEC t;

                        min = 99999.9f;
                        t = e;
                        for (i = 0; i < 2; i++) {
                            h = getNearLineIndex(0, D_0c2a4350[317 + i].pts, *D_0c2a4350[317 + i].num, &k, &t);
                            if (h < min) {
                                min = h;
                                e = D_0c2a4350[317 + i].pts[k];
                            }
                        }
                    } else if (D_0c1ebf2c == 1) {
                        int k;
                        VEC t;
                        VEC q;
                        float h;
                        float min;

                        min = 99999.9f;
                        for (i = 0; i < 2; i++) {
                            t = e;
                            h = getNearLineIndex(0, D_0c2a4350[315 + i].pts, *D_0c2a4350[315 + i].num, &k, &t);
                            if (h < min) {
                                min = h;
                                q = D_0c2a4350[315 + i].pts[k];
                            }
                        }
                        getNearLineIndexAll(&e);
                        if (nlLength(&e, &car->pos) > min) e = q;
                    } else getNearLineIndexAll(&e);
                    e.y += 20.0f;
                    camSetEye(&e, 2);
                }
                if (D_0c1ebf2c == 0) {
                    best = -1;
                    for (i = 0; i < 11; i++) {
                        len = nlLength(&D_0c0e3818[i], &car->pos) * 1.0f;
                        if (len < dist) {
                            dist = len;
                            best = i;
                        }
                    }
                    if (best != -1) {
                        e = D_0c0e3818[best];
                        camSetEye(&e, 2);
                    }
                } else if (D_0c1ebf2c == 1) {
                    best = -1;
                    if (D_0c177210 >= 17) {
                        for (i = 0; i < 10; i++) {
                            len = nlLength(&D_0c0e3a70[i], &car->pos) * 1.0f;
                            if (len < dist) {
                                dist = len;
                                best = i;
                            }
                            if (best != -1) {
                                e = D_0c0e3a70[best];
                                camSetEye(&e, 2);
                            }
                        }
                    } else if (car->pos.y < -40.0f) {
                        for (i = 0; i < 28; i++) {
                            len = nlLength(&D_0c0e3920[i], &car->pos) * 1.0f;
                            if (len < dist) {
                                dist = len;
                                best = i;
                            }
                            if (best != -1) {
                                e = D_0c0e3920[best];
                                camSetEye(&e, 2);
                            }
                        }
                    } else {
                        for (i = 0; i < 11; i++) {
                            len = nlLength(&D_0c0e389c[i], &car->pos) * 1.0f;
                            if (len < dist) {
                                dist = len;
                                best = i;
                            }
                        }
                        if (best != -1) {
                            e = D_0c0e389c[best];
                            camSetEye(&e, 2);
                        }
                    }
                }
                dist -= 50.0f;
                if (dist > 550.0f) dist = 550.0f;
                if (dist < 0.0f) dist = 0.0f;
                D_0c177624 = 6.0f + (550.0f - dist) / 550.0f * ((550.0f - dist) / 550.0f) * 45.0f;
                if (D_0c0e3814) {
                    D_0c177624 = 60.0f;
                    e = car->pos;
                    dir.x = nlFastSin((unsigned short)car->dir) * 300.0f;
                    dir.y = 0.0f;
                    dir.z = nlFastCos((unsigned short)car->dir) * 300.0f;
                    GetCollision(&e, &dir, 1.0f, 0.0f);
                    if (D_0c177210 >= 20) {
                        int k;
                        float h;
                        float min;
                        VEC t;

                        min = 99999.9f;
                        t = e;
                        for (i = 0; i < 2; i++) {
                            h = getNearLineIndex(0, D_0c2a4350[316 + i].pts, *D_0c2a4350[317 + i].num, &k, &t);
                            if (h < min) {
                                min = h;
                                e = D_0c2a4350[317 + i].pts[k];
                            }
                        }
                    } else if (D_0c1ebf2c == 1) {
                        int k;
                        VEC t;
                        VEC q;
                        float h;
                        float min;

                        min = 99999.9f;
                        for (i = 0; i < 2; i++) {
                            t = e;
                            h = getNearLineIndex(0, D_0c2a4350[315 + i].pts, *D_0c2a4350[315 + i].num, &k, &t);
                            if (h < min) {
                                min = h;
                                q = D_0c2a4350[315 + i].pts[k];
                            }
                        }
                        getNearLineIndexAll(&e);
                        if (nlLength(&e, &car->pos) > min) e = q;
                    } else getNearLineIndexAll(&e);
                    e.y += 20.0f;
                    camSetEye(&e, 0);
                    camSetTarget(&car->pos, 0);
                    SetCameraTargetRatio(0.8f, 0.1f);
                    SetCameraMode(1);
                }
            } else {
                camSetTarget(&car->pos, 2);
                dist = nlLength(&D_0c177650.pos, &D_0c17767c.pos);
                best = -1;
                for (i = 0; i < 9; i++) {
                    len = nlLength(&D_0c0e3ae8[i], &car->pos) * 1.2f;
                    if (len < dist) {
                        dist = len;
                        best = i;
                    }
                }
                if (best != -1) {
                    e = D_0c0e3ae8[best];
                    camSetEye(&e, 2);
                }
                dist -= 50.0f;
                if (dist > 550.0f) dist = 550.0f;
                if (dist < 0.0f) dist = 0.0f;
                D_0c177624 = 6.0f + (550.0f - dist) / 550.0f * ((550.0f - dist) / 550.0f) * 45.0f;
                if (D_0c0e3814) {
                    float min;

                    min = 99999.0f;
                    for (i = 0; i < 9; i++) {
                        dist = nlLength(&D_0c0e3ae8[i], &car->pos) * 1.0f;
                        if (dist < min) {
                            min = dist;
                            e = D_0c0e3ae8[best];
                        }
                    }
                    dist = min;
                    dist -= 50.0f;
                    if (dist > 550.0f) dist = 550.0f;
                    if (dist < 0.0f) dist = 0.0f;
                    D_0c177624 = 6.0f + (550.0f - dist) / 550.0f * ((550.0f - dist) / 550.0f) * 45.0f;
                    camSetEye(&e, 0);
                    camSetTarget(&car->pos, 0);
                    SetCameraTargetRatio(0.8f, 0.1f);
                    SetCameraMode(1);
                }
            }
            break;
        }
    case 7:
        break;
    case 9:
        KyaCamera(0);
        break;
    case 10:
        KyaCamera(1);
        break;
    }
    nlPopMatrix(1);
    D_0c0e37f8 = &car->pos;
    D_0c0e37fc = &car->ang;
    D_0c0e3800 = 0;
    D_0c0e3814 = 0;
    nlMatrixMode(3);
    nlUnitMatrix();
    nlPerspectiveX((int)(D_0c177624 * 65536.0f / 360.0f + 0.5f) & 0xffff, D_0c0e37f4, 0.3f, 300.0f);
    D_0c0e37f4 = 4.0f / 3.0f;
    nlPushUnitMatrix();
    switch (D_0c177638) {
    case 4:
        camSetEye(&D_0c1775c0, 0);
        camSetAngles((unsigned short)D_0c1775d8.x, (unsigned short)D_0c1775d8.y, (unsigned short)D_0c1775d8.z, 0);
    case 0: {
            VEC d;

            CalcHomingVector(&D_0c177650);
            CalcHomingAngle(&D_0c1776a8);
            nlTranslateV(&D_0c177650.pos);
            nlRotateAY(D_0c1776a8.pos.y);
            nlRotateAX(D_0c1776a8.pos.x);
            nlRotateAZ(D_0c1776a8.pos.z);
            nlPushMatrix(0);
            nlTranslate(0.0f, 0.0f, -D_0c0e3804);
            nlGetTranslate(&d);
            nlSubVector3op(&D_0c17767c.speed, &d, &D_0c17767c.pos);
            D_0c17767c.pos = d;
            nlPopMatrix(1);
            nlInvertMatrix(0);
            nlGetMatrix(D_0c1775e4);
            break;
        }
    case 1: {
            IVEC a;

            CalcHomingVector(&D_0c177650);
            CalcHomingVector(&D_0c17767c);
            nlLookAt(&D_0c177650.pos, &D_0c17767c.pos, D_0c1776a8.pos.z);
            nlGetMatrix(D_0c1775e4);
            nlInvertMatrix(0);
            GetAng4Mat(&a);
            D_0c1776a8.speed.x = a.x - D_0c1776a8.pos.x;
            D_0c1776a8.speed.y = a.y - D_0c1776a8.pos.y;
            D_0c1776a8.pos.x = a.x;
            D_0c1776a8.pos.y = a.y;
            D_0c0e3804 = nlLength(&D_0c177650.pos, &D_0c17767c.pos);
            break;
        }
    case 2: {
            VEC d;

            CalcHomingVector(&D_0c17767c);
            CalcHomingAngle(&D_0c1776a8);
            nlTranslateV(&D_0c17767c.pos);
            nlRotateAY(D_0c1776a8.pos.y);
            nlRotateAX(D_0c1776a8.pos.x);
            nlRotateAZ(D_0c1776a8.pos.z);
            nlTranslate(0.0f, 0.0f, D_0c0e3804);
            nlGetTranslate(&d);
            nlSubVector3op(&D_0c177650.speed, &d, &D_0c177650.pos);
            D_0c177650.pos = d;
            nlInvertMatrix(0);
            nlGetMatrix(D_0c1775e4);
            break;
        }
    }
    nlPopMatrix(1);
    D_0c1775c0 = D_0c177650.pos;
    D_0c1775cc = D_0c17767c.pos;
    D_0c1775d8.x = D_0c1776a8.pos.x;
    D_0c1775d8.y = D_0c1776a8.pos.y;
    D_0c1775d8.z = D_0c1776a8.pos.z;
    nlMatrixMode(2);
    nlLoadMatrix(D_0c1775e4);
    nlMatrixMode(1);
    nlMakeModelViewMatrix();
    SetNewClippingAngle(D_0c177624);
}

void camSetMode(int mode)
{
    if (D_0c1775e0 != mode) {
        D_0c1775e0 = mode;
        ResetSpark();
        D_0c0e3814 = 1;
    }
}

void SetCameraMode(int mode)
{
    D_0c177638 = mode;
}

void camSetEye(VEC *v, int mode)
{
    if (mode != 0) {
        if (mode == 1) D_0c177650.speed = D_0c095b68;
        D_0c177650.target = *v;
    } else InitHomingVector(&D_0c177650, v);
}

void SetCameraPosVelocity(VEC *v)
{
    D_0c177650.speed = *v;
}

void SetCameraPosRatio(float pull, float keep)
{
    D_0c177650.pull = pull;
    D_0c177650.keep = keep;
}

void camSetTarget(VEC *v, int mode)
{
    if (mode != 0) {
        if (mode == 1) D_0c17767c.speed = D_0c095b68;
        D_0c17767c.target = *v;
    } else InitHomingVector(&D_0c17767c, v);
}

void SetCameraTargetVelocity(VEC *v)
{
    D_0c17767c.speed = *v;
}

void SetCameraTargetRatio(float pull, float keep)
{
    D_0c17767c.pull = pull;
    D_0c17767c.keep = keep;
}

/* The next file starts here. This copy only lets camUpdate reach camSetAngles with bsr and puts the constants in front of it; the build
 * leaves it out (+tail). */
void camSetAngles(int x, int y, int z, int mode)
{
    D_0c1776a8.target.x = x;
    D_0c1776a8.target.y = y;
    D_0c1776a8.target.z = z;
    if (mode == 1) D_0c1776a8.speed = D_0c095b74;
    if (mode == 0) {
        D_0c1776a8.pos = D_0c1776a8.target;
        D_0c1776a8.pull = 1.0f;
        D_0c1776a8.keep = 0.0f;
    }
}
