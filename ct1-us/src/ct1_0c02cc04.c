/* @unit 0C02CC04-0C02D330 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02CC04-0C02D330: the taxi game itself (time, fares, scores)
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { char c00[84]; int i54; char c58[32]; VEC pos; short rx, ry, rz; char c8a[34]; short ax, aae, az, ab2; float mat[16]; char cf4[44]; int i120; } CAR;
typedef struct {
    int mode, ride, frames, time, bonus, i14, i18;
    float rate;                                     /* 1c */
    int i20, i24, i28, i2c, i30;
    float trip, combo;                              /* 34, 38 */
    int count, i40, limit, good, normal, bad;       /* 3c, 40, 44, 48, 4c, 50 */
    int in, i58, total, nag;                        /* 54, 58, 5c, 60 */
} GS;
typedef struct { char c00[28]; float len[1]; } FARE;
typedef struct { char c00[20]; FARE *fare; char c18[388]; int i19c; } KYAKU;

extern int D_0c1ebf30, MiniGame_No, D_0c1ebf54, D_0c1ebf58;
extern GS D_0c1ec4a8;
extern int D_0c1ec4c8, D_0c1ec50c, D_0c1ec510, D_0c1ec514;
extern int D_0c2a6dfc, D_0c0e4128, D_0c29eed0, D_0c29f7e8, D_0c29f7ec;
extern CAR D_0c176e4c[];
extern void (*D_0c08a678[3])(void);
extern int D_0c08a598[], D_0c08a5c8[], D_0c08a5f8[], D_0c08a658[];
extern float D_0c08a628[];
typedef struct { unsigned char c0, limit; } RULES;
extern RULES D_0c2881f0;
extern unsigned char D_0c2881f2;
extern int D_0c0896c0[], D_0c0cfc30[], D_0c0c2b64[];
typedef struct { int i0; int *p4; int i8; } CITY;
extern CITY *D_0c2a4350;

void Put_Here_We_Go(void);
void Put_ReadySetGo(void);
void ExecStartCamera(void);
void camSetMode(int n);
void gdc_PlayStreamSongDisk(void);
void Start_TimeUp(void);
void End_TimeUp(void);
void hudShowPickUpNag(int n);
void hudHidePickUpNag(void);
void SetLandmark(int n);
int GetMenuMode(int n);
void Pass_Rideoff(void);
void Start_Pass_Judgement(int n);
void Sound_Request(int no, int n);
void Start_Default_Sprite(int *time, int *bonus, int *c, int *d, int *e);

void GS_StartWait(void)
{
    int n;

    D_0c1ec510--;
    if (D_0c1ebf30 == 2 && MiniGame_No != 0 && D_0c1ec4a8.mode == 1 && D_0c2a6dfc == 0) D_0c1ec4a8.time--;
    n = D_0c1ec510;
    if (!(n > 0)) {
        D_0c1ec50c++;
        return;
    }
    if (D_0c1ebf30 != 2) Put_Here_We_Go();
    else Put_ReadySetGo();
    if (D_0c1ebf30 != 2) ExecStartCamera();
    else camSetMode(0);
    if (D_0c1ec510 == 60) {
        (*D_0c176e4c).i54 = 1;
        gdc_PlayStreamSongDisk();
        D_0c1ec4a8.mode = 1;
    }
}

void GS_GameMain(void)
{
    GS *g = &D_0c1ec4a8;
    int mode;
    int *st;

    if (g->ride == 1 && g->limit > 0) {
        if (D_0c1ebf30 != 2) g->limit--;
        else g->normal = 0;
    }
    if (g->combo > 1200.0f) {
        g->combo -= 1200.0f;
        /* no code: these uses only put values in the original registers */
        if (0U) { D_0c1ebf30++; D_0c1ebf30++; }
        g->count++;
        g->i40 = 1;
    }
    g->frames++;
    st = &D_0c1ec50c;
    mode = D_0c1ebf30;
    if (D_0c0e4128 == 0 && *st == 1 && D_0c1ec4a8.mode == 1) {
        /* no code: these uses only put values in the original registers */
        if (0U) { mode++; mode++; D_0c1ebf30++; D_0c1ebf30++; }
        if (g->time > 0) {
            if (mode != 2 || (mode == 2 && MiniGame_No != 0 && D_0c2a6dfc == 0)) g->time--;
        }
    }
    if (D_0c1ebf30 == 2) return;
    if (g->time == 0 && D_0c1ec50c != 2) {
        *st = 2;
        D_0c1ec510 = 150;
        Start_TimeUp();
        g->mode = 3;
    } else if (g->total <= 1 && g->ride != 1) {
        if (D_0c1ec514 >= g->nag) {
            hudShowPickUpNag(0);
            g->nag = 600;
            D_0c1ec514 = 0;
        }
        D_0c1ec514++;
    }
}

void GS_GameOver(void)
{
    (*D_0c176e4c).i54 = 0;
    SetLandmark(3);
    D_0c29eed0 = D_0c1ec4c8;
    D_0c1ec510--;
    if (D_0c1ec510 < 0) {
        if (D_0c1ebf30 != 2) D_0c1ebf58 = 8;
        End_TimeUp();
    }
}

void GS_GuestIn(KYAKU *k)
{
    GS *g = &D_0c1ec4a8;
    float len;
    VEC v;                                          /* never used */
    int n, *normal;

    g->ride = 1;
    len = k->fare->len[k->i19c];
    g->rate = len;
    len = len * 0.11f;
    if (D_0c1ebf54 == 1) len += D_0c08a658[D_0c2881f2] + 240.0f;
    else len += D_0c08a658[3] + 240.0f;
    n = g->frames / 3600;
    if (n < 10) len *= D_0c08a628[n];
    else len *= D_0c08a628[10];
    if (len < 300.0f) len = 300.0f;
    normal = D_0c08a5c8;
    /* no code: these uses only put values in the original registers */
    if (0U) ;
    n = g->count;
    if (n < 10) {
        g->good = D_0c08a598[n];
        if (0U) {
            g->bad = D_0c08a598[n];
            g->bad = D_0c08a598[n];
            g->bad = D_0c08a598[n];
            g->bad = D_0c08a598[n];
            g->bad = D_0c08a598[n];
        }
        g->normal = normal[g->count];
        g->bad = D_0c08a5f8[g->count];
    } else {
        g->good = D_0c08a598[10];
        g->normal = normal[10];
        g->bad = D_0c08a5f8[10];
    }
    n = g->time + g->bonus;
    if (g->good > n) g->good = n;
    g->limit = (int)len + g->good;
    g->bonus += len;
    if (D_0c1ebf30 == 2 || (D_0c1ebf30 != 2 && GetMenuMode(1))) {
        if (D_0c1ebf30 == 2) g->limit = g->time;
        g->bonus = 0;
    }
    g->i2c += (int)(g->rate * 2.5f);
    if (D_0c1ebf30 != 2) hudHidePickUpNag();
    g->total++;
}

int GS_GuestResult(void)
{
    int n = D_0c1ec4a8.limit;
    GS *g = &D_0c1ec4a8;

    if (n <= D_0c1ec4a8.normal) return 0;
    else
    if (n < D_0c1ec4a8.bad) return 1;
    return 2;
}

int GS_GuestOut(void)
{
    GS *g = &D_0c1ec4a8;
    int r, n;

    if (D_0c1ebf30 != 2) {
        n = g->limit;
        if (n <= g->normal) {
            r = 0;
        } else if (n < g->bad) {
            r = 1;
            if (D_0c1ebf30 != 2 && !GetMenuMode(1)) g->bonus += 120;
        } else {
            r = 2;
            if (D_0c1ebf30 != 2 && !GetMenuMode(1)) g->bonus += 300;
        }
    }
    g->ride = 0;
    g->i14++;
    g->in = 1;
    g->i58++;
    g->i28 = g->limit * 10;
    g->i18 = 0;
    g->limit = 0;
    Pass_Rideoff();
    Start_Pass_Judgement(r);
    g->nag = 900;
    D_0c1ec514 = 0;
    return r;
}

void GS_GuestEject(void)
{
    GS *g = &D_0c1ec4a8;

    g->i18 = 0;
    g->limit = 0;
    g->ride = 0;
    if (g->in != 0 && g->i58 > 0) {
        g->i58--;
        g->in = 0;
    }
    if (g->i40 != 0 && g->count > 0) {
        g->count--;
        g->i40 = 0;
    }
}

void GS_TripMetor(float len)
{
    float f;

    f = len;
    f *= 0.1f;

    D_0c1ec4a8.trip += len * 0.1f;
    D_0c1ec4a8.combo += len * 0.1f;
}

void init_GameSystem(int n)
{
    GS *g;
    unsigned char z;
    RULES *rules;
    int *tab;

    D_0c1ec50c = 0;
    if (D_0c1ebf30 != 2) D_0c1ec510 = 366;
    else D_0c1ec510 = 190;
    Sound_Request(0x605a9, 0);
    g = &D_0c1ec4a8;
    z = 0;
    g->mode = z;
    g->ride = z;
    g->frames = 0;
    tab = D_0c0896c0;
    if (D_0c1ebf54 == 1) {
        rules = &D_0c2881f0;
        g->time = tab[rules->limit] * 60;
        switch (GetMenuMode(1)) {
        case 0:
            g->time = tab[rules->limit] * 60;
            break;
        case 1:
            g->time = 10800;
            break;
        case 2:
            g->time = 18000;
            break;
        case 3:
            g->time = 36000;
            break;
        default:
            g->time = tab[rules->limit] * 60;
            break;
        }
    } else {
        g->time = tab[3] * 60;
    }
    if (D_0c1ebf30 == 2) g->time = D_0c0cfc30[MiniGame_No] * 60;
    g->bonus = 0;
    g->i14 = 0;
    g->i18 = 0;
    g->rate = 0.0f;
    g->i24 = 0;
    g->i20 = 0;
    g->i2c = 0;
    g->i28 = 0;
    g->i30 = 0;
    g->trip = 0.0f;
    g->combo = 0.0f;
    g->count = 0;
    g->i40 = 1;
    g->limit = 0;
    g->good = D_0c08a598[0];
    g->normal = D_0c08a5c8[0];
    g->in = 1;
    g->i58 = 0;
    g->total = 0;
    g->nag = 900;
    D_0c1ec514 = 0;
    Start_Default_Sprite(&g->time, &g->bonus, &g->i20, &g->i24, &(*D_0c176e4c).i120);
    D_0c29f7e8 = D_0c2a4350[*(int *)(n = (int)&D_0c0c2b64[D_0c1ebf30 + MiniGame_No])].i0;
    D_0c29f7ec = *D_0c2a4350[*(int *)n].p4;
}

void exec_GameSystem(int n)
{
    void (*exec)(void) = D_0c08a678[D_0c1ec50c % 3];

    if (exec) exec();
}
