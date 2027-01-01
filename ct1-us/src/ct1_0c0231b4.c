/* @unit 0C0231B4-0C024710 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0231B4-0C024710: car: keep it on the ground (or put it back on a road), where it starts, and its
 * work of every frame. One source file: the three functions share their constants.
 * carGroundCheck follows Crazy Taxi 2's 0c013b2c. */

typedef struct { float x, y, z; } VEC;
typedef struct { unsigned short x, y, z; } SVEC;
typedef struct { VEC pos; SVEC ang; short pad; } PLACE;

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
    unsigned short ang, p82;             /* 80 */
} WHEEL;

typedef struct {
    VEC hit_pos;                /* 00: for the collision: where the car is */
    VEC hit_vel;                /* 0C: and how it moves */
    char p18[8];
    int flag;                   /* 20: what it hit */
    int p24;
    int *p28;                   /* 28 */
    int p2c;
    int p30[6];
    VEC hit_turn;               /* 48: turning from the hit */
    int mode;                   /* 54 */
    int p58;
    int drive_type;             /* 5C */
    int seg;                    /* 60: nearest part of the course */
    int area;                   /* 64 */
    int p68;
    VEC *axle, *box;            /* 6C: the wheels and the corners, in the car */
    int p74;
    PLACE now;                  /* 78 */
    PLACE old;                  /* 8C */
    VEC pa0;
    SVEC pac;
    char pb2[0x42];
    unsigned short yaw;                  /* F4 */
    SVEC spin;                  /* F6: turning from a hit */
    VEC vel;                    /* FC */
    VEC move;                   /* 108 */
    short steer;                /* 114 */
    float accel;                /* 118 */
    float brake;                /* 11C */
    int gear;                   /* 120 */
    int p124;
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
    float p158;
    float speed;                /* 15C */
    float turns;                /* 160: turns of a wheel in a minute */
    float p164;
    float spin_f, spin_r;       /* 168 */
    float slip;                 /* 170 */
    float p174, p178, p17c;
    float slip_f, grip_f;       /* 180, 184 */
    float p188;
    float slip_r, grip_r;       /* 18C, 190 */
    float grip;                 /* 194 */
    short dyaw, droll, dpitch, p19e; /* 198: turning speed */
    WHEEL wheel[4];             /* 1A0 */
    int dash;                   /* 3B0 */
} CAR;

typedef struct { VEC pos; VEC n; float t; int kind; } HIT;      /* t: the height */
typedef struct { VEC *point; int *num; void *link; } LINE;      /* one line of the course */
typedef struct { int i0, on; } PAD;
typedef struct { int i0; VEC pos; } START;

extern int D_0c0d9cc0;                  /* how long the car is stuck on something */
extern int D_0c0d9cc4;                  /* how often it was too deep in the ground */
extern int D_0c0d9dc4[5];
extern VEC *D_0c0d9dd8[5];
extern VEC *D_0c0d9dec[5];
extern int D_0c0d9e00;
extern int D_0c0e37f0;
extern VEC D_0c08a484;                  /* zero */
extern SVEC D_0c08a49c;                 /* zero */
extern char D_0c08a10c[];
extern char D_0c08a110[];
extern char *D_0c08cbe8;
extern int D_0c176e48;
extern CAR D_0c176e4c;
extern int D_0c177208;                  /* which car, 4 is the big one */
extern int D_0c17720c;
extern int D_0c177210;                  /* the ground under the first wheel that has one */
extern int D_0c177214;                  /* in the low part of the areas 73, 74, 81, 82 */
extern float D_0c177230;
extern float D_0c177234;
extern float D_0c177238;
extern float D_0c17723c;
extern float D_0c177240;
extern float D_0c177244;                /* height of the spring at rest */
extern float D_0c177248;
extern VEC D_0c1ebec8;
extern VEC D_0c1ebed4;
extern int CourseMode;
extern int MiniGame_No;
extern int D_0c1ebf54;
extern PAD D_0c1ebfd4[];
extern float D_0c1ec014;                /* steering */
extern float D_0c1ec018;                /* accelerator */
extern float D_0c1ec01c;                /* brake */
extern char D_0c1ec07c;
extern START *D_0c1ec520;
extern int D_0c29eec8;                  /* speed in miles */
extern VEC *D_0c29f7e8;
extern int D_0c29f7ec;
extern LINE *D_0c2a4350;
extern int D_0c2a2b10;

float _builtin_fabsf(float x);
float _builtin_sqrtf(float x);

void nlPushMatrix(int n);
void nlPopMatrix(int n);
void nlUnitMatrix(void);
void nlSetTranslate(VEC *v);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlCalcPoint(VEC *in, VEC *out);
float nlLength(VEC *a, VEC *b);
void nlSubVector3op(VEC *out, VEC *a, VEC *b);
float nlScalor(VEC *v);
void nlFastSinCos(int ang, float *s, float *c);
float nlFastSin(int ang);
float nlFastCos(int ang);
HIT *GetCollision2D(VEC *pos, float h);
float getNearLineIndex(int mode, VEC *point, int num, int *index, VEC *pos);
float getNearLineIndexAll(VEC *pos);
int getAreaFromPos(VEC *pos, int area);
int CheckAreaGrid(VEC *pos, int area);
void navi_GetRouteDataC(VEC *pos, int area);
VEC getReplayPoint(void);
void TOANG2(float x, float y, short *ang);
void carCalcInertia(CAR *car);
void carInitDriveSplit(CAR *car);
void carFlipTravelDir(CAR *car);
void carWheelSlip(CAR *car);
void carGearbox(CAR *car);
void carWheelForces(CAR *car);
void carAngularMotion(CAR *car);
void carWheelCollision(CAR *car);
void carBodyTilt(CAR *car);
void carRumble(CAR *car);
void putPlayerCarByView(int n);
void putPlayerCar(int n);
void replay(int n);
void SetColliObj(CAR *car, int n);
void init_CarSound(void);
void exec_CarSound(CAR *car);
void InitEffect(void);
void ExecEffect(WHEEL *w, VEC *v);
void SetEffect(VEC *pos, VEC *vel, int type);
void InitSpark(void);
void ExecSpark(void);
void GS_TripMetor(float d);
void gdc_CoursePointLoadReq(VEC pos, float r);
void pfSetFont(int n);
void pfSize(float x, float y);
void pfCleanString(void);
void pfAddNumber(int n, int m);
void pfAddString(char *s);
float pfLength(char *s);
void pfLocate(float x, float y);
void pfColor(int a, int b, int c, int d);
void pfPuts(char *s);

void carGroundCheck(CAR *car)
{
    VEC front, back, top;
    VEC *tire;
    WHEEL *w;
    HIT *col;
    float max = 0.0f;
    int none, hit;
    int n, i, index, index2;
    float d, min;

    hit = none = 0;
    D_0c177210 = -1;
    nlPushMatrix(0);
    nlSetTranslate(&car->now.pos);
    nlRotateAY(car->now.ang.y);
    nlRotateAX(car->now.ang.x);
    nlRotateAZ(car->now.ang.z);
    w = car->wheel;
    tire = car->axle;
    for (n = 0; n < 4; n++) {
        nlPushMatrix(0);
        D_0c1ebec8.x = tire->x;
        D_0c1ebec8.y = car->radius - w->y + -0.7f;
        D_0c1ebec8.z = tire->z;
        nlCalcPoint(&D_0c1ebec8, &D_0c1ebed4);
        nlPopMatrix(1);
        col = GetCollision2D(&D_0c1ebed4, 20.0f);
        if (col->kind != -1) {
            if (D_0c177210 == -1) {
                D_0c177210 = col->kind;
            }
            if (col->t > D_0c1ebed4.y) {
                hit++;
                if (col->t - D_0c1ebed4.y > max) {
                    if (col->t - D_0c1ebed4.y + 1.0f < 25.0f || D_0c0d9cc4 > 30) {
                        max = col->t - D_0c1ebed4.y + 1.0f;
                        car->droll = 0;
                        car->dyaw = 0;
                        car->dpitch = 0;
                        car->vel.y *= 0.1f;
                        car->speed *= 0.1f;
                        D_0c0d9cc4 = 0;
                    } else {
                        D_0c0d9cc4++;
                    }
                }
            }
        } else {
            none++;
        }
        w++;
        tire++;
    }
    nlPopMatrix(1);
    if (hit == 0) {
        D_0c0d9cc4 = 0;
    }
    if (max > 0.0f) {
        D_0c0d9cc4 = 0;
        car->now.pos.y += max;
        car->old.pos.y = car->now.pos.y;
    }
    if (none > 3) {
        if (CourseMode != 2) {
            if (CourseMode == 1) {
                if (D_0c177210 >= 20) {
                    min = 99999.9f;
                    front = car->now.pos;
                    for (i = 0; i < 2; i++) {
                        d = getNearLineIndex(0, (D_0c2a4350 + i)[317].point, *(D_0c2a4350 + i)[317].num, &index, &front);
                        if (d < min) {
                            min = d;
                            car->now.pos = (D_0c2a4350 + i)[317].point[index];
                        }
                    }
                } else {
                    min = 99999.9f;
                    for (i = 0; i < 2; i++) {
                        front = car->now.pos;
                        d = getNearLineIndex(0, (D_0c2a4350 + i)[315].point, *(D_0c2a4350 + i)[315].num, &index2, &front);
                        if (d < min) {
                            min = d;
                            /* the *& is a stand-in: it only gives the original registers */
                            *&back = (D_0c2a4350 + i)[315].point[index2];
                        }
                    }
                    front = car->now.pos;
                    getNearLineIndexAll(&front);
                    if (nlLength(&front, &car->now.pos) > min) {
                        car->now.pos = back;
                    } else {
                        car->now.pos = front;
                    }
                }
            } else {
                getNearLineIndexAll(&car->now.pos);
            }
            car->now.pos.y += 30.0f;
            car->old.pos = car->now.pos;
        } else {
            getNearLineIndexAll(&car->now.pos);
            car->now.pos.y += 30.0f;
            car->old.pos = car->now.pos;
            if (CourseMode == 2 && MiniGame_No == 3) {
                car->now.ang = D_0c08a49c;
                car->turns = 0.0f;
            }
        }
        car->speed = car->turns = 0.0f;
        car->move = car->vel = D_0c08a484;
    }
    if (_builtin_fabsf(car->vel.y) > 16.5f) {
        if (car->vel.y > 18.0f) {
            car->vel.y = 18.0f;
        } else if (-18.0f > car->vel.y) {
            car->vel.y = -18.0f;
        } else {
            car->vel.y *= 0.85f;
        }
        car->move.y = car->vel.y;
    }
    if (_builtin_fabsf(car->speed) > 14.5f) {
        if (car->speed > 18.0f) {
            car->speed = 18.0f;
        } else if (-18.0f > car->speed) {
            car->speed = -18.0f;
        } else {
            car->speed *= 0.85f;
        }
        nlFastSinCos(car->yaw, &car->vel.x, &car->vel.z);
        car->vel.x *= car->speed;
        car->vel.z *= car->speed;
        car->move = car->vel;
        car->turns = car->speed * 3600.0f / (car->radius * 6.283f);
    }
}

void init_CarMain(void)
{
    CAR *car = &D_0c176e4c;
    WHEEL *w = car->wheel;
    int n;

    D_0c0d9cc4 = D_0c0d9cc0 = D_0c0d9e00 = 0;
    D_0c176e48 = 1;
    car->mode = 3;
    car->p58 = 0;
    car->drive_type = 2;
    car->seg = 0;
    car->area = -1;
    car->p68 = 0;
    if (D_0c177208 < 4) {
        car->axle = D_0c0d9dd8[D_0c177208];
        car->box = D_0c0d9dec[D_0c177208];
        car->p74 = D_0c0d9dc4[D_0c177208];
        D_0c177238 = 0.18f;
        D_0c17723c = 0.175f;
        D_0c177230 = 23.0f;
        D_0c177234 = 24.0f;
        D_0c177240 = 4.2f;
        D_0c177244 = 3.5f;
        D_0c177248 = 0.0f;
    } else {
        car->axle = D_0c0d9dd8[4];
        car->box = D_0c0d9dec[4];
        car->p74 = D_0c0d9dc4[4];
        D_0c177238 = 0.1f;
        D_0c17723c = 0.095f;
        D_0c177230 = 27.0f;
        D_0c177234 = 26.0f;
        D_0c177240 = 2.8f;
        D_0c177244 = 2.3f;
        D_0c177248 = 0.0f;
    }
    car->now.ang = D_0c08a49c;
    switch (CourseMode) {
    case 0:
    default:
        switch (D_0c1ec07c) {
        case 0:
            car->now.ang.y = 0x4000;
            car->now.pos = D_0c29f7e8[100];
            car->now.pos.y += 20.0f;
            break;
        case 1:
            if (D_0c17720c != 1 || MiniGame_No == 15) {
                car->now.ang.y = 0x5000;
                car->now.pos = *(D_0c29f7e8 + D_0c29f7ec - 1);
                car->now.pos.z += 135.0f;
                if (D_0c177208 < 4) {
                    car->now.pos.y += 0.2f;
                } else {
                    car->now.pos.y += 0.1f;
                }
            } else {
                car->now.ang.y = 0xd000;
                car->now.pos = D_0c29f7e8[2];
                car->now.pos.z -= 140.0f;
                if (D_0c177208 < 4) {
                    car->now.pos.y += 0.2f;
                } else {
                    car->now.pos.y += 0.1f;
                }
            }
            break;
        case 2:
            car->now.ang.y = 0x4000;
            car->now.pos = getReplayPoint();
            car->now.pos.y += 20.0f;
            break;
        }
        break;
    case 1:
        if (D_0c17720c != 1) {
            car->now.pos.x = 288.46f;
            car->now.pos.y = 2304.12f;
            car->now.pos.z = 4535.49f;
            car->now.ang.y = 0x349f;
            car->now.ang.x = 0xf866;
            car->now.ang.z = 0xfe8c;
        } else {
            car->now.pos.x = -1087.71f;
            car->now.pos.y = 102.08f;
            car->now.pos.z = -6556.46f;
            car->now.ang.y = 0x0c69;
        }
        if (D_0c177208 < 4) {
            car->now.pos.y += 0.2f;
        } else {
            car->now.pos.y += 0.1f;
        }
        car->old.pos = car->now.pos;
        break;
    case 2:
        car->now.ang.y = 0;
        car->now.pos = D_0c1ec520->pos;
        car->now.pos.y += 50.0f;
        break;
    }
    car->old = car->now;
    car->pac = D_0c08a49c;
    car->pa0 = D_0c08a484;
    car->yaw = car->now.ang.y;
    car->spin = D_0c08a49c;
    car->vel = D_0c08a484;
    car->move = car->vel;
    car->brake = car->accel = car->steer = 0;
    car->gear = 1;
    car->p124 = 0;
    if (D_0c177208 < 4) {
        car->weight = 2000.0f / 9.8f;
        car->radius = 2.87f;
        car->height = 15.0f;
        car->front = 15.5f;
        car->back = 17.5f;
        car->center = 0.0f;
        car->width = 40.0f;
    } else {
        car->weight = 2100.0f / 9.8f;
        car->radius = 3.6f;
        car->height = 11.0f;
        car->front = 14.5f;
        car->back = 13.5f;
        car->center = 0.0f;
        car->width = 32.0f;
    }
    car->length = 25.0f;
    carCalcInertia(car);
    car->speed = 0.0f;
    car->p164 = car->spin_f = car->spin_r = 0.0f;
    car->p158 = 0.0f;
    car->turns = 0.0f;
    car->power = 0.0f;
    car->slip = car->p174 = 0.0f;
    car->p178 = 1.0f;
    car->p17c = car->slip_f = 0.0f;
    car->grip_f = 1.0f;
    car->p188 = car->slip_r = 0.0f;
    car->grip_r = 1.0f;
    car->grip = 1.0f;
    car->dyaw = car->droll = car->dpitch = 0;
    for (n = 4; n != 0; n--) {
        w->old = w->kind = 1;
        w->y = D_0c177244;
        w->vy = 0.0f;
        w->lift = 0.0f;
        w->force = 0.0f;
        w->press = w->load = car->weight * 0.25f;
        w->weight = 0.0f;
        w->limit = w->along = w->drive = w->side = 0.0f;
        w->grip = 0.0f;
        w->roll = 0.0f;
        w->slip = 0.0f;
        w->push = w->turn = w->p5c = w->pt = w->up = D_0c08a484;
        w->ang = w->p82 = 0;
        w++;
    }
    carInitDriveSplit(car);
    car->hit_turn = D_0c08a484;
    car->hit_pos = car->now.pos;
    car->hit_vel = car->vel;
    car->p28 = car->p30;
    car->p2c = 0;
    SetColliObj(car, 0);
    init_CarSound();
    InitEffect();
    InitSpark();
    D_0c177210 = 0;
    D_0c177214 = 0;
}

/* The `if (0U)` lines make no code: they only give the compiler Sega's order of registers and of the loads at the
   entry. D_0c1ebf50.b is D_0c1ebf54 under a second name, so that its address is not kept in a register. */
extern struct { int a, b; } D_0c1ebf50;
void exec_CarMain(void)
{
    WHEEL *w;
    short ang;
    register CAR *car = (CAR *)&D_0c176e4c.hit_pos;
    int n;
    float f, t, spd;
    VEC v, p;

    nlUnitMatrix();
    carGroundCheck(car);
    if (D_0c177208 < 4) {
        putPlayerCarByView(0);
    } else {
        putPlayerCar(0);
    }
    replay(5);
    if (0U) { car->accel = f / 0.06f; }
    f = D_0c1ec014;
    if (f > 0.0f) {
        f = 0.04f - f;
        if (f > 0.0f) f = 0.0f;
        if (f > -0.06f) f = -(f * f) / 0.06f;
        car->steer = f * 4500.0f;
    } else if (f < 0.0f) {
        f = -0.04f - f;
        if (f < 0.0f) f = 0.0f;
        if (f < 0.06f) f = f * f / 0.06f;
        car->steer = f * 4500.0f;
    } else {
        car->steer = 0;
    }
    if (car->steer > 0x1100) car->steer = 0x1100;
    if (car->steer < -0x1100) car->steer = -0x1100;
    car->accel = D_0c1ec018;
    car->accel *= 1.2f;
    car->accel -= 0.2f;
    if (car->accel < 0.0f) car->accel = 0.0f;
    if (car->accel > 1.0f) car->accel = 1.0f;
    car->brake = D_0c1ec01c;
    car->brake *= 1.3f;
    car->brake -= 0.3f;
    if (car->brake < 0.0f) car->brake = 0.0f;
    if (car->brake > 1.0f) car->brake = 1.0f;
    if (car->mode == 0 || car->mode == 3) {
        car->p124 = 0;
    }
    if (car->mode == 1) {
        car->p124 = 1;
        car->mode = 2;
    }
    carRumble(car);
    if (car->mode == 0) {
        car->accel *= 0.01f;
    }
    getNearLineIndex(0, D_0c29f7e8, D_0c29f7ec, &car->seg, &car->now.pos);
    if (CourseMode == 1) {
        car->area = getAreaFromPos(&car->now.pos, car->area);
        if (car->area < 0) car->area = 0;
        if ((D_0c176e4c.area == 73 || D_0c176e4c.area == 74 || D_0c176e4c.area == 81 || D_0c176e4c.area == 82) && D_0c176e4c.now.pos.y < 280.0f) {
            D_0c177214 = 1;
        } else {
            D_0c177214 = 0;
        }
        navi_GetRouteDataC(&car->now.pos, car->area);
    } else {
        car->area = CheckAreaGrid(&car->now.pos, car->area);
    }
    if (car->flag & 0x80067ffe) {
        if (nlLength(&car->now.pos, &car->hit_pos) > 17.5f && D_0c0d9cc0 < 5) {
            car->speed *= 0.85f;
            car->vel.y *= 0.85f;
            nlFastSinCos(car->yaw, &car->vel.x, &car->vel.z);
            car->vel.x *= car->speed;
            car->vel.z *= car->speed;
            D_0c0d9cc0++;
        } else {
            car->old.pos.x = car->now.pos.x = car->hit_pos.x;
            car->old.pos.z = car->now.pos.z = car->hit_pos.z;
            if (_builtin_fabsf(car->now.pos.y - car->hit_pos.y) < 18.0f) {
                car->old.pos.y = car->now.pos.y = car->hit_pos.y;
            }
            if (car->hit_vel.x == 0.0f && car->hit_vel.z == 0.0f) {
                car->speed = 0.0f;
            } else {
                TOANG2(-car->hit_vel.x, car->hit_vel.z, &ang);
                t = _builtin_sqrtf(car->hit_vel.x * car->hit_vel.x + car->hit_vel.z * car->hit_vel.z) * 0.975f;
                if (t > 14.0f) t = 14.0f;
                if (car->flag & 0x7ffe) {
                    car->yaw = ang;
                } else {
                    if (car->flag & 0x80000000) {
                        if (t > 6.0f && D_0c1ebf50.b != 0) {
                            t *= 0.7f;
                        } else {
                            t *= 0.85f;
                        }
                        car->vel.y *= 0.95f;
                    }
                    if (car->speed < 0.0f) {
                        if ((unsigned short)(short)(car->yaw - ang) > 0x4000 && (unsigned short)(short)(car->yaw - ang) < 0xc000) {
                            keep: ;
                        } else {
                            t = -t;
                        }
                    } else {
                        if ((unsigned short)(short)(car->yaw - ang) > 0x4000 && (unsigned short)(short)(car->yaw - ang) < 0xc000) {
                            t = -t;
                        }
                    }
                }
                car->speed = t;
                car->dyaw = car->hit_turn.y * 7822.6705f;
            }
            car->turns = car->speed * 3600.0f / (car->radius * 6.283f);
            if (car->flag & 0x80047ffe) {
                car->dash = 0;
            }
            nlFastSinCos(car->yaw, &car->vel.x, &car->vel.z);
            car->vel.x *= car->speed;
            car->vel.z *= car->speed;
        }
    } else {
        D_0c0d9cc0 = 0;
    }
    carFlipTravelDir(car);
    carWheelSlip(car);
    carFlipTravelDir(car);
    carGearbox(car);
    carWheelForces(car);
    carAngularMotion(car);
    if (_builtin_fabsf(car->speed) <= 0.05f) {
        car->yaw = car->now.ang.y;
    }
    if (car->mode == 0 || car->mode == 3) {
        car->speed = 0.0f;
        if (0U) { carGearbox(car); }
        car->vel.x = car->vel.z = 0.0f;
        car->turns = 0.0f;
        car->spin_f = car->spin_r = 0.0f;
    } else {
        nlFastSinCos(car->yaw, &car->vel.x, &car->vel.z);
        car->vel.x *= car->speed;
        car->vel.z *= car->speed;
    }
    carWheelCollision(car);
    carBodyTilt(car);
    if (D_0c1ebf50.b == 1) if (D_0c0e37f0 != 0) if (D_0c1ebfd4[0].on & 0x400) {
        if (D_0c0d9e00 < 5) {
            D_0c0d9e00++;
        } else if (D_0c0d9e00 >= 5) {
            D_0c0d9e00--;
        }
    }
    if (D_0c0d9e00 >= 5) {
        pfSetFont(0);
        pfSize(1.2f, 1.2f);
        pfCleanString();
        if (0U) {
            car->accel *= 1.2f;
            car->accel *= 1.2f;
            car->accel *= 1.2f;
            CourseMode++;
            nlFastSinCos(car->yaw, &car->vel.x, &car->vel.z);
        }
        spd = _builtin_fabsf(car->turns * car->radius * 0.037697994f) * 0.8f;
        if (D_0c29eec8 == 1) {
            n = spd * 0.62136f;
            pfAddNumber(n, 0);
            pfAddString(D_0c08a10c);
        } else {
            n = spd;
            pfAddNumber(n, 0);
            pfAddString(D_0c08a110);
        }
        pfLocate(540.0f - pfLength(D_0c08cbe8), 425.0f);
        pfColor(-1, -1, -1, -1);
        pfPuts(D_0c08cbe8);
    }
    if (CourseMode == 1 && car->area < 52) {
        t = -35.0f;
        if (car->now.pos.y <= t && car->old.pos.y > t) {
        w = car->wheel;
        for (n = 4; n != 0; n--) {
            p = w->p5c;
            v = car->vel;
            v.y = 0.5f;
            p.y = t;
            if (0U) { SetEffect(&p, &v, 3); }
            SetEffect(&p, &v, 3);
            v.y = 1.0f;
            SetEffect(&p, &v, 3);
            if (0U) { w++; w++; }
            w++;
        }
        }
    }
    car->hit_pos = car->now.pos;
    nlSubVector3op(&car->hit_vel, &car->now.pos, &car->old.pos);
    car->hit_turn.x = car->hit_turn.z = 0.0f;
    car->old = car->now;
    GS_TripMetor(nlScalor(&car->hit_vel));
    if (D_0c1ebf54 == 1 && D_0c2a2b10 == 0) {
        exec_CarSound(car);
    }
    ExecEffect(car->wheel, &car->vel);
    ExecSpark();
    if (D_0c1ebf54 == 0 || D_0c2a2b10 == 1) {
        if (D_0c176e48 == 1) {
            v = car->now.pos;
            v.x += 200.0f * nlFastSin(car->yaw);
            v.z += 200.0f * nlFastCos(car->yaw);
            gdc_CoursePointLoadReq(v, 520.0f);
        } else if (D_0c176e48 == 2) {
            v = car->now.pos;
            v.x += 220.0f * nlFastSin(car->yaw - 3072);
            v.z += 220.0f * nlFastCos(car->yaw - 3072);
            gdc_CoursePointLoadReq(v, 560.0f);
        } else if (D_0c176e48 == 3) {
            v = car->now.pos;
            v.x += 30.0f * nlFastSin(car->yaw);
            v.z += 30.0f * nlFastCos(car->yaw);
            if (0U) { v.z += 30.0f * nlFastCos(car->yaw); }
            gdc_CoursePointLoadReq(v, 50.0f);
        }
    } else if (CourseMode != 2) {
        v = car->now.pos;
        v.x += 600.0f * nlFastSin(car->yaw);
        v.z += 600.0f * nlFastCos(car->yaw);
        gdc_CoursePointLoadReq(v, 1800.0f);
    }
}
