/* @unit 0C02883C-0C028960 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02883C-0C028960: camera angle, distance, look pointers, screen ratio setters and camSnapToCar. */

typedef struct { float x, y, z; } VEC;
typedef struct { short x, y, z; } ANG;
typedef struct { int x, y, z; } IVEC;
typedef struct {
    char p0[0x78];
    VEC pos;                    /* 78 */
    char p84[0x338];
} CAR;                          /* 0x3BC bytes */
typedef struct { VEC pos, speed, target; float pull, keep; } HOMING;
typedef struct { IVEC pos, speed, target; float pull, keep; } HOMINGANG;

extern CAR D_0c176e4c[4];
extern float D_0c0e37f4;
extern VEC *D_0c0e37f8;
extern ANG *D_0c0e37fc;
extern VEC *D_0c0e3800;
extern float D_0c0e3804;
extern int D_0c0e3814;
extern ANG D_0c1775d8;
extern HOMING D_0c177650, D_0c17767c;
extern HOMINGANG D_0c1776a8;
extern IVEC D_0c095b74;

void InitHomingVector(HOMING *h, VEC *pos);
void InitHomingAngle(HOMINGANG *h, IVEC *a);
void ResetSpark(void);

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

void SetCameraAngleVelocity(int x, int y, int z)
{
    D_0c1776a8.speed.x = x;
    D_0c1776a8.speed.y = y;
    D_0c1776a8.speed.z = z;
}

void SetCameraAngleRatio(float pull, float keep)
{
    D_0c1776a8.pull = pull;
    D_0c1776a8.keep = keep;
}

void SetCameraDistance(float d, int a)
{
    D_0c0e3804 = d;
}

void AddCameraDistance(float d)
{
    D_0c0e3804 += d;
}

float GetCameraDistance(void)
{
    return D_0c0e3804;
}

void SetCameraLookPtr(VEC *pos)
{
    D_0c0e37f8 = pos;
}

void SetCameraLookAnglePtr(ANG *ang)
{
    D_0c0e37fc = ang;
}

void SetCameraLookRotVecPtr(VEC *rot)
{
    D_0c0e3800 = rot;
}

void SetScreenRatio(float ratio)
{
    D_0c0e37f4 = ratio;
}

void camSnapToCar(int no)
{
    CAR *car = &D_0c176e4c[no];
    IVEC a;
    InitHomingVector(&D_0c17767c, &car->pos);
    InitHomingVector(&D_0c177650, &car->pos);
    a.x = (unsigned short)D_0c1775d8.x;
    a.y = (unsigned short)D_0c1775d8.y;
    a.z = (unsigned short)D_0c1775d8.z;
    InitHomingAngle(&D_0c1776a8, &a);
    ResetSpark();
    D_0c0e3814 = 1;
}
