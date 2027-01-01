/* @unit 0C030868-0C030CC4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C030868-0C030CC4: the sign with the picture, name and distance of a landmark, which slides in from the left */
typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { char c0[29], hold, c1e[3], a, c22[3], b; } PADS;

extern int D_0c1ebf54, D_0c1ebf58;
extern int D_0c1ebf30;              /* language */
extern PADS D_0c1ebf6c[];
extern int D_0c1ec528;              /* the landmark whose picture is loaded */
extern int D_0c0ec098;              /* the landmark asked for */
extern int D_0c0ec09c;              /* order: 1 show again, 2 name only, 3 end, 4 show */
extern int D_0c0ec0a0;              /* time to stand still */
extern float D_0c0ec0a4, D_0c0ec0a8;        /* place */
extern int D_0c26c0a0;              /* -1 waits for the picture, 0 start, 1 in, 2 stands, 3 out, 4 and 5 name only */
extern float D_0c26c0a4;            /* distance */
extern int D_0c29eec8;              /* 1 yards */
extern char **D_0c0ec1a4[];         /* names */
extern char *D_0c08cbe8;
extern char D_0c08cc48[], D_0c08cc4c[];
int gdc_LandmarkReq(int no);
void nlSpritePut(SPR *s);
void pfSetFont(int no);
void pfSetZ(float z);
void pfLocate(float x, float y);
void pfSize(float x, float y);
void pfColor(int a, int b, int c, int d);
float pfLength(char *s);
void pfPuts(char *s);
void pfCleanString(void);
void pfAddNumber(int n, int digits);
void pfAddChar(int c);
void pfAddString(char *s);

void PutLandmark(int no)
{
    long n;
    char *str;
    SPR s;

    if (D_0c1ebf54 != 1) return;
    if (D_0c1ebf58 != 1) return;
    switch (D_0c26c0a0) {
    case -1:
        if (D_0c0ec098 != no) {
            if (gdc_LandmarkReq(no) == -1) return;
            D_0c0ec098 = no;
            return;
        } else if (D_0c1ec528 != no) return;
    case 0:
        if (D_0c0ec09c == 2) D_0c26c0a0 = 4;
        else if (D_0c0ec09c == 1 && D_0c1ebf6c->a) D_0c26c0a0 = 1;
        else if (D_0c0ec09c == 4) {
            D_0c26c0a0 = 1;
            D_0c0ec09c = 0;
        } else return;
        D_0c0ec0a4 = -300.0f;
        D_0c0ec0a8 = 128.0f;
        return;
    case 1:
        if (0U) D_0c0ec0a0 = 180;       /* no code: more uses put the constants and addresses into Sega's registers */
        D_0c0ec0a4 += 48.0f;
        if (D_0c0ec0a4 >= 16.0f) {
            D_0c0ec0a4 = 16.0f;
            D_0c0ec0a0 = 180;
            D_0c26c0a0++;
        }
        break;
    case 2:
        if (D_0c0ec09c == 0) D_0c0ec0a0 = 180;
        if (--D_0c0ec0a0 <= 0) {
            if (D_0c1ebf6c->hold) D_0c0ec0a0++;
            else D_0c26c0a0++;
        } else if (D_0c0ec0a0 < 160) {
            { PADS *p = D_0c1ebf6c; if (p->a || p->b) D_0c26c0a0 = 3; }
        } else if (D_0c1ebf6c->a) D_0c0ec0a0 = 180;
        break;
    case 3:
        if (D_0c0ec09c == 1 && D_0c1ebf6c->a) D_0c26c0a0 = 1;
        else {
            D_0c0ec0a4 -= 48.0f;
            if (D_0c0ec0a4 <= -300.0f) {
                D_0c0ec0a4 = -300.0f;
                if (D_0c0ec09c == 2) D_0c26c0a0 = 4;
                else D_0c26c0a0 = -1;
            }
        }
        break;
    case 4:
        if (D_0c0ec09c == 3) D_0c26c0a0 = 5;
        else {
            D_0c0ec0a4 += 48.0f;
            if (D_0c0ec0a4 >= 320.0f) D_0c0ec0a4 = 320.0f;
        }
        break;
    case 5:
        D_0c0ec0a4 -= 48.0f;
        if (D_0c0ec0a4 <= -300.0f) {
            D_0c0ec0a4 = -300.0f;
            D_0c26c0a0 = -1;
        }
        break;
    }
    if (0U) { s.y = D_0c0ec0a8; D_0c0ec098++; }      /* no code, as above */
    if (D_0c26c0a0 < 4) {
        float dist;
        s.tex = 122;
        s.x = D_0c0ec0a4;
        s.y = D_0c0ec0a8;
        s.z = 0.3f;
        s.w = s.h = 1.0f;
        s.u0 = s.v0 = 0.0f;
        s.u1 = s.v1 = 1.0f;
        s.turn = 0;
        s.alpha = 1.0f;
        s.attr = 0x725;
        s.fade = 0;
        if (D_0c1ebf30 != 2) nlSpritePut(&s);
        if (0U) pfLocate(1.0f, 1.0f);   /* no code, as above */
        pfSetFont(0);
        pfLocate(D_0c0ec0a4, D_0c0ec0a8 + 130.0f);
        pfSize(1.0f, 1.0f);
        pfColor(0xffffff00, 0xffffff00, 0xffffff00, 0xffffff00);
        pfPuts(D_0c0ec1a4[D_0c1ebf30][D_0c0ec098]);
        dist = D_0c26c0a4;
        pfCleanString();
        if (D_0c29eec8 == 1) {
            n = 0.1f * 1.0936f * dist;     /* yards */
            pfAddNumber(n, 0);
            pfAddString(D_0c08cc48);
        } else {
            if (dist < 0.0f) dist = 0.0f;
            if (dist >= 10000.0f) {
                pfAddNumber((int)(dist / 10000.0f), 0);
                pfAddChar('.');
                dist = dist * (0.01f);
                n = dist;
                pfAddNumber(n % 100, 2);
                pfAddString(D_0c08cc4c);
            } else {
                n = 0.1f * dist;
                pfAddNumber(n, 0);
                pfAddChar('m');
            }
        }
        pfLocate(D_0c0ec0a4 - pfLength(D_0c08cbe8) + 64.0f, D_0c0ec0a8 + 146.0f);
        pfColor(-1, -1, -1, -1);
        str = D_0c08cbe8;
    } else {
        pfSetFont(2);
        pfSize(1.0f, 1.0f);
        pfSetZ(0.1f);
        pfLocate(D_0c0ec0a4 - pfLength(D_0c0ec1a4[D_0c1ebf30][D_0c0ec098]) * 0.5f, 400.0f);
        pfColor(0xffffff7f, 0xff7f7f00, 0xffffff00, 0xff7f7f00);
        str = D_0c0ec1a4[D_0c1ebf30][D_0c0ec098];
    }
    pfPuts(str);
}

void SetLandmarkDist(float dist)
{
    D_0c26c0a4 = dist;
}
