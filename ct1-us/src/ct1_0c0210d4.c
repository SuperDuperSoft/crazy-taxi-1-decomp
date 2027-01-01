/* @unit 0C0210D4-0C0230BC -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0210D4-0C0230BC: car physics: steering, weight on the wheels, tire forces, turning, wheels on the ground
 * carSteerWheels, carSpreadWheelLoad: first draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;

typedef struct {
    int kind;                   /* 00: the ground under the wheel, -1: none */
    int old;                    /* 04: the ground before */
    float load;                 /* 08: weight on the wheel */
    float weight;               /* 0C: extra weight */
    float press;                /* 10: weight that counts for the grip */
    float limit;                /* 14: most force the tire can make */
    float along;                /* 18: force along the car */
    float drive;                /* 1C: force of the engine */
    float side;                 /* 20: force across the car */
    float share;                /* 24: the wheel's part of the engine's force */
    float grip;                 /* 28: how well the tire holds on this ground */
    float roll;                 /* 2C: force against the turning */
    float y, vy, lift;          /* 30: spring: height, speed, step to the ground */
    float force;                /* 3C: force of the spring */
    float slip;                 /* 40: how far the force is over the limit */
    VEC push;                   /* 44: force on the car */
    VEC turn;                   /* 50: the same for turning the car */
    VEC p5c;
    VEC pt;                     /* 68: where it was before the move */
    VEC up;                     /* 74: how far the ground pushed it */
    unsigned short ang, p82;    /* 80 */
} WHEEL;

typedef struct {
    char p00[0x20];
    int flag;                   /* 20 */
    char p24[0x28];
    float turn_speed;           /* 4C */
    char p50[4];
    int mode;                   /* 54 */
    char p58[4];
    int drive_type;             /* 5C */
    char p60[0xc];
    VEC *axle, *box;            /* 6C: the wheels and the corners, in the car */
    char p74[4];
    VEC pos;                    /* 78 */
    SVEC ang; short p8a;        /* 84 */
    VEC old_pos;                /* 8C */
    SVEC old_ang; short p9e;    /* 98 */
    char pa0[0x54];
    unsigned short yaw;         /* F4 */
    SVEC spin;                  /* F6: turning from a hit */
    VEC vel;                    /* FC */
    VEC move;                   /* 108 */
    short steer;                /* 114 */
    char p116[6];
    float brake;                /* 11C */
    int gear;                   /* 120 */
    char p124[4];
    float weight;               /* 128 */
    float radius;               /* 12C */
    float front;                /* 130 */
    float back;                 /* 134 */
    float center;               /* 138 */
    float width;                /* 13C */
    float length;               /* 140 */
    float height;               /* 144 */
    float leanz;                /* 148 */
    float inertia;              /* 14C */
    float leanx;                /* 150 */
    float power;                /* 154 */
    char p158[4];
    float speed;                /* 15C */
    float turns;                /* 160 */
    char p164[4];
    float spin_f, spin_r;       /* 168 */
    float slip;                 /* 170 */
    char p174[0xc];
    float slip_f, grip_f;       /* 180, 184 */
    char p188[4];
    float slip_r, grip_r;       /* 18C, 190 */
    float grip;                 /* 194 */
    short dyaw, droll, dpitch, p19e; /* 198: turning speed */
    WHEEL wheel[4];             /* 1A0 */
    int dash;                   /* 3B0 */
    char p3b4[0x10];
    int p3c4;                   /* 3C4 */
} CAR;

typedef struct { char p0[0x2c]; unsigned char port; } PAD;
typedef struct { char p00[0x18]; float t; int kind; char p20[0x20]; int attr; } HIT;

extern CAR D_0c176e4c;
extern PAD D_0c1ebf6c[];
extern float D_0c08a034[];
extern float D_0c08a04c[];
extern float D_0c08a0ac[];
extern int D_0c177208;
extern VEC D_0c1ebec8;
extern VEC D_0c1ebed4;
extern const VEC D_0c08a484;
extern const SVEC D_0c08a49c;
extern int D_0c1ebf54;
extern float D_0c177230;
extern float D_0c177234;
extern float D_0c177238;
extern float D_0c17723c;
extern float D_0c177240;
extern float D_0c177244;
extern float D_0c177248;

void nlPushMatrix(int n);
void nlPopMatrix(int n);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlCalcVector(VEC *in, VEC *out);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
float nlScalor(VEC *v);
int nlArcTan(float x);
void ndPuru2Start(int port, int kind, int n);
void nlPushUnitMatrix(void);
void nlSetTranslate(VEC *v);
void nlCalcPoint(VEC *in, VEC *out);
void nlAddVector3op(VEC *out, VEC *a, VEC *b);
HIT *GetCollision(VEC *pos, VEC *dir, float a, float b);
HIT *GetCollisionFirst(VEC *pos, VEC *dir, float r);
void PutCollisionEffect(VEC *pos, VEC *vel, int type);

float _builtin_fabsf(float x);
float _builtin_sqrtf(float x);

void carSteerWheels(CAR *car)
{
    WHEEL *w = car->wheel;

    if (car->drive_type != 3) {
        w->ang = car->steer;
        w++;
        w->ang = car->steer;
        w++;
        if (car->steer < 0x600 && car->steer > -0x600) {
            w->ang = car->steer * 0.37f;
            w++;
            w->ang = car->steer * 0.37f;
        } else if (car->steer > 0) {
            w->ang = -((car->steer - 0x600) * 0.16f) + 568.32f;
            w++;
            w->ang = -((car->steer - 0x600) * 0.16f) + 568.32f;
        } else {
            w->ang = -((car->steer + 0x600) * 0.16f) - 568.32f;
            w++;
            w->ang = -((car->steer + 0x600) * 0.16f) - 568.32f;
        }
    } else {
        car->wheel[1].ang = car->steer * 0.1f;
        car->wheel[0].ang = car->steer * 0.1f;
        car->wheel[3].ang = -car->steer;
        car->wheel[2].ang = -car->steer;
    }
}

void carSpreadWheelLoad(float side, float front, float load)
{
    CAR *car = &D_0c176e4c;
    WHEEL *w = car->wheel;

    w->weight = (1.0f - side) * (1.0f - front) * load;
    w++;
    w->weight = side * (1.0f - front) * load;
    w++;
    w->weight = (1.0f - side) * front * load;
    w++;
    w->weight = side * front * load;
}

void carLoadTransfer(CAR *car)
{
    WHEEL *w = car->wheel;
    VEC v, a;
    float f, x, z;
    int i, n;

    nlPushMatrix(0);
    nlRotateAY(-car->ang.y);
    nlSubVector3op(&v, &car->vel, &car->move);
    nlCalcVector(&v, &a);
    nlPopMatrix(1);
    if (car->flag & 0x801f7ffe) {
        a.x *= 0.195f;
        a.y *= 0.195f;
        a.z *= 0.195f;
    }
    f = nlScalor(&v);
    if (f > 0.5f) {
        if (f < 1.0f) n = 3;
        else if (f < 1.5f) n = 5;
        else n = 7;
        ndPuru2Start(D_0c1ebf6c[0].port, 0x10000000, n);
    }
    z = car->weight * a.z * car->height / (car->front + car->back);
    if (z > 120.0f) z = 120.0f;
    if (z < -180.0f) z = -180.0f;
    if (z >= 0.0f) {
        car->center = car->back * (z / car->weight) * 1.0f;
        if (car->center > car->back * 0.55f) car->center = car->back * 0.55f;
    } else {
        car->center = car->front * (z / car->weight) * 1.0f;
        if (car->center < -(car->front * 0.55f)) car->center = -(car->front * 0.55f);
    }
    x = car->weight * a.x * car->height / car->length;
    if (x > 180.0f) x = 180.0f;
    if (x < -180.0f) x = -180.0f;
    car->move = car->vel;
    if (car->mode == 0 || car->mode == 3) {
        z = 0.0f;
        x = 0.0f;
    }
    w[0].load = car->weight * 0.25f - z * 1.5f - x * 0.4f;
    w[1].load = car->weight * 0.25f - z * 1.5f + x * 0.4f;
    w[2].load = z * 1.5f + car->weight * 0.25f - x * 0.4f;
    w[3].load = z * 1.5f + car->weight * 0.25f + x * 0.4f;
    w[0].press = car->weight * 0.25f - z * 0.89f - x * 0.1f;
    w[1].press = car->weight * 0.25f - z * 0.89f + x * 0.1f;
    w[2].press = z * 0.89f + car->weight * 0.25f - x * 0.1f;
    w[3].press = z * 0.89f + car->weight * 0.25f + x * 0.1f;
    car->grip = 0.0f;
    for (i = 0; i < 4; w++, i++) {
        w->load += w->weight;
        w->weight = 0.0f;
        if (i < 2) w->grip = (D_0c08a04c + w->kind)[1] * car->grip_f;
        else w->grip = (D_0c08a04c + w->kind)[1] * car->grip_r;
        car->grip += w->grip;
        w->roll = (D_0c08a0ac + w->kind)[1] * w->press * car->radius;
        if (i < 2) w->limit = w->grip * w->press * car->radius * 0.1775f;
        else w->limit = w->grip * w->press * car->radius * 0.198799968f;
        if (_builtin_fabsf(car->speed) > 11.0f) {
            f = _builtin_fabsf(car->speed) / 11.0f;
            w->roll *= f * f * f;
            f = 11.0f / _builtin_fabsf(car->speed);
            w->limit *= f * f * f;
        }
    }
    car->grip *= 0.25f;
}

void carCorneringForce(WHEEL *w, short ang)
{
    float f, s;

    if (ang >= 0) {
        if (ang < 0x480) {
            f = (float)ang * 0.000224946518f;
        } else {
            f = (1.0f - (float)nlArcTan((ang - 0x500) / 5888.0f) / 16384.0f) * (ang - 0x500) * 9.104978017e-05f + 0.287931502f;
        }
        if (w->press < 30.6122456f) {
            s = w->press * 0.2f;
        } else if (w->press < 51.02041054f) {
            s = (w->press - 30.6122456f) * (1.0f - (float)nlArcTan((w->press - 30.6122456f) / 20.4081631f) / 16384.0f) * 0.2f + 6.122448683f;
        } else {
            s = -((w->press - 51.02041054f) * 0.2f) + 8.163264751f;
        }
    } else {
        if (ang > -0x480) {
            f = (float)ang * 0.000224946518f;
        } else {
            f = (1.0f - (float)nlArcTan((ang + 0x500) / -5888.0f) / 16384.0f) * (ang + 0x500) * 9.104978017e-05f + -0.287931502f;
        }
        if (w->press < 30.6122456f) {
            s = w->press * 0.2f;
        } else if (w->press < 51.02041054f) {
            s = (w->press - 30.6122456f) * (1.0f - (float)nlArcTan((w->press - 30.6122456f) / 20.4081631f) / 16384.0f) * 0.2f + 6.122448683f;
        } else {
            s = -((w->press - 51.02041054f) * 0.2f) + 8.163264751f;
        }
    }
    s *= 0.994999975f;
    if (s < 0.2f) s = 0.2f;
    w->side = f * s;
}

float carSlipRatio(float a, float b)
{
    float max = 1.0f, lim = 80.0f, r;

    if (b <= a) {
        if (a != 0.0f) {
            r = _builtin_fabsf((a - b) / a);
            if (_builtin_fabsf(a) < lim) r *= _builtin_fabsf(a / 75.0f);
        } else if (b == 0.0f) {
            r = 0.0f;
        } else {
            r = _builtin_fabsf(b / 75.0f) * max;
        }
    } else {
        if (b != 0.0f) {
            r = _builtin_fabsf((b - a) / b);
            if (_builtin_fabsf(b) < lim) r *= _builtin_fabsf(b / 75.0f);
        } else if (a == 0.0f) {
            r = 0.0f;
        } else {
            r = _builtin_fabsf(a / 75.0f) * max;
        }
    }
    if (r > max) r = max;
    return r;
}

float carSpeedGripScale(float x)
{
    float g;

    x *= 0.0059999995f;
    if (x <= 100.0f) {
        g = x * 0.002f + 1.0f;
    } else if (x <= 170.0f) {
        g = (x - 100.0f) * 0.007142857f + 1.2f;
    } else {
        g = (x - 170.0f) * 0.0014285714f + 1.7f;
    }
    return g;
}

float carGripCurve(float x)
{
    float g;

    if (x < 0.01f) {
        g = 1.07f - x * 21.0f;
    } else if (x < 0.06f) {
        g = (x - 0.01f) * 2.0f + 0.86f;
    } else if (x < 0.11f) {
        g = (x - 0.06f) * 2.0f + 0.96f;
    } else if (x < 0.21f) {
        g = 1.06f - (x - 0.11f) * 1.5f;
    } else {
        g = 0.91f - (x - 0.21f) * 0.425f;
    }
    if (g < 0.72f) g = 0.72f;
    return g;
}

void carWheelForces(CAR *car)
{
    int i;
    float spin;
    short a;
    float drag_z;
    float rear;
    float drag_x;
    float way;
    float engine;
    float total;
    float d;
    float vz;
    WHEEL *w;
    float front;
    float x;
    float br;
    float old;
    float force;
    float vx;
    float all;

    carSteerWheels(car);
    carLoadTransfer(car);
    all = front = rear = 0.0f;
    engine = car->power * D_0c08a034[car->gear]; w = car->wheel;
    for (i = 0; i < 4; w++, i++) {
        if (i <= 1) br = -(car->brake * 26.4999981f);
        else br = -(car->brake * 39.7499962f);
        w->drive = engine * w->share;
        if (i <= 1) spin = car->spin_f;
        else spin = car->spin_r;
        if (car->speed >= 0.0f) a = w->ang + car->ang.y - car->yaw;
        else a = -(w->ang + car->ang.y - car->yaw);
        carCorneringForce(w, a);
        if (i >= 2) w->side *= 1.02f;
        if (_builtin_fabsf(car->speed) < 0.35f) w->side *= _builtin_fabsf(car->speed) / 0.35f;
        w->side *= car->radius;
        if (car->dash == 2) {
            w->side *= 0.8f;
            if (i >= 2) w->drive *= 3.0f;
        }
        nlPushMatrix(0);
        nlRotateAY(car->yaw - car->ang.y - w->ang);
        nlRotateAX(car->ang.x);
        nlRotateAZ(car->ang.z);
        D_0c1ebec8.x = D_0c1ebec8.y = 0.0f;
        D_0c1ebec8.z = car->turns;
        nlCalcVector(&D_0c1ebec8, &D_0c1ebed4);
        vz = D_0c1ebed4.z;
        vx = D_0c1ebed4.x;
        nlPopMatrix(1);
        if (spin != 0.0f) {
            if (spin < 0.0f) force = -(br * 2.0f);
            else force = br * 2.0f;
        } else {
            force = 0.0f;
        }
        d = spin - vz;
        if (w->kind != -1) {
            if (d != 0.0f) {
                if (d > 0.0f) force -= w->roll * carSpeedGripScale(_builtin_fabsf(d * car->radius * 6.283f)) * 2.0f;
                else force += w->roll * carSpeedGripScale(_builtin_fabsf(d * car->radius * 6.283f)) * 2.0f;
                force -= w->press * w->grip * (d / 3600.0f) * car->radius * 2.5f;
                if (car->dash == 4) force *= 0.8f;
            }
        }
        if (i <= 1) front += (w->drive + force) / 6.28318f;
        else rear += (w->drive + force) / 6.28318f;
        if (car->dash == 2) w->along = w->press * w->grip * ((spin - vz) / 3600.0f) * car->radius * 13.0f;
        else if (car->dash == 4) w->along = w->press * w->grip * ((spin - vz) / 3600.0f) * car->radius * 2.5f;
        else w->along = w->press * w->grip * ((spin - vz) / 3600.0f) * car->radius * 5.5f;
        if (car->gear == 0) {
            if (w->along > 0.0f) w->along = 0.0f;
        } else {
            if (w->along < 0.0f) w->along = 0.0f;
        }
        if (vz != 0.0f) {
            if (vz > 0.0f) {
                way = br;
                drag_z = -(w->roll * carSpeedGripScale(_builtin_fabsf(vz) * car->radius * 6.283f) * 1.5f);
            } else {
                way = -br;
                drag_z = w->roll * carSpeedGripScale(_builtin_fabsf(vz) * car->radius * 6.283f) * 1.5f;
            }
        } else {
            drag_z = way = 0.0f;
        }
        if (vx != 0.0f) {
            if (car->dash == 2) {
                if (vx > 0.0f) drag_x = -(w->roll * carSpeedGripScale(_builtin_fabsf(vx) * car->radius * 6.283f) * 32.0f);
                else drag_x = w->roll * carSpeedGripScale(_builtin_fabsf(vx) * car->radius * 6.283f) * 32.0f;
            } else if (car->dash == 4) {
                if (vx > 0.0f) drag_x = -(w->roll * carSpeedGripScale(_builtin_fabsf(vx) * car->radius * 6.283f) * 1.0f);
                else drag_x = w->roll * carSpeedGripScale(_builtin_fabsf(vx) * car->radius * 6.283f) * 1.0f;
            } else {
                if (vx > 0.0f) drag_x = -(w->roll * carSpeedGripScale(_builtin_fabsf(vx) * car->radius * 6.283f) * 7.0f);
                else drag_x = w->roll * carSpeedGripScale(_builtin_fabsf(vx) * car->radius * 6.283f) * 7.0f;
            }
        } else {
            drag_x = 0.0f;
        }
        if (w->drive != 0.0f || w->side != 0.0f) {
            total = _builtin_sqrtf((w->drive + way) * (w->drive + way) + w->side * w->side);
        } else if (w->drive == 0.0f) {
            total = w->side;
        } else {
            total = 0.0f;
        }
        if (w->limit == 0.0f) {
            way = w->side = 0.0f;
            w->along = 0.0f;
            w->slip = 1.0f;
        } else {
            w->slip = (total - w->limit) / w->limit;
            if (total > w->limit) {
                if (total != 0.0f) {
                    if (car->dash == 2) {
                        w->along *= w->limit / total * 1.94f;
                        w->side *= w->limit / total * 0.06f;
                        way *= w->limit / total * 1.94f;
                    } else {
                        w->along *= w->limit / total;
                        w->side *= w->limit / total;
                        way *= w->limit / total;
                    }
                }
            }
        }
        car->slip += w->slip;
        nlPushMatrix(0);
        if (car->dash != 2) nlRotateAY(w->ang);
        nlRotateAX(car->ang.x);
        nlRotateAZ(car->ang.z);
        D_0c1ebec8.x = w->side;
        D_0c1ebec8.y = 0.0f;
        D_0c1ebec8.z = w->along;
        nlCalcVector(&D_0c1ebec8, &w->push);
        nlPopMatrix(1);
        nlPushMatrix(0);
        nlRotateAY(car->ang.y - car->yaw + w->ang);
        nlRotateAX(car->ang.x);
        nlRotateAZ(car->ang.z);
        D_0c1ebec8.x = w->side + drag_x;
        D_0c1ebec8.y = 0.0f;
        D_0c1ebec8.z = w->along + (drag_z + way);
        nlCalcVector(&D_0c1ebec8, &w->turn);
        nlPopMatrix(1);
        all += w->turn.z / 6.28318f;
    }
    car->slip *= 0.25f;
    if (car->slip > 1.0f) car->slip = 1.0f;
    car->spin_f += front;
    car->spin_r += rear;
    old = car->turns;
    car->turns += all;
    if ((old > 0.0f && car->turns < 0.0f) || (old < 0.0f && car->turns > 0.0f)) car->turns = 0.0f;
    car->speed = car->turns / 3600.0f * car->radius * 6.283f;
}

void carInitDriveSplit(CAR *car)
{
    switch (car->drive_type) {
    case 0:
    default:
        car->wheel[1].share = car->wheel[0].share = 0.0f;
        car->wheel[3].share = car->wheel[2].share = 0.5f;
        break;
    case 1:
        car->wheel[1].share = car->wheel[0].share = 0.5f;
        car->wheel[3].share = car->wheel[2].share = 0.0f;
        break;
    case 2:
        if (D_0c177208 < 4) {
            car->wheel[1].share = car->wheel[0].share = 0.115f;
            car->wheel[3].share = car->wheel[2].share = 0.385f;
        } else {
            car->wheel[1].share = car->wheel[0].share = 0.08f;
            car->wheel[3].share = car->wheel[2].share = 0.42f;
        }
        break;
    case 3:
        if (D_0c177208 < 4) {
            car->wheel[1].share = car->wheel[0].share = 0.225f;
            car->wheel[3].share = car->wheel[2].share = 0.275f;
        } else {
            car->wheel[1].share = car->wheel[0].share = 0.2f;
            car->wheel[3].share = car->wheel[2].share = 0.3f;
        }
        break;
    }
}

void carWheelSlip(CAR *car)
{
    nlPushMatrix(0);
    nlRotateAY(car->ang.y - car->yaw);
    nlRotateAX(car->ang.x);
    nlRotateAZ(car->ang.z);
    D_0c1ebec8.x = 0.0f;
    D_0c1ebec8.y = 0.0f;
    D_0c1ebec8.z = car->turns;
    nlCalcVector(&D_0c1ebec8, &D_0c1ebed4);
    nlPopMatrix(1);
    if (car->wheel[1].kind != -1 || car->wheel[0].kind != -1) car->slip_f = carSlipRatio(car->spin_f, D_0c1ebed4.z);
    else car->slip_f = 0.0f;
    if (car->wheel[3].kind != -1 || car->wheel[2].kind != -1) car->slip_r = carSlipRatio(car->spin_r, D_0c1ebed4.z);
    else car->slip_r = 0.0f;
    car->grip_f = carGripCurve(car->slip_f);
    car->grip_r = carGripCurve(car->slip_r);
}

void carFlipTravelDir(CAR *car)
{
    int d = (unsigned short)(car->yaw - car->ang.y);

    if (d > 0x4000 && d < 0xc000) {
        car->yaw += 0x8000;
        car->turns = -car->turns;
        car->speed = -car->speed;
    }
}

void carCalcInertia(CAR *car)
{
    car->inertia = 1.0f / (car->weight * (car->length * car->length + car->width * car->width) / 12.0f);
    car->leanz = 1.0f / (car->weight * (car->height * car->height + car->width * car->width) / 12.0f);
    car->leanx = 1.0f / (car->weight * (car->height * car->height + car->length * car->length) / 12.0f);
}

void carAngularMotion(CAR *car)
{
    WHEEL *w = car->wheel;
    SVEC *a = &car->ang;
    WHEEL *p1 = w + 1;
    WHEEL *p3;
    float t;
    float slip;
    float u;
    float f;
    float s;

    t = (p1->push.x + w[0].push.x) * (car->front + car->center);
    p3 = w + 3;
    u = (p3->push.x + w[2].push.x) * (car->back - car->center);
    t -= u; f = t * car->inertia;
    car->dyaw += f / 6.28318f * 65535.0f;
    if (car->dash == 4) {
        slip = (1.0f - car->grip) * 0.1f;
        if (slip > 0.05f)
            slip = 0.05f;
        if (slip < 0.0f)
            slip = 0.0f;
        car->dyaw *= slip + 0.83f;
    } else {
        slip = (1.0f - car->grip) * 0.1f;
        if (slip > 0.08f)
            slip = 0.08f;
        if (slip < 0.0f)
            slip = 0.0f;
        car->dyaw *= 0.73f + slip;
    }
    car->turn_speed = car->dyaw * 0.0000958738f;
    if (D_0c1ebf54 == 1 && (car->mode == 0 || car->mode == 3))
        car->spin.y = car->dyaw = 0;
    a->y += car->dyaw + car->spin.y;
    a->x += car->dpitch + car->spin.x;
    a->z += car->droll + car->spin.z;
    car->spin = D_0c08a49c;
    if ((short)a->x > 0x2100) {
        a->x = 0x2100;
        car->dpitch = (int)-(_builtin_fabsf(car->dpitch) * 0.7f) - 8;
        car->spin.x = (int)-(_builtin_fabsf(car->spin.x) * 0.7f) + 0xfff8;
    } else if ((short)a->x < -0x2100) {
        a->x = -0x2100;
        car->dpitch = (int)(_builtin_fabsf(car->dpitch) * 0.7f) + 8;
        car->spin.x = (int)(_builtin_fabsf(car->spin.x) * 0.7f) + 8;
    }
    if ((short)a->z > 0x2700) {
        a->z = 0x2700;
        car->droll = (int)-(_builtin_fabsf(car->droll) * 0.65f) - 8;
        car->spin.z = (int)-(_builtin_fabsf(car->spin.z) * 0.65f) + 0xfff8;
    } else if ((short)a->z < -0x2700) {
        a->z = 0xd900;
        car->droll = (int)(_builtin_fabsf(car->droll) * 0.65f) + 8;
        car->spin.z = (int)(_builtin_fabsf(car->spin.z) * 0.65f) + 8;
    }
    if (D_0c1ebf54 != 0) {
        if ((short)a->z > 0x2000)
            car->spin.z -= 8;
        else if ((short)a->z < -0x2000)
            car->spin.z += 8;
        if ((short)a->x > 0x1c00)
            car->spin.x -= 8;
        else if ((short)a->x < -0x1c00)
            car->spin.x += 8;
    }
    if (car->dash == 4) {
        float part = 0.78f;
        t = (p1->turn.x + w[0].turn.x) * part;
        u = (p3->turn.x + w[2].turn.x) * part;
    } else {
        t = w[1].turn.x + w[0].turn.x;
        u = p3->turn.x + w[2].turn.x;
    }
    s = t + u;
    if (s != 0.0f) {
        f = car->speed * car->speed * car->weight * 2.15f / s;
        if (f >= 0.0f && f < 75.0f)
            f = 75.0f;
        if (f < 0.0f && f > -75.0f)
            f = -75.0f;
        car->yaw += (int)(car->speed / (f * 6.28318f) * 65535.0f);
    }
}

void carWheelCollision(CAR *car)
{
    VEC to, dir, dir2, tilt, push, spare;   /* spare: not used, but the stack has room for it */
    HIT *col;
    VEC *box;
    WHEEL *w;
    int i;
    unsigned int attr;
    int k;
    float sum;
    float d;
    float max;
    float len;
    float drop;
    float t;
    float down;

    sum = 0.0f;
    drop = 0.0f;
    down = 0.0f;
    max = 0.0f;

    nlPushMatrix(0);
    nlRotateAY(car->ang.y);
    nlRotateAX(car->ang.x);
    nlRotateAZ(car->ang.z);
    D_0c1ebec8.z = 0.0f; D_0c1ebec8.x = 0.0f;
    D_0c1ebec8.y = -0.11f;
    nlCalcVector(&D_0c1ebec8, &tilt);
    nlPopMatrix(1);

    nlPushMatrix(0);
    nlSetTranslate(&car->old_pos);
    nlRotateAY(car->old_ang.y);
    nlRotateAX(car->old_ang.x);
    nlRotateAZ(car->old_ang.z);
    w = car->wheel;
    for (i = 0; i < 4; i++) {
        nlCalcPoint(&car->box[i], &w->pt);
        w++;
    }
    nlPopMatrix(1);

    nlPushMatrix(0);
    nlAddVector3op(&D_0c1ebec8, &car->pos, &car->vel);
    nlSetTranslate(&D_0c1ebec8);
    nlRotateAY(car->ang.y);
    nlRotateAX(car->ang.x);
    nlRotateAZ(car->ang.z);
    w = car->wheel;
    push = D_0c08a484;
    for (i = 0; i < 4; i++) {
        nlCalcPoint(&car->box[i], &D_0c1ebed4);
        nlSubVector3op(&dir, &D_0c1ebed4, &w->pt);
        to = w->pt;
        dir2 = dir;
        w->old = w->kind;
        col = GetCollision(&to, &dir, 1.0f, 4.0f);
        attr = k = col->attr;
        if (col->t < 0.0f && !(k & 0x54)) {
            to = w->pt;
            dir = dir2;
            col = GetCollision(&to, &dir, 1.0f, 0.0f);
            col->attr |= attr;
        }
        if (col->attr & 0x3c57)
            PutCollisionEffect(&to, &car->vel, 0);
        else if (col->attr & 0x3a8)
            PutCollisionEffect(&to, &car->vel, 1);
        if (dir2.y < 0.0f && dir.y >= 0.0f)
            sum += _builtin_fabsf(car->vel.y) * 0.05f;
        nlPushUnitMatrix();
        nlRotateAZ(-car->ang.z);
        nlRotateAX(-car->ang.x);
        nlRotateAY(-car->ang.y);
        nlSubVector3op(&D_0c1ebec8, &D_0c1ebed4, &to);
        nlCalcVector(&D_0c1ebec8, &w->up);
        nlPopMatrix(1);
        len = nlScalor(&w->up);
        if (len >= max && len < 20.0f) {
            nlSubVector3op(&push, &to, &w->pt);
            max = len;
        }
        w++;
    }
    nlPopMatrix(1);

    nlPushMatrix(0);
    nlAddVector3op(&D_0c1ebec8, &car->pos, &push);
    nlSetTranslate(&D_0c1ebec8);
    nlRotateAY(car->ang.y);
    nlRotateAX(car->ang.x);
    nlRotateAZ(car->ang.z);
    w = car->wheel;
    for (i = 0; i < 4; i++) {
        w->y += w->vy;
        w->force = 0.0f;
        d = D_0c177240;
        if (w->y > d) {
            w->y = d;
            w->vy *= -0.05f;
        } else if (w->y < D_0c177248) {
            if (i < 2)
                w->force += (D_0c177248 - w->y) * D_0c177230 * 0.1f;
            else
                w->force += (D_0c177248 - w->y) * D_0c177234 * 0.1f;
            w->vy *= -0.1f;
            w->y = D_0c177248;
        }
        D_0c1ebec8.x = car->axle[i].x;
        D_0c1ebec8.y = car->radius + 3.3f;
        D_0c1ebec8.z = car->axle[i].z;
        nlCalcPoint(&D_0c1ebec8, &to);
        nlPushUnitMatrix();
        nlRotateAY(car->ang.y);
        nlRotateAX(car->ang.x);
        nlRotateAZ(car->ang.z);
        D_0c1ebec8.x = 0.0f;
        D_0c1ebec8.y = -w->y - car->radius - 5.0f;
        D_0c1ebec8.z = 0.0f;
        nlCalcVector(&D_0c1ebec8, &dir);
        nlPopMatrix(1);
        col = GetCollisionFirst(&to, &dir, 0.0f);
        if (col->kind != -1) {
            w->lift = (w->y + car->radius + 5.0f) * col->t - car->radius - w->y - 4.0f;
            w->kind = col->kind;
        } else {
            w->lift = 0.0f;
            w->kind = -1;
        }
        w++;
    }
    nlPopMatrix(1);

    w = car->wheel;
    for (i = 0; i < 4; i++) {
        w->y += w->lift;
        if (w->y < D_0c177248) {
            if (i < 2)
                w->force -= w->lift * D_0c177230 * 0.5f;
            else
                w->force -= w->lift * D_0c177234 * 0.5f;
            sum += (D_0c177248 - w->y) * 0.25f;
            down += D_0c177248 - w->y;
            w->up.y += (D_0c177248 - w->y) * 1.0f;
            w->y = D_0c177248;
            w->vy = _builtin_fabsf(w->vy) * 0.1f;
        }
        while (0) ;             /* no code, but it is needed for the same registers */
        if (i < 2) {
            if (w->kind != -1)
                w->vy -= (w->load + (w->y - D_0c177244) * D_0c177230) / D_0c177230;
            else
                w->vy -= (w->y - D_0c177244) * D_0c177230 / D_0c177230;
            if (w->vy < 0.0f)
                w->vy *= D_0c177238;
            else
                w->vy *= D_0c177238 * 0.8f;
        } else {
            if (w->kind != -1)
                w->vy -= (w->load + (w->y - D_0c177244) * D_0c177234) / D_0c177234;
            else
                w->vy -= (w->y - D_0c177244) * D_0c177234 / D_0c177234;
            if (w->vy >= 0.0f)
                w->vy *= D_0c17723c * 0.8f;
            else
                w->vy *= D_0c17723c;
        }
        if (w->kind != -1) {
            if (i < 2)
                w->force += w->vy * D_0c177230;
            else
                w->force += w->vy * D_0c177234;
            sum += w->vy * 0.25f;
        } else {
            drop -= 0.0275f;
            w->vy -= tilt.y * 0.9f;
            if (i < 2)
                w->force += tilt.y * (car->weight * 0.3125f);
            else
                w->force += tilt.y * (car->weight * 0.25f);
        }
        w++;
    }

    nlPushMatrix(0);
    nlRotateAY(car->ang.y);
    nlRotateAX(car->ang.x);
    nlRotateAZ(car->ang.z);
    D_0c1ebec8.x = D_0c1ebec8.z = 0.0f;
    D_0c1ebec8.y = sum;
    nlCalcVector(&D_0c1ebec8, &dir);
    car->vel.y += dir.y;
    D_0c1ebec8.y += down;
    nlCalcVector(&D_0c1ebec8, &dir);
    nlPopMatrix(1);
    car->vel.y += drop;
    car->pos.x += push.x + dir.x;
    car->pos.z += push.z + dir.z;
    car->pos.y += push.y + dir.y;

    w = car->wheel;
    t = w[1].force + w[0].force;
    t -= w[3].force + w[2].force;
    t *= (car->axle[1].z - car->axle[3].z);
    t *= car->leanz;
    car->dpitch -= t / 6.28318f * 65535.0f;
    car->dpitch *= 0.73f;
    t = w[1].force + w[3].force;
    t -= w[0].force + w[2].force;
    t *= (car->axle[0].x - car->axle[1].x);
    t *= car->leanx;
    car->droll -= t / 6.28318f * 65535.0f;
    car->droll *= 0.76f;
}
