/* @unit 0C05FA6C-0C05FD58 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05FA6C-0C05FD58: two ways to put a text, and texts with a Crazy Box record. The last three: first drafts from
 * consolesplayingconsoles/crazy-taxi-decomp (European release). The split is ours: when this file starts at
 * lcdInit, the constants behind pfCrazyBoxRecordTimePut come in another order; several later starts give the right one. pfTextPut is
 * chosen because the subject changes there. */

extern char *D_0c08cbe8;            /* text being built */
extern char D_0c0d1e88[], D_0c0d1e8c[], D_0c0d1e90[], D_0c0d1e94[], D_0c0d1e98[], D_0c0d1e9c[], D_0c0d1ea0[];
void pfCleanString(void);
void pfAddString(char *s);
void pfAddNumber(int n, int width);
float pfLength(char *s);
void pfLocate(float x, float y);
void pfPuts(char *s);
extern int D_0c29eec8;
float nlFraction(float f);
float nlRoundUp(float f);

void pfTextPut(int x, int y, char *s)
{
    pfCleanString();
    pfLength(s);
    pfLocate((float)x, (float)y);
    pfPuts(s);
}

void pfTextCenterPut(int x, int y, char *s)
{
    float len;

    pfCleanString();
    len = pfLength(s);
    pfLocate((float)x - len * 0.5f, (float)y);
    pfPuts(s);
}

/* The `if (0U)` line makes no code: it only gives the compiler the original's order of registers. */
void pfCrazyBoxRecordTimePut(int x, int y, int time)
{
    int min, sec, cent;
    float len;

    min = time / 3600;
    time -= min * 3600;
    cent = time;
    sec = time / 60;
    cent = (int)nlRoundUp((float)(cent % 60) / 60.0f * 100.0f);
    if (cent < 0) cent = 0;
    if (0U) { sec++; }
    pfCleanString();
    if (min) {
        pfAddNumber(min, 0);
        pfAddString(D_0c0d1e88);
    }
    if (sec < 10) pfAddString(D_0c0d1e8c);
    pfAddNumber(sec, 0);
    pfAddString(D_0c0d1e90);
    if (cent < 10) pfAddString(D_0c0d1e8c);
    pfAddNumber(cent, 0);
    len = pfLength(D_0c08cbe8);
    pfLocate((float)x - len * 0.5f, (float)y);
    pfPuts(D_0c08cbe8);
}

void pfCrazyBoxRecordDistPut(int x, int y, int unit, float dist)
{
    int whole, cent;
    float len;

    whole = (int)dist;
    cent = (int)(nlFraction(dist) * 100.0f);
    pfCleanString();
    pfAddNumber(whole, 0);
    pfAddString(D_0c0d1e94);
    if (cent < 10) pfAddString(D_0c0d1e8c);
    pfAddNumber(cent, 0);
    if (unit) {
        if (D_0c29eec8 == 1) {
            pfAddString(D_0c0d1e98);
        } else {
            pfAddString(D_0c0d1e9c);
        }
    }
    len = pfLength(D_0c08cbe8);
    pfLocate((float)x - len * 0.5f, (float)y);
    pfPuts(D_0c08cbe8);
}

void pfCrazyBoxRecordComboPut(int x, int y, int combo, int unit)
{
    float len;

    pfCleanString();
    pfAddNumber(combo, 0);
    if (unit) pfAddString(D_0c0d1ea0);
    len = pfLength(D_0c08cbe8);
    pfLocate((float)x - len * 0.5f, (float)y);
    pfPuts(D_0c08cbe8);
}
