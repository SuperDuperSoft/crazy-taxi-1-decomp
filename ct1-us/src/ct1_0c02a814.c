/* @unit 0C02A814-0C02B2D0 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02A814-0C02B2D0: the arrow of the Original course: which way to the goal over the nine main roads, how long that
 * way is; a bit of the sound chip on and off; angles. HomingAngle1 and Fmod: first draft from consolesplayingconsoles/crazy-taxi-decomp
 * (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC *pts; int *num; void *kind; } LANE;
typedef struct { char no[3][5], end[3][5]; } ROUTE;     /* up to three ways over five road pieces; the end of each one we come in by */

extern LANE *D_0c2a4350;
extern ROUTE *D_0c0e40b0[];             /* [from][to - from - 1] */
extern int D_0c08a460[];                /* points of each road */
extern VEC D_0c1ebef8;                  /* goal: place, road, point on it, distance */
extern int D_0c1ebf04, D_0c1ebf08, D_0c1ebf0c;
extern VEC D_0c1ebf10;                  /* car: place, road, point on it, distance */
extern int D_0c1ebf1c, D_0c1ebf20;
extern float D_0c1ebf24;
float _builtin_fabsf(float x);
float _builtin_sqrtf(float x);
float getNearLineIndex(int mode, VEC *pts, int num, int *seg, VEC *pos);

void navi_GetRouteDataC(VEC *pos, int area)
{
    int i, seg;
    LANE *l;
    float d, best;

    D_0c1ebf10 = *pos;
    best = 999999.9f;
    l = &D_0c2a4350[319];
    for (i = 0; i <= 8; i++, l++) {
        if ((area == 44 || area == 55) && i == 7) {
            i++;
        } else {
            d = getNearLineIndex(0, l->pts, *l->num, &seg, pos);
            if (best > d) {
                best = d;
                D_0c1ebf24 = best;
                D_0c1ebf1c = i;
                D_0c1ebf20 = seg;
            }
        }
    }
}

void navi_GetRouteDataB(VEC *pos, int area)
{
    int i, seg;
    LANE *l, *p;
    float d, best;

    D_0c1ebef8 = *pos;
    if (l = D_0c2a4350, area == -1) {
        best = 999999.9f;
        p = &l[319];
        for (i = 0; i <= 8; i++, p++) {
            d = getNearLineIndex(0, p->pts, *p->num, &seg, pos);
            if (best > d) {
                D_0c1ebf0c = best = d;
                D_0c1ebf04 = i;
                D_0c1ebf08 = seg;
            }
        }
    } else {
        D_0c1ebf0c = getNearLineIndex(0, l[area + 319].pts, *l[area + 319].num, &D_0c1ebf08, pos);
        D_0c1ebf04 = area;
    }
}

void navi_GetRouteYa(VEC *out)
{
    int i, k, n, best, sel, ksel;
    ROUTE *p;
    LANE *l;

    if (D_0c1ebf1c == D_0c1ebf04) {
        n = _builtin_fabsf((float)(D_0c1ebf20 - D_0c1ebf08));
        if (n <= 8) *out = D_0c1ebef8;
        else if (D_0c1ebf08 > D_0c1ebf20) *out = D_0c2a4350[D_0c1ebf1c + 319].pts[D_0c1ebf20 + 3];
        else *out = *(D_0c2a4350[D_0c1ebf1c + 319].pts + D_0c1ebf20 - 3);
    } else if (D_0c1ebf04 > D_0c1ebf1c) {
        p = &D_0c0e40b0[D_0c1ebf1c][D_0c1ebf04 - D_0c1ebf1c - 1];
        best = 9999;
        for (i = 0; i < 3; i++) {
            if (p->no[i][0] != -1) {
                if (p->end[i][0] == 1) n = D_0c08a460[D_0c1ebf1c] - D_0c1ebf20;
                else n = D_0c1ebf20;
                for (k = 1; p->no[i][k] != D_0c1ebf04; k++) n += D_0c08a460[p->no[i][k]];
                if (p->end[i][k] == 1) n += D_0c1ebf08;
                else n += D_0c08a460[D_0c1ebf04] - D_0c1ebf08;
                if (n < best) {
                    best = n;
                    sel = i;
                }
            }
        }
        if (best <= 8) {
            *out = D_0c1ebef8;
        } else if (p->end[sel][0] == 1) {
            if (D_0c1ebf20 + 3 < D_0c08a460[p->no[sel][0]]) {
                *out = D_0c2a4350[D_0c1ebf1c + 319].pts[D_0c1ebf20 + 3];
            } else if (p->end[sel][1] == 1) {
                *out = *(D_0c2a4350[p->no[sel][1] + 319].pts + D_0c1ebf20 - D_0c08a460[p->no[sel][0]] + 3);
            } else {
                *out = *(D_0c2a4350[p->no[sel][1] + 319].pts + D_0c08a460[p->no[sel][1]] - (D_0c1ebf20 - D_0c08a460[p->no[sel][0]] + 4));
            }
        } else {
            if (D_0c1ebf20 - 3 >= 0) {
                *out = *(D_0c2a4350[D_0c1ebf1c + 319].pts + D_0c1ebf20 - 3);
            } else if (p->end[sel][1] == 1) {
                *out = *(D_0c2a4350[p->no[sel][1] + 319].pts - D_0c1ebf20 + 2);
            } else {
                *out = *(D_0c2a4350[p->no[sel][1] + 319].pts + D_0c08a460[p->no[sel][1]] + (D_0c1ebf20 - 3));
            }
        }
    } else {
        p = &D_0c0e40b0[D_0c1ebf04][D_0c1ebf1c - D_0c1ebf04 - 1];
        best = 9999;
        for (i = 0; i < 3; i++) {
            if (p->no[i][0] != -1) {
                if (p->end[i][0] == 1) n = D_0c08a460[D_0c1ebf04] - D_0c1ebf08;
                else n = D_0c1ebf08;
                for (k = 1; p->no[i][k] != D_0c1ebf1c; k++) n += D_0c08a460[p->no[i][k]];
                if (p->end[i][k] == 1) n += D_0c1ebf20;
                else n += D_0c08a460[D_0c1ebf1c] - D_0c1ebf20;
                if (n < best) {
                    best = n;
                    sel = i;
                    ksel = k;
                }
            }
        }
        if (best <= 8) {
            *out = D_0c1ebef8;
        } else if (p->end[sel][ksel] == -1) {
            if (D_0c1ebf20 + 3 < D_0c08a460[p->no[sel][ksel]]) {
                *out = D_0c2a4350[D_0c1ebf1c + 319].pts[D_0c1ebf20 + 3];
            } else if (p->end[sel][ksel - 1] == -1) {
                *out = *(D_0c2a4350[p->no[sel][ksel - 1] + 319].pts + D_0c1ebf20 - D_0c08a460[p->no[sel][ksel]] + 3);
            } else {
                *out = *(D_0c2a4350[p->no[sel][ksel - 1] + 319].pts + D_0c08a460[p->no[sel][ksel - 1]] - (D_0c1ebf20 - D_0c08a460[p->no[sel][ksel]] + 4));
            }
        } else {
            if (D_0c1ebf20 - 3 >= 0) {
                *out = *(D_0c2a4350[D_0c1ebf1c + 319].pts + D_0c1ebf20 - 3);
            } else if (p->end[sel][ksel - 1] == -1) {
                *out = *(D_0c2a4350[p->no[sel][ksel - 1] + 319].pts - D_0c1ebf20 + 2);
            } else {
                *out = *(D_0c2a4350[p->no[sel][ksel - 1] + 319].pts + D_0c1ebf20 + D_0c08a460[p->no[sel][ksel - 1]] - 3);
            }
        }
    }
}

float navi_GetRouteTbl(VEC *start, VEC *goal, int area)
{
    int seg, to, from, b, a, best, n, k, i;
    LANE *l, *q;
    ROUTE *p;
    float d, min, d1, d2;

    min = 999999.9f;
    l = &D_0c2a4350[319];
    for (i = 0; i <= 8; i++, l++) {
        d = getNearLineIndex(0, l->pts, *l->num, &seg, start);
        if (min > d) {
            d1 = min = d;
            from = seg;
            a = i;
        }
    }
    if (area == -1) {
        q = &D_0c2a4350[319];
        min = 999999.9f;
        for (i = 0; i <= 8; i++, q++) {
            d = getNearLineIndex(0, q->pts, *q->num, &seg, goal);
            if (min > d) {
                to = seg;
                min = d2 = d;
                b = i;
            }
        }
    } else {
        d2 = getNearLineIndex(0, D_0c2a4350[area + 319].pts, *D_0c2a4350[area + 319].num, &to, goal);
        b = area;
    }
    if (a == b) {
        best = _builtin_fabsf((float)(from - to));
    } else if (b > a) {
        p = &D_0c0e40b0[a][b - a - 1];
        best = 9999;
        for (i = 0; i < 3; i++) {
            if (p->no[i][0] != -1) {
                if (p->end[i][0] == 1) n = D_0c08a460[a] - from;
                else n = from;
                for (k = 1; p->no[i][k] != b; k++) n += D_0c08a460[p->no[i][k]];
                if (p->end[i][k] == 1) n += to;
                else n += D_0c08a460[b] - to;
                if (n < best) best = n;
            }
        }
    } else {
        p = &D_0c0e40b0[b][a - b - 1];
        best = 9999;
        for (i = 0; i < 3; i++) {
            if (p->no[i][0] != -1) {
                if (p->end[i][0] == 1) n = D_0c08a460[b] - to;
                else n = to;
                for (k = 1; p->no[i][k] != a; k++) n += D_0c08a460[p->no[i][k]];
                if (p->end[i][k] == 1) n += from;
                else n += D_0c08a460[a] - from;
                if (n < best) best = n;
            }
        }
    }
    d1 += best * 500.0f;
    d = d1 + d2;
    return d;
}

void FUN_0c02b1ec(void)
{
}

/* bit 15 of a register of the sound chip on, then off */
void FUN_0c02b1f0(void)
{
    volatile int *reg = (volatile int *)0x00702800;
    int v;

    v = *reg;
    v &= 0x7ff8;
    v |= 0x8000;
    *reg = v;
}

void FUN_0c02b200(void)
{
    volatile int *reg = (volatile int *)0x00702800;
    int v;

    v = *reg;
    v &= 0x7ff8;
    *reg = v;
}

void HomingAngle1(int to, short *ang, float rate)
{
    int a, b, c;

    b = to - *ang;
    a = *ang - to;
    if ((unsigned short)b >= (unsigned short)a) {
        *ang -= (int)((unsigned short)a * rate);
    } else {
        *ang += (int)((unsigned short)b * rate);
    }
}

float Fmod(float a, float b)
{
    a -= (int)(a / b) * b;
    return a;
}

int nlArcTan2(float y, float x);

void TOANG(float x, float y, float z, short *a, short *b)
{
    *a = nlArcTan2(y, _builtin_sqrtf(x * x + z * z));
    *b = nlArcTan2(-x, z);
}

void TOANG2(float x, short *ang, float z)
{
    *ang = nlArcTan2(-x, z);
}
