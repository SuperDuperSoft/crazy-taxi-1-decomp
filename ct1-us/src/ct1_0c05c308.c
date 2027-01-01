/* @unit 0C05C308-0C05C3EC -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05C308-0C05C3EC: Crazy Box: a number for each part of a course, by where the car is */

typedef struct { float x, y, z; } VEC;
typedef struct {
    int i0[30];
    VEC pos;                        /* 78 */
    int i84[71];
} CAR;
extern int D_0c2a6f34;              /* the part the car is in */
extern CAR D_0c176e4c[];

int FUN_0c05c308(void)
{
    switch (D_0c2a6f34) {
    case 0:
        if (D_0c176e4c[0].pos.x <= -535.0f && D_0c176e4c[0].pos.z <= -370.0f) {
            D_0c2a6f34++;
            return 100;
        }
        return 70;
    case 1:
        if (D_0c176e4c[0].pos.x >= 80.0f && D_0c176e4c[0].pos.z <= -530.0f) {
            D_0c2a6f34++;
            return 172;
        }
        return 100;
    case 2:
        if (D_0c176e4c[0].pos.x <= -625.0f && D_0c176e4c[0].pos.z >= 300.0f) {
            D_0c2a6f34++;
            return 200;
        }
        return 172;
    case 3:
        if (D_0c176e4c[0].pos.x <= -780.0f && D_0c176e4c[0].pos.z >= 0.0f) {
            D_0c2a6f34++;
            return 254;
        }
        return 200;
    case 4:
        return 254;
    }
}
