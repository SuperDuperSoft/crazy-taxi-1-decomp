/* @unit 0C03A490-0C03FA58 -macsave=1 -extra=a=400 -round=zero +r01 +brafpool=SetWindow,PutRecords +tail=menuFileRest */
/* Crazy Taxi 1 US 0C03A490-0C03FA58: menus and windows: sprites, text, help bar, options, player records and names, saving and loading
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release).
 * Sega's file goes on to about 0C0401F0. The compiler sees the rest of it only as empty stand-ins behind menuFileRest (+tail).
 * The functions in +asmfunc keep their original instructions. Those with C here still differ. */

typedef struct { unsigned short no; unsigned char look, num; short x, y; } SPRITE;               /* 8 bytes; no 0 ends a list */
typedef struct { int tex; float x, y, z, w, h, u0, v0, u1, v1; int turn; float alpha; int fade, attr; } SPR;
typedef struct { float w, h, u0, v0, u1, v1; int color; } LOOK;
typedef struct { short w, h, i4, i6, i8, ia, ic, ie; } TEXINFO;
typedef struct { int first; TEXINFO *tex; } TEXSET;
/* An entry of a menu. Entry 0 is the menu itself: its handler and the number of entries. */
typedef struct MENU { struct MENU *next; void (*exec)(int, int); } MENU;
typedef struct { int page, cur[4], flag; MENU *menu; } WINDOW;                  /* 28 bytes */
typedef struct { int trg, rep, wait; } PAD;
typedef struct { short x, y; } STICK;
typedef struct { int on, trg, i8, ic; unsigned short x[4]; } PER;
typedef struct { float x, y, size; char text[32]; } LABEL;
typedef struct { int no; short x, y; int len; } MSG;
/* A line of the record tables. driver -1: none; who: the player, -1: none (in a player's own tables: his place). */
typedef struct { int score, date; char driver, who; short c0a; } RECORD;
typedef struct { int name, boxes; RECORD fare[4][10], fare2[4][10], box[16][5]; } PLAYER;
typedef struct { unsigned char c00, c01, c02, c03, c04, c05, c06, c07, c08[6]; unsigned char num; char c0f; PLAYER player[4]; } SAVE;

extern WINDOW D_0c29eee0[2];
extern PAD D_0c29eed4;
extern int D_0c29eed8, D_0c29eedc;   /* rep and wait of the same struct */
extern WINDOW D_0c29eefc;            /* D_0c29eee0[1] */
extern MENU *D_0c29ef18;             /* the menu this window starts from */
extern STICK D_0c29f7a8;             /* the stick at the last call */
extern PER D_0c1ebf6c[];
extern SPR D_0c29f6ec;               /* the dark screen behind the menus */
extern float D_0c29f7a4;
extern MENU D_0c09d358[], D_0c09d340[], D_0c09d1f0[], D_0c09d2e8[], D_0c09d2c0[], D_0c09d2b0[], D_0c09d258[],
    D_0c09d270[], D_0c09d1f8[], D_0c09d208[], D_0c09d218[], D_0c09d228[], D_0c09d238[], D_0c09d248[], D_0c09d320[], D_0c09d330[];
extern int D_0c0ee328[];
extern char D_0c29ef50[], D_0c29ef54[], D_0c0a0eec[];
extern LABEL D_0c09d624[], D_0c09d5a0[];
extern SPRITE D_0c0a0bf8[];
extern int D_0c29ef1c, D_0c29ef20, D_0c29ef24, D_0c29ef28, D_0c29ef2c, D_0c29ef30, D_0c29ef34, D_0c29ef38, D_0c29ef44, D_0c29ef48, D_0c29ef4c;
extern char D_0c29ef40[32][1];
extern int D_0c0ee320, D_0c0ee324, D_0c0ee590;
extern int D_0c29f798, D_0c29f79c, D_0c29f7ac, D_0c29f6e8;
extern float D_0c29f794;
extern SPR D_0c29f75c;
extern int D_0c1ebf54, D_0c1ebf58, D_0c1ebf30, D_0c1ebf34, D_0c1ebf2c, D_0c1ec050, D_0c177208;
extern SPRITE D_0c09fa90[], D_0c09fb00[], D_0c09fd00[], D_0c09fc70[], D_0c09fc80[], *D_0c0ee410[], *D_0c0ee430[][2][2];
extern MSG D_0c0a0650[40][2];
extern int D_0c29eec8, D_0c29eec0, D_0c29eecc, D_0c29eeb8;
extern SAVE D_0c2881f0;
extern PLAYER D_0c288200[4];
extern unsigned char D_0c2881f1, D_0c2881f2, D_0c2881f3, D_0c2881fe;
extern LABEL D_0c09d910[8], D_0c09d860[], D_0c09ddb4[], D_0c09e85c[], D_0c09e90c[], D_0c09ea6c[], D_0c09d72c[][2];
extern char D_0c0a0e9c[], D_0c0a0eac[], D_0c0a0eb4[], D_0c0a0ec4[], D_0c0a0ecc[], D_0c0a0edc[];
extern char D_0c09ee08[][32];

extern SPRITE D_0c0a0c08[], D_0c0a0c58[], D_0c0a0ca8[], D_0c0a0cf8[], D_0c0a0d48[], D_0c0a0d58[];
extern char D_0c0a0e84[], D_0c0a0e88[], D_0c0a0e8c[], D_0c0a0e90[], D_0c0a0e94[], D_0c0a0ea4[], D_0c09f168[][32];
extern PLAYER D_0c29ef60;            /* the best of all players */
int Level_Calc(int score);
void putRecordUnit(int color, float x, float y, unsigned int val, int width, int kind, int size);
void putDriverName(int color, float x, float y, int no, int on);
void putRecordFrame(int kind, int n, float x, float y);

extern LOOK D_0c09f908[12];
extern TEXSET D_0c0ee3a8[13];
extern SPRITE D_0c09fba8[], D_0c0a09f8[], D_0c0a0a18[], D_0c0a0a38[], D_0c0a0a58[], D_0c0a0a78[], D_0c0a0a98[], D_0c0a0ab8[], D_0c0a0ad8[],
    D_0c0a0af8[], D_0c0a0b18[], D_0c0a0b38[], D_0c0a0b58[];

void nlSpritePut(SPR *a);
void nlObjPutSetFadeColor(float r, float g, float b);
void ResetFadeColor(void);
void pfSetFilterMode(int m);
void pfSetZ(float z);
void pfSetFont(int n);
void pfSize(float w, float h);
void pfColor(int a, int b, int c, int d);
float pfLength(char *s);
void pfLocate(float x, float y);
void pfPuts(char *s);
void nlsndSeqRequest(int no);
void menuGoBack(void);
void menuPutSprites(SPRITE *s, SPR *a, int x, int y);
void putString(int color, float x, float y, float size, char *text);
void PutStringFixPfont(int color, float x, float y, void *text, float size, float w);
int GetNowLanguage();
int Put_Window_SpriteXtoY(int x, int y, float z, float sx, float sy, float scale, int w, int h, int n);
void putMenuValue(int color, LABEL *l, int num, int cur);
void PutRecords(int color, float x, float y, int course, int kind, int cur, int num, int n);
void callNameEntry(void);
int CheckBoxFlag(int n);
void SetWindow(int n);
void SetScreen(int n);
void NextWindow(int n);
int buIsExistFile(int drive, char *name);
void callSaveData(int n);
void callWarnning(int n);
void Start_LoadSave(int n, int m);
void End_LoadSave(int m);
int LoadBackupData(int drive);
int SaveBackupData(int drive);
void SetTotalRecords(void);
void windowClose(void);
void windowReturn(void);
void putLevelCTFontAssist(int color, LABEL *l, int num, int cur, int off);
int windowOpenStep(int n);
int windowEnterStep(int n);
int D_0c0401f0(void);
int menuCursor(int a, int num, int off);
void Voice_Request(int *voice, int ch, int vol, int pan);
void memmove(void *to, void *from, int size);
void callNameDelete(void);

#define FADE_STEP 0.05f

/* The game's own button bits from the pad's. */
#define BUTTONS(b) ((((b) & 8) != 0) | ((((b) & 16) != 0) << 3) | ((((b) & 32) != 0) << 4) | ((((b) & 64) != 0) << 5) \
    | ((((b) & 128) != 0) << 6) | ((((b) & 0x400) != 0) << 7) | ((((b) & 0x200) != 0) << 8) | ((((b) & 0x20000) != 0) << 9) \
    | ((((b) & 0x10000) != 0) << 10) | ((((b) & 2) != 0) << 2) | ((((b) & 4) != 0) << 1))

/* The second half: names, records, playing options, saving. */
typedef struct { int hold, push; } BUTTON;
typedef struct { float x, y, z; } VEC;
typedef struct { float x, y; } POS;
typedef struct { unsigned short x, y, z; } ANGLE;
extern BUTTON D_0c1ebfa0[];
extern int D_0c1ebf38, D_0c29eec4, D_0c29eed0, CourseMode, MiniGame_No, D_0c0a0e28[];
extern int D_0c29f7b0;                  /* frames left */
extern POS D_0c29f7b4;                  /* text */
extern VEC D_0c29f7bc;                  /* bike */
extern ANGLE D_0c29f7c8;
extern float D_0c29f7d0, D_0c29f7d4;    /* text size, height of the front parts */
extern void *D_0c0ee594[4];
extern VEC D_0c0a0f14[4];
extern LABEL D_0c09d784[], D_0c09da70[], D_0c09e4c0[], D_0c09e518[], D_0c09e6a4[6], D_0c09e7ac[], D_0c09ebcc[], D_0c09ecd4[];
extern char D_0c09ef08[][32], D_0c09f288[2][32], D_0c09f2c8[10][5][32];
extern SPRITE D_0c09fb38[], D_0c09fb58[], D_0c09fb70[], D_0c09fb88[], D_0c09fc58[], D_0c09fcb0[], D_0c09fce0[], D_0c0a0bd8[], D_0c0a0be8[];
extern SPRITE *D_0c0ee420[], *D_0c0ee480[][2], *D_0c0ee500[][2], *D_0c0ee580[];
extern char D_0c0a0ea8[], D_0c0a0ef4[], D_0c0a0efc[], D_0c0a0f0c[], D_0c0a0f44[], D_0c0a0f5c[], D_0c0a0f70[], D_0c0a0f80[], D_0c0a0f94[], D_0c0a0fa0[], D_0c0a0fa8[];
void Init_Window_Sprite(int n);
int memcmp(void *a, void *b, int n);
void saveBufferInit(PLAYER *p);
void EditEntryName(int mode);
void CheckXWord(char *s);
int CheckRanking(int *score);
int buIsReady(int drive);
int padPortAConnected(void);
float nlFastSin(int ang);
void nlPushUnitMatrix(void);
void nlSetTranslate(VEC *v);
void nlTranslate(float x, float y, float z);
void nlRotateAX(int ang);
void nlRotateAY(int ang);
void nlRotateAZ(int ang);
void nlPushMatrix(int m);
void nlPopMatrix(int n);
void nlObjPut(void *obj);
void req_load(void);
void End_Adv_Title_LOGO(void);
void callGoBackAdvertise(void);
void callBoxAdvice(void);
void callLoadData(int n);
int GetMenuMode(int n);
void syCfgSetSoundMode(int mode);

/* The second half's menu entries and the two small windows. */
extern unsigned char D_0c2881f4, D_0c2881f5, D_0c2881f6, D_0c2881f7;
extern char D_0c0a0ebc[], D_0c0a0ec0[];
extern LABEL D_0c09df14[], D_0c09df6c[], D_0c09d6d4[], D_0c09e468[], D_0c09e360[6], D_0c09e22c[7], D_0c09dfc4[7][2];
extern SPRITE D_0c09fca0[], D_0c09fc90[];
extern int D_0c0ee378[2][6], D_0c0ee340[2][7];
void SetAudio(void);
void SetSEvolume(void);
void Voice_Init(void);
void gdc_VolStreamSong(int vol);
void gdc_FileLoadStop(void);
void gdc_FileLoadInit(void);
void gdc_CourseStartLoadReq(void);
void gdc_StopStreamSongDisk(void);
void SetMenuClass(int no);
void ndPuru2Start(int port, int kind, int n);
int ndPuru2Stop(int port);

/* Stand-ins. A function that is written as W4 W1 ... is not decompiled: the build puts the original's instructions there (+asmfunc).
 * W1 is one instruction, so that the compiler sees each function at its real distance and picks bsr or jsr as Sega's did. */
#define W1 _builtin_sleep();
#define W4 W1 W1 W1 W1
#define W16 W4 W4 W4 W4
#define W64 W16 W16 W16 W16
#define W256 W64 W64 W64 W64
#define W1024 W256 W256 W256 W256

void menuSpriteAttrInit(SPR *a)
{
    a->x = 0.0f;
    a->y = 0.0f;
    a->z = 1.0f;
    a->w = 1.0f;
    a->h = 1.0f;
    a->u0 = 0.0f;
    a->v0 = 0.0f;
    a->u1 = 1.0f;
    a->v1 = 1.0f;
    a->turn = 0;
    a->attr = 0x300a;
    a->alpha = 1.0f;
    a->fade = -1;
}

void menuPutSprites(SPRITE *s, SPR *a, int x, int y)
{
    LOOK *t;
    TEXSET *q;
    TEXINFO *e;
    int n, i;

    a->z = D_0c29f794;
    for (; s->no != 0; s++) {
        a->tex = s->no;
        t = &D_0c09f908[s->look];
        a->w = t->w;
        a->h = t->h;
        a->u0 = t->u0;
        a->v0 = t->v0;
        a->u1 = t->u1;
        a->v1 = t->v1;
        n = s->num;
        a->x = s->x + x;
        a->y = s->y + y;
        switch (t->color) {
        case 0: break;
        case 1: nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f); break;
        case 2: nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f); break;
        case 3: nlObjPutSetFadeColor(0.5f, 0.5f, 0.5f); break;
        case 4: nlObjPutSetFadeColor(1.0f, 0.77f, 0.0f); break;
        case 5: nlObjPutSetFadeColor(0.1f, 0.4f, 1.0f);
        }
        while (n--) {
            nlSpritePut(a);
            for (i = 12; i >= 0; i--) {
                if (0U) ;    /* no code: starts the choice of scratch registers anew */
                if (a->tex >= D_0c0ee3a8[i].first) {
                    e = (q = &D_0c0ee3a8[i])->tex;
                    a->x += e[a->tex - q->first].w;
                    break;
                }
            }
        }
        ResetFadeColor();
    }
}

void putString(int color, float x, float y, float size, char *text)
{
    float w, h, px;

    if (!*text) return;
    pfSetFilterMode(1);
    pfSetZ(D_0c29f794);
    pfSetFont(color & 3);
    w = h = size;
    if (color & 0x20000) h *= 1.5f;
    pfSize(w, h);
    if (color & 16) pfColor(0xff000000, 0xff000000, 0xff000000, 0xff000000);
    else if (color & 32) pfColor(0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff);
    else if (color & 64) pfColor(0xffffc500, 0xffffc500, 0xffffc500, 0xffffc500);
    else if (color & 128) pfColor(0xff707070, 0xff707070, 0xff707070, 0xff707070);
    px = x;
    if (color & 4) {
        w = pfLength(text);
        px -= w * 0.5f;
    } else if (color & 8) {
        w = pfLength(text);
        px -= w;
    }
    pfLocate(px, y);
    pfPuts(text);
    pfSetFilterMode(0);
}

void PutStringFixPfont(int color, float x, float y, void *text, float size, float w)
{
    char buf[4];
    float h, len;
    int n, i;

    pfSetFont(color & 3);
    h = w;
    if (color & 0x20000) h *= 1.5f;
    pfSize(w, h);
    for (n = 0; ((char *)text)[n] != 0; n++) ;
    len = (n - 1) * size;
    if (color & 4) x -= len * 0.5f;
    else if (color & 8) x -= len;
    buf[1] = 0;
    for (i = 0; i < n; i++) {
        buf[0] = ((char *)text)[i];
        color &= ~8;
        color |= 4;
        putString(color, x, y, w, buf);
        x += size;
    }
}

void SetScreen(int mode)
{
    switch (mode) {
    case 0:
        D_0c29f6ec.tex = 98;
        D_0c29f6ec.x = 0.0f;
        D_0c29f6ec.y = 0.0f;
        D_0c29f6ec.z = 0.4f;
        D_0c29f6ec.w = 40.0f;
        D_0c29f6ec.h = 30.0f;
        D_0c29f6ec.u0 = 0.0f;
        D_0c29f6ec.v0 = 0.0f;
        D_0c29f6ec.u1 = 1.0f;
        D_0c29f6ec.v1 = 1.0f;
        D_0c29f6ec.turn = 0;
        D_0c29f6ec.attr = 0x3005;
        D_0c29f6ec.fade = 2;
        D_0c29f6ec.alpha = 0.0f;
        D_0c29f7a4 = 0.0f;
        pfSetZ(0.1f);
        break;
    case 1:
        D_0c29f6ec.alpha = 0.0f;
    case 4:
        D_0c29f7a4 = 0.0f;
        break;
    case 2:
        D_0c29f6ec.alpha = 1.0f;
    case 5:
        D_0c29f7a4 = 1.0f;
        break;
    case 3:
        D_0c29f6ec.alpha = 0.75f;
    case 6:
        D_0c29f7a4 = 0.75f;
        break;
    }
}

void ExecScreen(void)
{
    if (_builtin_fabsf(D_0c29f7a4 - D_0c29f6ec.alpha) < FADE_STEP) {
        D_0c29f6ec.alpha = D_0c29f7a4;
    } else {
        D_0c29f6ec.alpha += FADE_STEP *
            ((D_0c29f7a4 - D_0c29f6ec.alpha) > 0.0f ? 1 : (D_0c29f7a4 - D_0c29f6ec.alpha) < 0.0f ? -1 : 0);
    }
    if (D_0c29f6ec.alpha != 0.0f) {
        nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
        nlSpritePut(&D_0c29f6ec);
        ResetFadeColor();
    }
}

void NextWindow(int window)
{
    *(int *)0x0C29EF20 = window;
}

void SetWindow(int no)
{
    WINDOW *w = &D_0c29eefc;
    int i;

    switch (no) {
    case 0:
    default: D_0c29ef18 = 0; break;
    case 1: D_0c29ef18 = D_0c09d358; D_0c29eeb8 = 1; break;
    case 2: D_0c29ef18 = D_0c09d340; D_0c29eeb8 = 1; break;
    case 3: D_0c29ef18 = D_0c09d1f0; break;
    case 10: D_0c29ef18 = D_0c09d2e8; break;
    case 11: D_0c29ef18 = D_0c09d2c0; break;
    case 13: D_0c29ef18 = D_0c09d2b0; break;
    case 14: D_0c29ef18 = D_0c09d258; break;
    case 12: D_0c29ef18 = D_0c09d270; break;
    case 4: D_0c29ef18 = D_0c09d1f8; break;
    case 5: D_0c29ef18 = D_0c09d208; break;
    case 6: D_0c29ef18 = D_0c09d218; break;
    case 7: D_0c29ef18 = D_0c09d228; break;
    case 8: D_0c29ef18 = D_0c09d238; break;
    case 9: D_0c29ef18 = D_0c09d248; break;
    case 15: D_0c29ef18 = D_0c09d320; break;
    case 16: D_0c29ef18 = D_0c09d330; break;
    }
    if (no == 0) {
        w->flag = 0;
        D_0c29eeb8 = 0;
        D_0c29ef1c = 0;
    } else {
        w->flag &= ~15;
        w->flag |= 2;
        D_0c29ef1c = 1;
    }
    w->page = 0;
    for (i = 0; i < 4; i++) w->cur[i] = 0;
    NextWindow(0);
}

void ExecWindow(void)
{
    WINDOW *w = &D_0c29eefc;
    int i;
    void (*g)(void);
    void (*f)(int, int);

    if (D_0c29ef18) {
        D_0c29f794 = 0.2f;
        w->menu = D_0c29ef18;
        for (i = 0; i < w->page; i++) w->menu = w->menu[w->cur[i] + 1].next;
        for (i = 0; i < (int)w->menu->exec; i++) {
            f = w->menu[i + 1].exec;
            if (f) {
                if (i != w->cur[w->page]) f(0, i);
                else f(1, i);
            }
        }
        g = (void (*)(void))w->menu->next;
        if (g) g();
    }
}

void menuReadPad(int on)
{
    short now[2];
    int rep, port;

    if (on == 0) {
        D_0c29eed4.trg = 0;
        D_0c29eed4.rep = 0;
        D_0c29eed4.wait = 0;
        D_0c29f7a8.x = D_0c29f7a8.y = 0;
        return;
    }
    port = 0;
    switch (port) {
    case 0:
        D_0c29eed4.trg = BUTTONS(D_0c1ebf6c[port].trg);
        rep = D_0c29eed4.rep;
        D_0c29eed4.rep = BUTTONS(D_0c1ebf6c[port].on);
        now[0] = (D_0c1ebf6c[port].x[0] >> 8) - 128;
        now[1] = (D_0c1ebf6c[port].x[3] >> 8) - 128;
        if (D_0c29f7a8.x > -100 && D_0c29f7a8.x < 100) {
            if (now[0] < -100) D_0c29eed4.trg |= 32;
            else if (now[0] > 100) D_0c29eed4.trg |= 64;
        }
        if (D_0c29f7a8.y > -100 && D_0c29f7a8.y < 100) {
            if (now[1] < -100) D_0c29eed4.trg |= 8;
            else if (now[1] > 100) D_0c29eed4.trg |= 16;
        }
        D_0c29f7a8.x = now[0];
        D_0c29f7a8.y = now[1];
        if (now[0] < -100) D_0c29eed4.rep |= 32;
        else if (now[0] > 100) D_0c29eed4.rep |= 64;
        if (now[1] < -100) D_0c29eed4.rep |= 8;
        else if (now[1] > 100) D_0c29eed4.rep |= 16;
    }
    if (D_0c29eed4.trg == 0 && D_0c29eed4.rep != 0 && D_0c29eed4.rep == rep) {
        if (D_0c29eed4.wait == 0) D_0c29eed4.wait = 6;
        else D_0c29eed4.wait--;
    } else {
        D_0c29eed4.wait = 20;
    }
}

int menuCursor(int win, int num, int mask)
{
    WINDOW *w = &D_0c29eee0[win];
    int *cur = &w->cur[w->page];
    int old = *cur;
    int dir = 0;
    int func;

    if (D_0c29ef1c == 1 && win == 0) return 0;
    if (!(w->flag & 4)) goto test;
    else if (D_0c29eed4.trg & 2) {
        func = (int)w->menu[*cur + 1].next;
        if (func) {
            w->flag |= 8;
            nlsndSeqRequest(0x605a9);
        }
        goto test;
    }
    if (D_0c29eed4.trg & 4) {
        w->flag |= 9;
        nlsndSeqRequest(0xb04a9);
        goto test;
    }
move:
    if (D_0c29eed4.trg & 8 || (D_0c29eed4.wait == 0 && D_0c29eed4.rep & 8)) {
        dir = -1;
        if (--*cur < 0) *cur = num - 1;
    } else if (D_0c29eed4.trg & 16 || (D_0c29eedc == 0 && D_0c29eed8 & 16)) {
        dir = 1;
down:
        if (++*cur >= num) *cur = 0;
    }
test:
    if ((1 << *cur) & mask) {
        if (dir) goto move;
        goto down;
    }
    if (*cur != old) {
        nlsndSeqRequest(0x404a9);
        return 1;
    }
    return 0;
}

int menuCursorBox(int win, int num, int mask)
{
    WINDOW *w = &D_0c29eee0[win];
    int *cur = &w->cur[w->page];
    int old = *cur;
    int in, n, func;

    if (D_0c29ef1c == 1 && win == 0) return 0;
    if (!(w->flag & 4)) goto test;
    else if (D_0c29eed4.trg & 2) {
        func = (int)w->menu[*cur + 1].next;
        if (func) {
            w->flag |= 8;
            nlsndSeqRequest(0x605a9);
        }
        goto test;
    }
    if (D_0c29eed4.trg & 4) {
        w->flag |= 9;
        nlsndSeqRequest(0xb04a9);
        goto test;
    }
move:
    in = *cur;
    if (in >= 2 && in < 18) in = 1;
    else in = 0;
    if (in == 1) {
        n = *cur - 2;
        if (D_0c29eed4.trg & 32 || (D_0c29eedc == 0 && D_0c29eed8 & 32)) n -= 4;
        if (D_0c29eed4.trg & 64 || (D_0c29eedc == 0 && D_0c29eed8 & 64)) n += 4;
        if (n < 0) n += 16;
        else if (n >= 16) n -= 16;
        *cur = n + 2;
        D_0c29ef38 = n / 4;
    }
    if (D_0c29eed4.trg & 8 || (D_0c29eed4.wait == 0 && D_0c29eed4.rep & 8)) {
        if (*cur == 18) *cur -= (3 - D_0c29ef38) * 4 + 1;
        else if (in == 1 && n % 4 == 0) *cur = 1;
        else if (--*cur < 0) *cur = num - 1;
    }
    if (D_0c29eed4.trg & 16 || (D_0c29eed4.wait == 0 && D_0c29eed4.rep & 16)) {
        if (*cur == 1) *cur += D_0c29ef38 * 4 + 1;
        else if (in == 1 && n % 4 == 3) *cur = 18;
        else if (++*cur >= num) *cur = 0;
    }
test:
    if ((1 << *cur) & mask) goto move;
    if (D_0c29ef38 == 3 && (mask & 0x3c000) == 0x3c000) D_0c29ef38 = 0;
    if (*cur != old) {
        nlsndSeqRequest(0x404a9);
        return 1;
    }
    return 0;
}

int menuChangeValue(int win, int *val, int num)
{
    WINDOW *w = &D_0c29eee0[win];
    int n = 0;

    if (D_0c29ef1c == 1 && win == 0) return 0;
    if (w->flag & 4) {
        if (*val < 0 || *val >= num) *val = 0;
        if ((D_0c29eed4.trg & 32) || (D_0c29eed4.wait == 0 && (D_0c29eed4.rep & 32))) {
            if (*val > 0) {
                (*val)--;
                n++;
            }
        }
        if ((D_0c29eed4.trg & 64) || (D_0c29eed4.wait == 0 && (D_0c29eed4.rep & 64))) {
            if (*val < num - 1) {
                (*val)++;
                n++;
            }
        }
    }
    if (n) nlsndSeqRequest(0x504a9);
    if (n) return 1;
    return 0;
}

int windowOpenStep(int n)
{
    WINDOW *w = &D_0c29eee0[1];

    if (!(w->flag & 2)) return 0;
    if (--D_0c0ee324 < 0) D_0c0ee324 = n;
    if (D_0c0ee324 == 0) {
        w->flag &= ~11;
        w->flag |= 4;
    }
    return 1;
}

int windowEnterStep(int n)
{
    WINDOW *w = &D_0c29eee0[1];

    if (!(w->flag & 8)) return 0;
    w->flag &= ~4;
    if (--D_0c0ee324 < 0) D_0c0ee324 = n;
    if (D_0c0ee324 == 0) {
        w->cur[++w->page] = 0;
        if ((w->flag & 1) || D_0c29ef20) windowClose();
        w->flag &= ~9;
        w->flag |= 2;
    }
    return 1;
}

int menuOpenStep(void)
{
    WINDOW *w = &D_0c29eee0[0];

    if (D_0c29ef1c == 1) return 0;
    if (!(w->flag & 2)) return 0;
    if (--D_0c0ee320 < 0) D_0c0ee320 = 20;
    else if (D_0c0ee320 == 0) {
        w->flag &= ~11;
        w->flag |= 4;
    }
    if ((D_0c29f798 -= 64) < 0) D_0c29f798 = 0;
    if (D_0c0ee320 < 15) {
        if ((D_0c29f79c -= 64) < 0) D_0c29f79c = 0;
    }
    return 1;
}

int menuEnterStep(void)
{
    WINDOW *w = &D_0c29eee0[0];

    if (D_0c29ef1c == 1 || !(w->flag & 8)) return 0;
    w->flag &= ~4;
    if (--D_0c0ee320 < 0) D_0c0ee320 = 20;
    else if (D_0c0ee320 == 0) {
        w->cur[++w->page] = 0;
        if (w->flag & 1) menuGoBack();
        w->flag &= ~9;
        w->flag |= 2;
    }
    if ((D_0c29f798 += 64) > 640) D_0c29f798 = 640;
    if (D_0c0ee320 < 15) {
        if ((D_0c29f79c += 64) > 640) D_0c29f79c = 640;
    }
    return 1;
}

void menuPutBackground(void)
{
    float z = D_0c29f794;

    if (D_0c1ebf54 == 1) return;
    {
        D_0c29f794 = 100.0f;
        D_0c29f75c.alpha = 0.5f;
        menuPutSprites(D_0c09fa90, &D_0c29f75c, 368, 208);
        D_0c29f75c.alpha = 1.0f;
        D_0c29f794 = z;
    }
}

void menuPutFrame(void)
{
    float z = D_0c29f794;

    D_0c29f794 = 99.9f;
    menuPutSprites(D_0c09fb00, &D_0c29f75c, D_0c29f798, 0);
    D_0c29f794 = z;
}

void menuPutHelpBar(float x, float y, int no)
{
    menuPutSprites(D_0c0ee430[no][D_0c29ef44][GetNowLanguage()], &D_0c29f75c, (int)x, (int)y);
}

void PutVM_Message(int color, float x, float y, int no, void *p)
{
    SPRITE s;
    float z = D_0c29f794;

    D_0c29f794 = 0.1f;
    if (D_0c0a0650[no][GetNowLanguage()].no) {
        s.no = D_0c0a0650[no][GetNowLanguage()].no;
        s.look = 0;
        if (color & 16) s.look = 8;
        else if (color & 32) s.look = 7;
        else if (color & 64) s.look = 10;
        s.num = 1;
        s.x = D_0c0a0650[no][GetNowLanguage()].x;
        s.y = 0;
        D_0c29f75c.attr = 0x3009;
        menuPutSprites(&s, &D_0c29f75c, (int)x, (int)y);
        D_0c29f75c.attr = 0x300a;
        if (D_0c0a0650[no][GetNowLanguage()].len) {
            /* Two discarded stores: no code, but each takes one scratch register, which gives r1 to the address below. */
            if (0U) D_0c29f7a4 = y;
            if (0U) D_0c29f7d0 = y;
            if (D_0c29eec8 == 0) y -= 6.0f; else y -= 8.0f;
            color = color & 0x73;
            PutStringFixPfont(color, x + D_0c0a0650[no][GetNowLanguage()].len, y, p, 14.0f, 1.0f);
        }
        D_0c29f794 = z;
    }
}

void putLevelCTFontAssist(int color, LABEL *l, int num, int cur, int off)
{
    int i, k, box, c;
    float size, x, dx, w;
    SPRITE *a, *b, *p;

    pfSetFilterMode(1);
    pfSetZ(D_0c29f794);
    pfSetFont(color & 3);
    for (i = 0; i < num; i++) {
        box = color;
        box &= 0x1000;
        if (box) {
            c = CheckBoxFlag(D_0c29eecc) << 2;
            if ((1 << i) & c) continue;
        }
        if (l[i].text == 0) continue;
        size = l[i].size;
        if (color & 16) {
            pfColor(0xff000000, 0xff000000, 0xff000000, 0xff000000);
        } else if (color & 32) {
            if (i == cur) {
                pfColor(0xffffc500, 0xffffc500, 0xffffc500, 0xffffc500);
            } else {
                if ((1 << i) & off) pfColor(0xff707070, 0xff707070, 0xff707070, 0xff707070);
                else pfColor(0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff);
            }
        }
        pfSize(size, size);
        x = l[i].x;
        if (color & 4) {
            w = pfLength(l[i].text);
            x -= w * 0.5f;
        } else if (color & 8) {
            w = pfLength(l[i].text);
            x -= w;
        }
        dx = 0.0f;
        if (!(color & 0x2000)) {
            if (i & 1) dx = D_0c29f79c;
            else dx = -D_0c29f79c;
        }
        pfLocate(x + dx, l[i].y);
        pfPuts(l[i].text);
        if (box) if (i >= 2 && i <= 17) {
            D_0c29f794 -= 0.01f;
            D_0c29f75c.turn = 0x800;
            if (D_0c2881f0.player[D_0c29eecc].boxes & (1 << (i - 2))) menuPutSprites(D_0c09fba8, &D_0c29f75c, (int)(l[i].x + dx), (int)(l[i].y + 8.0f));
            D_0c29f75c.turn = 0;
            D_0c29f794 += 0.01f;
        }
        if (!(color & 0x1f00)) continue;
        D_0c29f794 += 0.01f;
        if (box) {
            if (i == 0) {
                a = D_0c0a0a78;
                b = D_0c0a0a98;
            } else if (i == 1 || i == 18) {
                a = D_0c0a0ab8;
                b = D_0c0a0ad8;
            } else {
                a = D_0c0a0b38;
                b = D_0c0a0b58;
            }
        } else if (color & 0x400) {
            a = D_0c0a0af8;
            b = D_0c0a0b18;
        } else if ((color & 0x200) || i == num - 1) {
            a = D_0c0a0ab8;
            b = D_0c0a0ad8;
        } else if (color & 0x100) {
            a = D_0c0a0a38;
            b = D_0c0a0a58;
        } else if (color & 0x800) {
            a = D_0c0a09f8;
            b = D_0c0a0a18;
        }
        if (i != cur) {
            D_0c29f75c.alpha = 0.8f;
            if ((1 << i) & off) for (k = 0; k < 3; k++) b[k].look = 9;
            menuPutSprites(b, &D_0c29f75c, (int)(l[i].x + dx), (int)(l[i].y + 7.0f));
            if ((1 << i) & off) for (k = 0; k < 3; k++) b[k].look = 0;
            D_0c29f75c.alpha = 1.0f;
        } else {
            menuPutSprites(a, &D_0c29f75c, (int)(l[i].x + dx), (int)(l[i].y + 7.0f));
        }
        D_0c29f794 -= 0.01f;
    }
    pfSetFilterMode(0);
}

void putMenuValue(int color, LABEL *l, int num, int cur)
{
    float x, w, dx, t;
    char *s;
    int i, center, right;

    l += cur;
    if (l->text == 0) return;
    pfSetFilterMode(1);
    pfSetZ(D_0c29f794);
    pfSetFont(color & 3);
    w = l->size;
    pfSize(w, w);
    if (color & 16) pfColor(0xff000000, 0xff000000, 0xff000000, 0xff000000);
    else if (color & 32) pfColor(0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff);
    else if (color & 64) pfColor(0xffffc500, 0xffffc500, 0xffffc500, 0xffffc500);
    else if (color & 128) pfColor(0xff707070, 0xff707070, 0xff707070, 0xff707070);
    x = l->x;
    if (!(color & 0x2000)) {
        if (color & 0x4000) x += D_0c29f79c;
        else x -= D_0c29f79c;
    }
    w = pfLength(l->text);
    center = color & 4;
    right = color & 8;
    if (center) dx = -(w * 0.5f);
    else if (right) dx = -w;
    pfLocate(x + dx, l->y);
    pfPuts(l->text);
    if (color & 0x8000 && D_0c1ec050 & 16) {
        l -= cur;
        for (i = 0; i < num; i++) {
            t = pfLength(l[i].text);
            if (t > w) w = t;
        }
        s = D_0c0a0e84;
        if (cur > 0) {
            if (center) dx = -(w * 0.5f) - pfLength(s) - 5.0f;
            else if (right) dx = -w - pfLength(s) - 5.0f;
            else dx = -pfLength(s) - 5.0f;
            pfLocate(x + dx, l->y);
            pfPuts(D_0c0a0e88);
        }
        if (cur < num - 1) {
            if (center) dx = w * 0.5f + 5.0f;
            else if (right) dx = 5.0f;
            else dx = w + 5.0f;
            pfLocate(x + dx, l->y);
            pfPuts(s);
        }
    }
    pfSetFilterMode(0);
}

void putRecordUnit(int color, float x, float y, unsigned int val, int width, int kind, int size)
{
    char buf[32];
    int on = 1;
    char *p = &buf[31];
    int i, n;
    float len;

    *p = 0;
    pfSetFont(color & 3);
    if (kind == 3) {
        for (i = 2; i != 0; i--) *--p = ' ';
        if (D_0c29eec8 == 1) len = pfLength(D_0c0a0e8c);
        else len = pfLength(D_0c0a0e90);
        n = (width + 2) * size;
        if (color & 4) len = n / 2 - (float)(size * 2) + len * 0.5f + x;
        else if (color & 8) len = x - (float)(size * 2) + len;
        else len = n - (float)(size * 2) + x;
        if (D_0c29eec8 == 1) putString(color, len, y, 1.0f, D_0c0a0e8c);
        else putString(color, len, y, 1.0f, D_0c0a0e90);
    } else if (kind == 4) {
        for (i = 7; i != 0; i--) *--p = ' ';
        len = pfLength(D_0c0a0e94);
        n = (width + 7) * size;
        if (color & 4) len = n / 2 - (float)(size * 7) + len * 0.5f + x;
        else if (color & 8) len = x - (float)(size * 7) + len;
        else len = n - (float)(size * 7) + x;
        putString(color, len, y, 1.0f, D_0c0a0e94);
    } else if (kind == 5) {
        if (val != -1) val = ((val >> 20) & 15) * 1000000 + ((val >> 15) & 31) * 10000 + ((val >> 24) & 127) + 1958;
    }
    for (i = 0; i < width; i++) {
        if (kind == 1) {
            if (i < 3) on = 1;
            if (on) {
                if (i == 2) *--p = '.';
                else if (i == 5) *--p = ',';
            } else if (i == 5) *--p = ' ';
        } else if (kind == 2) {
            if (i < 5) on = 1;
            if (i == 2) *--p = '"';
            else if (i == 4) *--p = '\'';
        } else if (kind == 3) {
            if (i < 3) on = 1;
            if (i == 2) *--p = '.';
        } else if (kind == 5) {
            if (i < 8) on = 1;
            if (i == 4 || i == 6) *--p = '/';
        }
        if (on) {
            if (val != -1) *--p = val % 10 + '0';
            else *--p = '-';
        } else {
            *--p = ' ';
        }
        if (val != -1) val /= 10;
        if (val == -1 || val == 0) on = 0;
    }
    if (kind == 1) *--p = '$';
    PutStringFixPfont(color, x, y, p, size, 1.0f);
}

void putDriverName(int color, float x, float y, int no, int on)
{
    int n;

    if (no < 0) {
        putString(color, x, y, 1.0f, D_0c0a0e9c);
        return;
    }
    n = no - 4;
    if (n < 0) {
        putString(color, x, y, 1.0f, D_0c09d910[no].text);
        return;
    }
    if (on) ;
    else if (color & 32) {
        color &= ~32;
        color |= 64;
    }
    putString(color, x, y, 1.0f, D_0c09d910[n].text);
}

void putRecordFrame(int kind, int n, float x, float y)
{
    int i;

    if (kind == 0) menuPutSprites(D_0c0a0c08, &D_0c29f75c, (int)x, (int)y);
    else if (kind == 1) menuPutSprites(D_0c0a0c58, &D_0c29f75c, (int)x, (int)y);
    else if (kind == 2) menuPutSprites(D_0c0a0ca8, &D_0c29f75c, (int)x, (int)y);
    else if (kind == 3) menuPutSprites(D_0c0a0cf8, &D_0c29f75c, (int)x, (int)y);
    D_0c29f794 += 0.02f;
    D_0c29f75c.alpha = 0.8f;
    for (i = 0; i < n; i++) {
        if (i & 1) menuPutSprites(D_0c0a0d48, &D_0c29f75c, (int)x, (int)(i * 20 + y + 16.0f));
        else menuPutSprites(D_0c0a0d58, &D_0c29f75c, (int)x, (int)(i * 20 + y + 16.0f));
    }
    D_0c29f75c.alpha = 1.0f;
    D_0c29f794 -= 0.02f;
}

void PutRecords(int color, float x, float y, int course, int kind, int cur, int num, int flag)
{
    PLAYER *pl;
    RECORD *r;
    int i, n, k, w, unit;

    if (flag & 2) {
        if (kind < 8) k = 0;
        else k = 2;
        if (course >= 0) k++;
        putRecordFrame(k, num - cur + 1, x, y);
        x += 40.0f;
        y += 19.0f;
    }
    while (0) ;    /* no code: moves the choice of scratch registers one step */
    w = 12;
    if (color & 1) w = 14;
    else if (color & 2) w = 18;
    else if (color & 3) w = 12;
    if (course < 0) pl = &D_0c29ef60;
    else pl = &D_0c2881f0.player[course];
    if (kind < 8) {
        if (kind < 4) r = pl->fare[kind];
        else r = pl->fare2[kind - 4];
        for (i = cur; i <= num; i++) {
            if (r[i].driver < 0) {
                putString(color, x + 16.0f, y, 1.0f, D_0c0a0ea4);
            } else {
                n = Level_Calc(r[i].score);
                if (n == 999) n = 0;
                else if (n == 99) n = 1;
                else n += 2;
                putString(color, x + 16.0f, y, 1.0f, D_0c09f168[n]);
            }
            putRecordUnit(color, x + 144.0f, y, r[i].score, 8, 1, w);
            putDriverName(color, x + 284.0f, y, r[i].driver, 0);
            if (course < 0) {
                if (r[i].who != -1) PutStringFixPfont(color, x + 400.0f, y, &D_0c2881f0.player[r[i].who], w * 1.3f, 1.0f);
                else PutStringFixPfont(color, x + 400.0f, y, D_0c0a0ea8, w * 1.3f, 1.0f);
            } else {
                putRecordUnit(color, x + 400.0f, y, r[i].date, 8, 5, w);
            }
            y += 20.0f;
        }
    } else {
        r = pl->box[kind - 8];
        switch (kind) {
        case 8:
        default: unit = 3; break;
        case 12:
        case 20: unit = 4; break;
        case 9: case 10: case 11: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 21: case 22: case 23:
            unit = 2; break;
        }
        for (i = cur; i <= num; i++) {
            if (course < 0) {
                for (n = i; n >= 1; n--) {
                    if (r[i].score == -1 || r[i].score != r[n - 1].score) break;
                }
                putRecordUnit(color, x, y, n + 1, 3, 0, w);
            } else {
                putRecordUnit(color, x, y, r[i].who, 3, 0, w);
            }
            if (!(flag & 1)) {
                putRecordUnit(color, x + 116.0f, y, r[i].score, 8, unit, w);
                putDriverName(color, x + 268.0f, y, r[i].driver, 0);
                if (course < 0) {
                    if (r[i].who != -1) PutStringFixPfont(color, x + 384.0f, y, &D_0c2881f0.player[r[i].who], w * 1.3f, 1.0f);
                    else PutStringFixPfont(color, x + 384.0f, y, D_0c0a0ea8, w * 1.3f, 1.0f);
                } else {
                    putRecordUnit(color, x + 384.0f, y, r[i].date, 8, 5, w);
                }
            } else {
                putRecordUnit(color, x + 104.0f, y, r[i].score, 8, unit, w);
                if (course < 0) {
                    if (r[i].who != -1) PutStringFixPfont(color, x + 252.0f, y, &D_0c2881f0.player[r[i].who], w * 1.3f, 1.0f);
                    else PutStringFixPfont(color, x + 252.0f, y, D_0c0a0ea8, w * 1.3f, 1.0f);
                } else {
                    putDriverName(color, x + 252.0f, y, r[i].driver, 0);
                }
            }
            y += 20.0f;
        }
    }
}

int PutWindow(int n, float x, float y)
{
    int r = -1;

    D_0c29f794 += 0.02f;
    D_0c29f75c.alpha = 0.8f;
    if (n <= 2) r = Put_Window_SpriteXtoY((int)(x + 160.0f), (int)(y + 72.0f), D_0c29f794, 19.0f, 8.0f, D_0c29f75c.alpha, 6, 3, n);
    else if (n == 3) r = Put_Window_SpriteXtoY((int)(x + 312.0f), (int)(y + 72.0f), D_0c29f794, 38.0f, 8.0f, D_0c29f75c.alpha, 6, 3, n);
    D_0c29f75c.alpha = 1.0f;
    D_0c29f794 -= 0.02f;
    return r;
}

void menuItemName(int on)
{
    SAVE *s = &D_0c2881f0;
    int *p = &D_0c29eecc;
    int num = s->num;
    int n = num;
    int x;

    if (on) {
        if (n < 4) n++;
        if (menuChangeValue(0, p, n) == 1) D_0c29ef38 = 0;
        if ((D_0c29eee0[0].flag & 4) && (D_0c29eed4.trg & 2) && D_0c29ef1c == 0) if (*p >= s->num) {
            callNameEntry();
            return;
        }
    } else if (*p >= num) {
        *p = 0;
    }
    if (on && D_0c29ef1c == 0) x = 0x8017;
    else x = 23;
    if (0U) n++;        /* no code: this use only puts n in the original register */
    putMenuValue(x, D_0c09d860, n, *p);
    x = D_0c29f79c + 232;
    if (*p >= s->num) {
        if (!on || D_0c2881fe || (D_0c1ec050 & 16) || D_0c29ef1c == 1) menuPutSprites(D_0c09fd00, &D_0c29f75c, x, 136);
    } else {
        PutStringFixPfont(23, x, 128.0f, &s->player[*p], 18.0f, 1.0f);
    }
}

void menuItemCabbie(int on)
{
    int n = 8;
    int *p;
    int k;

    if (!(D_0c2881f0.c00 & 1)) n = 4;
    p = &D_0c29ef48;
    if (*p >= n) *p = 0;
    if (on) menuChangeValue(0, p, n);
    D_0c177208 = D_0c29ef48;
    if (on) k = 0x8017;
    else k = 23;
    putMenuValue(k, D_0c09d910, n, *p);
    k = *p - 4;
    if (k >= 0) menuPutSprites(D_0c0ee410[k], &D_0c29f75c, (int)(D_0c09d910[0].x + D_0c29f79c), (int)(D_0c09d910[0].y + 8.0f));
}

void menuItemTimeSetting(int on)
{
    unsigned char *p = &D_0c2881f1;
    int v = *p;

    if (on) {
        if (menuChangeValue(0, &v, 8) == 1) *p = v;
    }
    if (on) putMenuValue(0x8017, D_0c09ddb4, 8, v);
    else putMenuValue(23, D_0c09ddb4, 8, v);
}

void menuItemDifficulty(int on, int which)
{
    float x, y;
    unsigned char *p;
    int num;
    int v, i;
    int n = 8;

    if (which == 1) {
        p = &D_0c2881f2;
        x = D_0c29f79c + 478;
        num = n;
        y = 154.0f;
    } else if (which == 2) {
        p = &D_0c2881f3;
        x = 478 - D_0c29f79c;
        num = n;
        y = 188.0f;
    }
    /* no code: these uses only put values in the original registers */
    if (0U) { on++; on++; }
    v = *p;
    if (on) {
        if (0U) { n++; n++; }
        if (menuChangeValue(0, &v, num) == 1) *p = v;
    }
    if (0U) { num++; }
    putString(40, x + -82.0f, y + -7.0f, 1.0f, D_0c0a0eac);
    putString(32, x + 82.0f, y + -7.0f, 1.0f, D_0c0a0eb4);
    for (i = 0; i < num; i++) {
        if (i <= v) menuPutSprites(D_0c09fc70, &D_0c29f75c, (int)(x + ((i - 3) * 20 - 10)), (int)y);
        else menuPutSprites(D_0c09fc80, &D_0c29f75c, (int)(x + ((i - 3) * 20 - 10)), (int)y);
    }
}

void menuItemVolume(int on, int which)
{
    float x, y;
    unsigned char *p;
    int v, i;
    int num;
    SAVE *s = &D_0c2881f0;

    if (which == 4) {
        p = &s->c04;
        num = 8;
        x = 478 - D_0c29f79c;
        y = 256.0f;
    } else {
        p = &s->c05;
        num = 8;
        x = D_0c29f79c + 478;
        y = 290.0f;
    }
    v = *p;
    if (on) {
        if (menuChangeValue(0, &v, num + 1) == 1) {
            *p = v;
            SetSEvolume();
            Voice_Init();
            gdc_VolStreamSong(127);
        }
    }
    putString(40, x + -82.0f, y + -7.0f, 1.0f, D_0c0a0ebc);
    putString(32, x + 82.0f, y + -7.0f, 1.0f, D_0c0a0ec0);
    for (i = 0; i < num; i++) {
        if (i < v) menuPutSprites(D_0c09fc70, &D_0c29f75c, (int)(x + ((i - 3) * 20 - 10)), (int)y);
        else menuPutSprites(D_0c09fc80, &D_0c29f75c, (int)(x + ((i - 3) * 20 - 10)), (int)y);
    }
}

void menuItemAudio(int on)
{
    int *p = &D_0c29eec4;
    int v = *p;

    if (on) {
        if (menuChangeValue(0, &v, 2) == 1) {
            *p = v;
            SetAudio();
        }
    }
    if (on) putMenuValue(0xc017, D_0c09df14, 2, v);
    else putMenuValue(0x4017, D_0c09df14, 2, v);
}

void menuItemVibration(int on)
{
    unsigned char *p;
    int win, v;
    unsigned char none = 0;

    if (D_0c0401f0() == 1) p = &D_0c2881f7;
    else p = &none;
    win = D_0c29ef1c == 1;
    v = *p;
    if (on) {
        if (menuChangeValue(win, &v, 2) == 1) {
            *p = v;
            if (win == 0) {
                if (v) ndPuru2Start(2, 1, 0);
                else ndPuru2Stop(2);
            }
        }
    }
    if (0U) win++;      /* no code: this use only puts win in the original register */
    if (win == 1) {
        if (on) putMenuValue(0xa044, D_0c09d6d4, 2, v);
        else if (D_0c0401f0() == 1) putMenuValue(0x2024, D_0c09d6d4, 2, v);
        else putMenuValue(0x2084, D_0c09d6d4, 2, v);
    } else {
        if (on) putMenuValue(0xc017, D_0c09df6c, 2, v);
        else putMenuValue(0x4017, D_0c09df6c, 2, v);
    }
}

void menuItemController(int on)
{
    SAVE *s = &D_0c2881f0;
    unsigned char *p = &s->c06;
    int v = *p;
    int *q, *r;
    LABEL *l, *m;
    int n, i;
    SPRITE *a;

    if (on) {
        if (menuChangeValue(0, &v, 2) == 1) *p = v;
    }
    if (padPortAConnected() != 1) return;
    if (0U) { *p = 0; *p = 1; *p = 2; }
    if (on) putMenuValue(0x8013, D_0c09e468, 2, v);
    else putMenuValue(19, D_0c09e468, 2, v);
    if (D_0c29ef44 == 1) {
        a = D_0c09fca0;
        q = D_0c0ee378[s->c06];
        l = D_0c09e360;
        n = 6;
    } else {
        a = D_0c09fc90;
        q = D_0c0ee340[s->c06];
        l = D_0c09e22c;
        n = 7;
    }
    menuPutSprites(a, &D_0c29f75c, -D_0c29f79c, 0);
    for (i = 0, r = q; i < n; i = i + 1, l++) {
        if (0U) { l++; r++; r++; r++; q++; }       /* no code: these uses only put the loop variables in the original registers */
        putString(19, l->x + D_0c29f79c, l->y, 1.0f, l->text);
        m = D_0c09dfc4[*r++];
        putString(32, l->x + m->x + D_0c29f79c, l->y + m->y, 1.0f, m->text);
        m++;
        putString(32, l->x + m->x + D_0c29f79c, l->y + m->y, 1.0f, m->text);
    }
}

void menuItemRecords(int on, int which)
{
    int player, bits, i, num, cur, a, b;
    register WINDOW *w;

    if (!on) return;
    w = &D_0c29eee0[0];
    player = w->cur[1] - 1;
    if (which != 2) {
        menuChangeValue(0, &D_0c29ef4c, 4);
        putMenuValue(0x8013, D_0c09e85c, 4, D_0c29ef4c);
        PutRecords(36, D_0c29f79c + 120, 128.0f, player, which * 4 + D_0c29ef4c, 0, 9, 2);
    } else {
        if (player < 0) {
            bits = 0xffff;
            for (i = 0; i < 4; i++) bits &= CheckBoxFlag(i);
        } else {
            bits = CheckBoxFlag(player);
        }
        num = 8;
        a = bits & 0x3000;
        if (a == 0x3000) num = 7;
        b = bits & 0xc000;
        if (b == 0xc000) num--;
        menuChangeValue(0, &D_0c29ef4c, num);
        cur = D_0c29ef4c;
        if (a == 0x3000 && b != 0xc000) if (cur == num - 1) cur++;
        b = cur * 2;
        if (!((1 << b) & bits)) {
            putMenuValue(0x8013, D_0c09e90c, num, cur);
            PutRecords(36, D_0c29f79c + 120, 128.0f, player, which * 4 + b, 0, 4, 2);
        }
        if (!((1 << (b + 1)) & bits)) {
            putMenuValue(0x8013, D_0c09ea6c, num, cur);
            PutRecords(36, D_0c29f79c + 120, 268.0f, player, which * 4 + b + 1, 0, 4, 2);
        }
    }
}

void menuItemBoxRecord(int on, int no)
{
    if (!on) return;
    if (PutWindow(2, D_0c29f79c + 312, 264.0f) != 1) return;
    if (!(D_0c29eed8 & 0x600)) {
        putString(35, D_0c29f79c + 328, 272.0f, 1.0f, D_0c0a0ec4);
        PutRecords(36, D_0c29f79c + 328, 300.0f, D_0c29eecc, no + 6, 0, 4, 1);
    } else {
        putString(35, D_0c29f79c + 328, 272.0f, 1.0f, D_0c0a0ecc);
        PutRecords(36, D_0c29f79c + 328, 300.0f, -1, no + 6, 0, 4, 1);
    }
}

void windowReturn(void)
{
    if (D_0c29ef20) {
        SetWindow(D_0c29ef20);
        D_0c29ef20 = 0;
    } else {
        SetScreen(4);
        SetWindow(0);
        D_0c29eeb8 = 0;
        D_0c1ebf54 = D_0c29ef30;
        D_0c1ebf58 = D_0c29ef34;
        if (D_0c1ebf54 == 0) {
            D_0c1ebf30 = 0;
            D_0c1ebf34 = 0;
            D_0c1ebf2c = 0;
        }
    }
}

void windowClose(void)
{
    WINDOW *w = &D_0c29eee0[1];

    if (D_0c29ef20) {
        SetWindow(D_0c29ef20);
        D_0c29ef20 = 0;
    } else if (w->page <= 1) {
        windowReturn();
    } else {
        w->page -= 2;
    }
}

void windowRetry(void)
{
    D_0c1ebf58 = 0;
    gdc_FileLoadStop();
    gdc_FileLoadInit();
    gdc_CourseStartLoadReq();
    SetScreen(4);
    SetWindow(0);
    D_0c29eeb8 = 0;
    gdc_StopStreamSongDisk();
}

void windowGoMenu(void)
{
    D_0c1ebf54 = 3;
    D_0c1ebf58 = 0;
    if (GetMenuMode(0) <= 1) SetMenuClass(0);
    else SetMenuClass(1);
    SetScreen(4);
    SetWindow(0);
    D_0c29eeb8 = 0;
    gdc_StopStreamSongDisk();
}

void windowLoadData(void)
{
    WINDOW *w = &D_0c29eee0[1];
    int r;

    if (D_0c29ef28) return;
    if (D_0c29ef24 == 1) {
        D_0c29ef24 = 2;
        w->flag = 2;
    }
    if (windowOpenStep(0) == 1) {
        r = buIsExistFile(D_0c29eec0, D_0c0a0edc);
        if (r) {
            if (r != -251) {
                callWarnning(r);
            } else {
            SetWindow(0);
            D_0c1ebf54 = D_0c29ef30;
            D_0c1ebf58 = D_0c29ef34;
            callSaveData(0);
            D_0c29ef2c = 0;
            }
            return;
        }
        D_0c29f6e8 = 3;
        return;
    }
    if (D_0c2881fe) D_0c29eecc = 0;
    if (D_0c29ef30 == 0 && D_0c29ef34 == 0) PutVM_Message(32, 98.0f, 240.0f, 11, D_0c09ee08[D_0c29eec0]);
    else PutVM_Message(32, 134.0f, 240.0f, 16, 0);
    PutVM_Message(32, 220.0f, 368.0f, 7, D_0c09ee08[D_0c29eec0]);
    Start_LoadSave((D_0c29eec0 >> 1) * 6 + 1, 0);
    if (D_0c29f6e8 > 0) {
        D_0c29f6e8--;
        return;
    }
    r = LoadBackupData(D_0c29eec0);
    End_LoadSave(0);
    if (r) {
        callWarnning(r);
        return;
    }
    windowEnterStep(20);
    SetTotalRecords();
    windowClose();
    SetScreen(4);
    SetWindow(0);
    if (D_0c29ef24 == 2) D_0c29ef24 = 3;
}

void windowSaveData(void)
{
    WINDOW *w = &D_0c29eee0[1];
    int r;
    int one;

    if (D_0c29ef28) return;
    if (D_0c29ef24 == 1) {
        D_0c29ef24 = 2;
        w->flag = 2;
        if (D_0c29ef2c) return;
        SetWindow(4);
        return;
    }
    one = 1;
    if (windowOpenStep(0) == 1) {
        while (1) {
            r = buIsExistFile(D_0c29eec0, D_0c0a0edc);
            if (r != -1) break;
        }
        D_0c29f7ac = r;
        if (r == 0 || r == -251) {
            D_0c0ee590 = one;
            D_0c29f6e8 = 3;
            return;
        }
        callWarnning(r);
        return;
    }
    if (w->flag & 4) {
        if (D_0c29f7ac == 0 && D_0c29ef24 == 2) {
            if (D_0c29eed4.trg & 24) D_0c0ee590 = (D_0c0ee590 + one) & one;
            else if (D_0c29eed4.trg & 4) D_0c0ee590 = 0;
            /* no code: these uses only put the three numbers in the original registers and pool places */
            if (0U) { PutVM_Message(0, 220.0f, 0.0f, 0, 0); PutVM_Message(0, 220.0f, 0.0f, 0, 0); PutVM_Message(0, 240.0f, 0.0f, 0, 0); }
            PutVM_Message(32, 190.0f, 176.0f, 35, 0);
            PutVM_Message(32, 190.0f, 208.0f, 36, 0);
            putLevelCTFontAssist(0x2024, D_0c09d72c[0], 2, (D_0c0ee590 + 1) & 1, 0);
            PutVM_Message(32, 220.0f, 368.0f, 7, D_0c09ee08[D_0c29eec0]);
            if (!(D_0c29eed4.trg & 6)) return;
        } else {
            if (D_0c29f7ac == -251 && !(D_0c29eed4.trg & 2)) {
                PutVM_Message(32, 118.0f, 240.0f, 5, D_0c09ee08[D_0c29eec0]);
                PutVM_Message(32, 220.0f, 368.0f, 7, D_0c09ee08[D_0c29eec0]);
                return;
            }
            D_0c0ee590 = one;
        }
        w->flag &= ~4;
        w->flag |= 8;
    }
    if (D_0c0ee590 == 0) {
        SetWindow(9);
        return;
    }
    if (D_0c29f7ac == -251) PutVM_Message(32, 191.0f, 240.0f, 8, D_0c09ee08[D_0c29eec0]);
    else PutVM_Message(32, 135.0f, 240.0f, 6, 0);
    PutVM_Message(32, 220.0f, 368.0f, 7, D_0c09ee08[D_0c29eec0]);
    Start_LoadSave((D_0c29eec0 >> 1) * 6 + 1, 1);
    if (D_0c29f6e8 > 0) {
        D_0c29f6e8--;
        return;
    }
    r = SaveBackupData(D_0c29eec0);
    End_LoadSave(1);
    if (r) {
        callWarnning(r);
        return;
    }
    windowEnterStep(20);
    windowClose();
    SetScreen(4);
    SetWindow(0);
    if (D_0c0ee590 == 1 && D_0c29ef24 == 2) D_0c29ef24 = 3;
}

void windowCardError(void)
{
    WINDOW *w;

    windowOpenStep(20);
    w = &D_0c29eee0[1];
    if (w->flag & 4) {
        if (D_0c29ef24 == 1) {
            D_0c29ef24 = 2;
            D_0c29eee0[1].flag |= 9;
            if (D_0c29ef2c == 0) NextWindow(4);
            else NextWindow(5);
        } else if (D_0c29eed4.trg & 1) {
            w->flag |= 9;
            D_0c29ef24 = 0;
            NextWindow(9);
        }
    }
    if (D_0c29ef2c == 0) PutVM_Message(32, 160.0f, 208.0f, 18, 0);
    else PutVM_Message(32, 160.0f, 208.0f, 13, 0);
    PutVM_Message(32, 160.0f, 272.0f, 3, 0);
    PutVM_Message(32, 160.0f, 304.0f, 4, 0);
    PutVM_Message(32, 220.0f, 368.0f, 7, D_0c09ee08[D_0c29eec0]);
    windowEnterStep(20);
}

void windowCardMissing(void)
{
    WINDOW *w;

    windowOpenStep(20);
    PutVM_Message(32, 160.0f, 144.0f, 0, 0);
    PutVM_Message(32, 160.0f, 176.0f, 1, 0);
    PutVM_Message(32, 160.0f, 208.0f, 2, D_0c29ef40);
    PutVM_Message(32, 160.0f, 272.0f, 3, 0);
    PutVM_Message(32, 160.0f, 304.0f, 4, 0);
    w = &D_0c29eee0[1];
    if (w->flag & 4) {
        if (D_0c29ef24 == 1) {
            D_0c29ef24 = 2;
            D_0c29eee0[1].flag |= 9;
            if (D_0c29ef2c == 0) NextWindow(4);
            else NextWindow(5);
        } else if (D_0c29eed4.trg & 1) {
            w->flag |= 9;
            D_0c29ef24 = 0;
            NextWindow(9);
        }
    }
    windowEnterStep(20);
}

void windowCardDriveError(void)
{
    WINDOW *w;

    windowOpenStep(20);
    PutVM_Message(32, 160.0f, 112.0f, 9, D_0c09ee08[D_0c29eec0]);
    PutVM_Message(32, 160.0f, 144.0f, 10, D_0c09ee08[D_0c29eec0]);
    PutVM_Message(32, 160.0f, 176.0f, 1, 0);
    PutVM_Message(32, 160.0f, 208.0f, 2, D_0c29ef40);
    PutVM_Message(32, 160.0f, 272.0f, 3, 0);
    PutVM_Message(32, 160.0f, 304.0f, 4, 0);
    PutVM_Message(32, 220.0f, 368.0f, 7, D_0c09ee08[D_0c29eec0]);
    w = &D_0c29eee0[1];
    if (w->flag & 4) {
        if (D_0c29ef24 == 1) {
            D_0c29ef24 = 2;
            D_0c29eee0[1].flag |= 9;
            if (D_0c29ef2c == 0) NextWindow(4);
            else NextWindow(5);
        } else if (D_0c29eed4.trg & 1) {
            w->flag |= 9;
            D_0c29ef24 = 0;
            NextWindow(9);
        }
    }
    windowEnterStep(20);
}

void windowSaveOff(void)
{
    WINDOW *w;

    windowOpenStep(60);
    PutVM_Message(32, 209.0f, 240.0f, 38, 0);
    w = &D_0c29eee0[1];
    if (w->flag & 4) w->flag |= 9;
    if (windowEnterStep(0) == 1) {
        SetScreen(4);
        SetWindow(0);
        D_0c29ef24 = 0;
    }
}

void windowPause(void)
{
    int off = 0;

    windowOpenStep(1);
    if (!D_0c0401f0()) off = 8;
    if (!(D_0c29eed4.trg & 4)) menuCursor(1, 4, off);
    putLevelCTFontAssist(0x2020, D_0c09d624, 4, (&D_0c29eee0[1])->cur[(&D_0c29eee0[1])->page], off);
    putString(36, 310.0f, 62.0f, 1.2f, D_0c0a0eec);
    windowEnterStep(20);
}

void windowTryAgain(void)
{
    WINDOW *p = &D_0c29eee0[1];
    int *v;
    int pad;
    int k;

    windowOpenStep(1);
    menuCursor(1, 2, 0);
    putLevelCTFontAssist(0x2026, D_0c09d5a0, 3, p->cur[p->page], 0);
    if (p->flag & 4) {
        k = D_0c29eed4.trg;
        pad = k;
        v = D_0c0ee328;
        if ((k & 2) && p->cur[p->page] == 0) {
            v[0] = 631;
            Voice_Request(D_0c0ee328, 0, 127, 0);
        } else if (((pad & 2) && p->cur[p->page] == 1) || (pad & 4)) {
            v[0] = 605;
            Voice_Request(D_0c0ee328, 0, 127, 0);
            NextWindow(3);
        }
    }
    windowEnterStep(90);
}

void windowRecordEntry(void)
{
    WINDOW *p = &D_0c29eee0[1];
    unsigned int off;
    int i, row, color, n;

    windowOpenStep(10);
    n = 6;
    off = 0xffffffff << D_0c2881f0.num;
    if (D_0c2881f0.num < 4) off &= ~0x10;
    off &= ~0x20;
    menuCursor(1, 6, off);
    PutVM_Message(32, 223.0f, 112.0f, 29, 0);
    for (i = 0, row = 0; i < n; i++) {
        if (!((1 << i) & off)) {
            if (i == p->cur[p->page]) color = 0x2044;
            else color = 0x2024;
            if (i < D_0c2881f0.num) {
                PutVM_Message(color, 240.0f, row * 32 + 144, 30, &D_0c2881f0.player[i]);
                row++;
            } else if (i == 4) {
                PutVM_Message(color, 240.0f, row * 32 + 144, 31, 0);
                row++;
            } else if (i == 5) {
                PutVM_Message(color, 240.0f, row * 32 + 144, 32, 0);
                row++;
            }
        }
    }
    if (p->flag & 4) {
        if (D_0c29eed4.trg & 2) {
            if (p->cur[p->page] < 4) {
                D_0c29eecc = p->cur[p->page];
                memmove(D_0c29ef50, &D_0c2881f0.player[D_0c29eecc], 4);
                memmove(D_0c29ef54, &D_0c2881f0.player[D_0c29eecc], 4);
            } else if (p->cur[p->page] == 4) {
                D_0c29eecc = D_0c2881f0.num;
                callNameEntry();
                return;
            }
        }
    }
    windowEnterStep(20);
}

void windowNameSelect(void)
{
    WINDOW *p, *q, *r;
    int off, old;

    windowOpenStep(10);
    q = &D_0c29eee0[0];
    if (q->cur[q->page] <= 1) off = 0;
    else if (q->cur[q->page] == 2) off = ~(1 << D_0c2881fe);
    else if (q->cur[q->page] <= 4) off = 0xffffffff << D_0c2881fe;
    else off = 15;
    p = &D_0c29eee0[1];
    old = p->cur[p->page];
    menuCursor(1, 4, off);
    D_0c29eecc = p->cur[p->page];
    if ((D_0c1ec050 & 16) || p->cur[p->page] != old) {
        menuPutSprites(D_0c0a0bf8, &D_0c29f75c, 400, D_0c29eecc * 80 + 136);
    }
    if (p->flag & 4) {
        if (D_0c29eed4.trg & 2) {
            memmove(D_0c29ef50, &D_0c288200[D_0c29eecc], 4);
            r = &D_0c29eee0[0];
            if (r->cur[r->page] == 2) callNameEntry();
            else if (r->cur[r->page] == 3) callNameDelete();
            else if (r->cur[r->page] == 4) callNameEntry();
            else windowEnterStep(20);
            return;
        }
    }
    windowEnterStep(20);
}

int windowNameDelete(void)
{

    windowOpenStep(10);
    menuCursor(1, 2, 0);
    putLevelCTFontAssist(36, D_0c09d72c[0], 2, (&D_0c29eee0[1])->cur[(&D_0c29eee0[1])->page], 0);
    PutVM_Message(32, 195.0f, 208.0f, 24, D_0c29ef50);
    return windowEnterStep(20);
}

int windowNameErase(void)
{
    int i;
    SAVE *s;

    windowOpenStep(60);
    PutVM_Message(32, 240.0f, 240.0f, 25, D_0c29ef50);
    if (D_0c29eee0[1].flag & 4) {
        D_0c29eee0[1].flag |= 8;
        s = &D_0c2881f0;
        i = D_0c29eecc;
        while (++i < s->num) s->player[i - 1] = s->player[i];
        saveBufferInit(&s->player[i - 1]);
        s->num--;
    }
    NextWindow(0);
    return windowEnterStep(0);
}

int windowNameEntry(void)
{
    WINDOW *w = &D_0c29eee0[1];
    int i, j, n;
    char *p, *q;

    windowOpenStep(20);
    menuCursor(1, 1, 0);
    if (w->flag & 4) {
        EditEntryName(1);
        if (D_0c29eed4.trg & 4) {
            if (D_0c29eee0[0].cur[0] <= 1)
                NextWindow(10);
        }
        if (D_0c29eed4.trg & 2) {
            CheckXWord(D_0c29ef50);
            for (i = 0; i < 4; i++) {
                p = (char *)&D_0c2881f0.player[i];
                n = 0;
                for (j = 0; j < 3; j++)
                    if (*p++ == D_0c29ef50[j])
                        n++;
                if (n >= 3) {
                    NextWindow(14);
                    break;
                }
            }
        }
    }
    return windowEnterStep(20);
}

/* The two calls for message 33 are written twice; the compiler joins them. The `if (0U)` lines make no code: they only give the
   compiler the same order of registers as Sega's. One load (D_0c29ef50) still comes one instruction too late. */
int windowNameConfirm(void)
{
    WINDOW *w = D_0c29eee0;
    WINDOW *p = D_0c29eee0 + 1;
    char s[32], *t, *q;
    int i, c;

    if (0U) { w->cur[0]++; }
    if (0U) { p++; p++; }
    if (windowOpenStep(10) == 1)
        memmove(D_0c29ef54, &D_0c288200[D_0c29eecc], 4);
    menuCursor(1, 2, 0);
    if (0U) { if (i < 197.0f) i++; }
    if (0U) menuCursor((int)D_0c09d72c, (int)D_0c29ef50, 0);
    if (0U) { D_0c29f7a4 *= 208.0f; D_0c29f7a4 *= 208.0f; }
    if (memcmp(D_0c29ef54, D_0c0a0ea8, 4) == 0) {
        if (w->cur[0] <= 1) {
            putLevelCTFontAssist(0x2024, *D_0c09d72c, 2, p->cur[p->page], 0);
            PutVM_Message(32, 197.0f, 208.0f, 33, D_0c29ef50);
        } else {
            putLevelCTFontAssist(0x2024, *D_0c09d72c, 2, p->cur[p->page], 0);
            PutVM_Message(32, 197.0f, 208.0f, 20, D_0c29ef50);
        }
    } else if (w->cur[0] <= 1) {
        putLevelCTFontAssist(0x2024, *D_0c09d72c, 2, p->cur[p->page], 0);
        PutVM_Message(32, 197.0f, 208.0f, 33, D_0c29ef50);
    } else {
        putLevelCTFontAssist(0x2024, *D_0c09d72c, 2, p->cur[p->page], 0);
        t = s;
        i = 0;
        q = D_0c29ef54;
        for (; i < 3 && 1; i++) *t++ = *q++;
        i = 4;
        c = ' ';
        for (; i; i--) *t++ = c;
        for (i = 0, q = D_0c29ef50; i < 3 && 1; i++) *t++ = *q++;
        if (0U) { if (i < 3) i++; }
        *t = 0;
        if (0U) { CheckXWord(D_0c29ef54); CheckXWord(D_0c29ef54); CheckXWord(D_0c29ef54); memmove(D_0c29ef54, D_0c29ef50, 4); menuCursor(0x2024, 0, 0); menuCursor(0x2024, 0, 0); menuCursor(0x2024, 0, 0); }
        PutVM_Message(32, 154.0f, 208.0f, 27, s);
    }
    return windowEnterStep(20);
}

void windowNameSet(void)
{
    WINDOW *w = &D_0c29eee0[0], *p = w + 1;
    char s[32], *t, *q;
    int i, n, c;
    int one = 1;

    windowOpenStep(60);
    if (p->flag & 4) {
        if (memcmp(D_0c29ef54, D_0c0a0ea8, 4) == 0)
            D_0c2881f0.num++;
        memmove(&D_0c288200[D_0c29eecc], D_0c29ef50, 4);
        p->flag |= 8;
    }
    NextWindow(0);
    if (0U) { memmove(D_0c29ef54, D_0c29ef50, 4); p++; p++; p++; }
    if (memcmp(D_0c29ef54, D_0c0a0ea8, 4) == 0) {
        if (w->cur[0] <= one) goto add;
            PutVM_Message(32, 237.0f, 240.0f, 22, D_0c29ef50);
    } else if (w->cur[0] <= one) {
add:
        PutVM_Message(32, 238.0f, 240.0f, 34, D_0c29ef50);
    } else {
        t = s;
        i = 0;
        q = D_0c29ef54;
        for (; i < 3 && 1; i++) *t++ = *q++;
        i = 4;
        c = ' ';
        for (; i; i--) *t++ = c;
        for (i = 0, q = D_0c29ef50; i < 3 && 1; i++) *t++ = *q++;
        if (0U) { if (i < 3) i++; }
        *t = 0;
        PutVM_Message(32, 191.0f, 240.0f, 28, s);
    }
    if (windowEnterStep(0) == 1 && w->cur[0] <= one && (p->flag & 2)) {
        CheckRanking(&D_0c29eed0);
        callSaveData(1);
    }
}

int windowNameExists(void)
{
    WINDOW *w;
    int trg;

    windowOpenStep(20);
    w = &D_0c29eee0[1];
    if (w->flag & 4) {
        
        if (((trg = D_0c29eed4.trg) & 2) || (trg & 4))
            w->flag |= 8;
    }
    NextWindow(13);
    PutVM_Message(32, 149.0f, 240.0f, 21, 0);
    return windowEnterStep(20);
}

int windowBoxAdvice(void)
{
    WINDOW *p = &D_0c29eee0[1];

    if (windowOpenStep(1) == 1) Init_Window_Sprite(3);
    if ((p->flag & 4) && (D_0c29eed4.trg & 5)) p->flag |= 8;
    NextWindow(0);
    if (PutWindow(3, 8.0f, 264.0f) == 1) {
        putString(35, 428.0f, 272.0f, 1.0f, D_0c0a0ef4);
        putString(32, 520.0f, 272.0f, 1.0f, D_0c0a0efc);
        putString(35, 32.0f, 272.0f, 1.0f, D_0c0a0f0c);
        menuPutSprites(D_0c0ee500[(&D_0c29eee0[0])->cur[(&D_0c29eee0[0])->page] - 2][GetNowLanguage()], &D_0c29f75c, 64, 304);
    }
    return windowEnterStep(20);
}

int windowGotBike(void)
{
    WINDOW *p = &D_0c29eee0[1];
    int i, k;
    float f;

    if (D_0c1ebfa0[0].push & 0x400) p->flag = 2;
    if (windowOpenStep(0) == 1) {
        D_0c29f7b4.x = 2560.0f;
        D_0c29f7b4.y = -32.0f;
        D_0c29f7bc.x = 150.0f;
        D_0c29f7bc.y = 0.0f;
        D_0c29f7bc.z = 500.0f;
        D_0c29f7c8.x = 0;
        D_0c29f7c8.y = 0x4000;
        D_0c29f7c8.z = 0x800;
        D_0c29f7d0 = 10.0f;
        D_0c29f7d4 = -1.0f;
        D_0c29f7b0 = 180;
        D_0c0ee328[0] = 698;
        Voice_Request(D_0c0ee328, 0, 127, 0);
    }
    if (p->flag & 4) {
        k = D_0c29f7b0;
        if ((k -= 30.0f) > 0) {
            D_0c29f7b4.x -= 40.0f;
            D_0c29f7c8.y = (int)(nlFastSin(0x10000 - (k << 7)) * 65536.0f);
            f = k;
            if (D_0c29f7bc.x > 0.0f) D_0c29f7bc.x -= D_0c29f7bc.x / f;
            if (D_0c29f7bc.z > 0.0f) D_0c29f7bc.z -= D_0c29f7bc.z / f;
            if (k == 30) nlsndSeqRequest(0x40ba9);
        } else {
            D_0c29f7d0 = 1.0f;
            if (D_0c29f7b0 == 0) D_0c29f7b4.x = 0.0f;
            else D_0c29f7b4.x -= D_0c29f7b4.x / (float)D_0c29f7b0;
            D_0c29f7b4.y = 32.0f;
            D_0c29f7bc.x = 0.0f;
            D_0c29f7bc.z = 0.0f;
            D_0c29f7c8.y = 0;
            if (D_0c29f7d4 < 0.0f) D_0c29f7d4 += 0.1f;
            if (D_0c29f7c8.x > 0) D_0c29f7c8.x -= 256;
            if (D_0c29f7c8.z > 0) D_0c29f7c8.z -= 256;
            if (D_0c29f7b0 == 10) nlsndSeqRequest(0xa04a9);
        }
        if (D_0c29f7b0 > 0) {
            if (D_0c29f7b0 == 1) {
                p->flag |= 8;
                nlsndSeqRequest(0x308a9);
            }
            D_0c29f7b0--;
        }
    }
    if ((float)D_0c29f7b0 > 30.0f) putString(38, D_0c29f7b4.x + 320.0f, D_0c29f7b4.y + 240.0f, D_0c29f7d0, D_0c0a0f44);
    else putString(38, D_0c29f7b4.x + 320.0f, D_0c29f7b4.y + 240.0f, D_0c29f7d0, D_0c0a0f5c);
    nlPushUnitMatrix();
    nlSetTranslate(&D_0c29f7bc);
    nlTranslate(0.0f, -8.0f, -60.0f);
    nlRotateAY(D_0c29f7c8.y + 0xf000);
    nlRotateAY(D_0c29f7c8.y);
    for (i = 0; i < 4; i++) {
        nlPushMatrix(0);
        nlTranslate(D_0c0a0f14[i].x, D_0c0a0f14[i].y, D_0c0a0f14[i].z);
        if (i < 2 && (float)D_0c29f7b0 > 30.0f) nlRotateAX((unsigned short)(D_0c1ec050 << 10));
        if (i >= 1) {
            nlRotateAX(D_0c29f7c8.x);
            nlRotateAZ(D_0c29f7c8.z);
        }
        if (i >= 2) nlTranslate(0.0f, D_0c29f7d4 + -3.5f, 0.0f);
        nlObjPut(D_0c0ee594[i]);
        nlPopMatrix(1);
    }
    nlPopMatrix(1);
    NextWindow(0);
    return windowEnterStep(60);
}

void menuSetMode(void)
{
    WINDOW *p = &D_0c29eee0[0];

    D_0c1ebf54 = 1;
    switch (p->cur[0]) {
    default:
    case 0:
        D_0c1ebf58 = 4;
        D_0c1ebf30 = 0;
        MiniGame_No = 0;
        break;
    case 1:
        D_0c1ebf58 = 4;
        D_0c1ebf30 = 1;
        MiniGame_No = 0;
        break;
    case 2:
        D_0c1ebf58 = 0;
        D_0c1ebf30 = 2;
        MiniGame_No = p->cur[1] - 2;
        break;
    }
    D_0c29eed0 = 0;
    D_0c1ebf38 = 0;
    if (D_0c1ebf30 == 2 && MiniGame_No == 15) CourseMode = 0;
    else CourseMode = D_0c1ebf30;
    req_load();
    SetScreen(0);
    End_Adv_Title_LOGO();
}

void menuGoBack(void)
{
    WINDOW *p = &D_0c29eee0[0];

    if (p->page <= 1) {
        callGoBackAdvertise();
    } else {
        p->page = p->page - 2;
        if (p->page == 0) {
            if (GetMenuMode(0) == 3 || GetMenuMode(0) == 5) {
                if (p->cur[p->page] == 3) syCfgSetSoundMode(D_0c29eec4);
                callSaveData(1);
            }
        }
    }
}

void menuRecordViewHandler(void)
{
    register WINDOW *p = &D_0c29eee0[0];
    int color;

    if (menuOpenStep() == 1) D_0c29ef4c = 0;
    if (menuCursor(0, 4, 0) == 1) D_0c29ef4c = 0;
    menuPutFrame();
    color = 0x20013;
    if (p->cur[1] == 0) {
        putString(color, D_0c29f798 + 32, 36.0f, 1.52f, D_0c0a0f70);
    } else {
        PutStringFixPfont(color, D_0c29f798 + 32, 36.0f, &D_0c288200[p->cur[1] - 1], 30.0f, 1.52f);
        putString(color, D_0c29f798 + 132, 36.0f, 1.52f, D_0c0a0ec4);
    }
    if (p->cur[p->page] == 3) menuPutHelpBar(-D_0c29f798, 416.0f, 0);
    else menuPutHelpBar(-D_0c29f798, 416.0f, 4);
    putLevelCTFontAssist(1047, D_0c09e7ac, 4, p->cur[p->page], 0);
    menuEnterStep();
}

void menuControllerHandler(void)
{
    WINDOW *p = &D_0c29eee0[0];
    int off = 0;

    menuOpenStep();
    if (!padPortAConnected()) off = 1;
    menuCursor(0, 2, off);
    menuPutFrame();
    putString(0x20013, D_0c29f798 + 32, 36.0f, 1.52f, D_0c0a0f80);
    if (p->cur[p->page] == 0) menuPutHelpBar(-D_0c29f798, 416.0f, 2);
    else menuPutHelpBar(-D_0c29f798, 416.0f, 0);
    putLevelCTFontAssist(535, D_0c09e4c0, 2, p->cur[p->page], off);
    menuEnterStep();
}

int menuRuleHandler(void)
{
    WINDOW *w = &D_0c29eee0[0];

    menuOpenStep();
    menuCursor(0, 5, 0);
    menuPutFrame();
    if (w->cur[0] == 0)
        menuPutSprites(D_0c09fb58, &D_0c29f75c, D_0c29f798 + 8, 24);
    else
        menuPutSprites(D_0c09fb70, &D_0c29f75c, D_0c29f798 + 8, 24);
    menuPutHelpBar(-D_0c29f798, 416.0f, 0);
    putLevelCTFontAssist(2071, D_0c09d784, 5, (&D_0c29eee0[0])->cur[(&D_0c29eee0[0])->page], 0);
    if ((w->flag & 4) && (D_0c29eed4.trg & 2) && D_0c29ef1c == 0) {
        if (w->cur[w->page] < 4) {
            D_0c0ee328[0] = D_0c0a0e28[w->cur[w->page]];
            Voice_Request(D_0c0ee328, 0, 127, 0);
        }
    }
    return menuEnterStep();
}

int menuCrazyBoxHandler(void)
{
    WINDOW *w;
    int lang, off, i;
    float x, y;
    char *text;

    switch (D_0c29eec8) {
    case 1:
        lang = 1;
        break;
    default:
        lang = 0;
        break;
    }
    w = &D_0c29eee0[0];
    if (menuOpenStep() == 1) D_0c29ef38 = 0;
    off = CheckBoxFlag(D_0c29eecc) << 2;
    if (D_0c2881f0.num == 0) off = 0x3fffe;
    /* no code: these uses only put values in the original registers */
    if (0) menuPutFrame();
    menuCursorBox(0, 19, off);
    menuPutFrame();
    menuPutSprites(D_0c09fb88, &D_0c29f75c, D_0c29f798 + 8, 24);
    if (0U) {
        lang++;
        off++; off++; off++; off++; off++;
    }
    if (0U) ;
    if (w->cur[w->page] == 0 || w->cur[w->page] == 1) menuPutHelpBar(-D_0c29f798, 416.0f, 2);
    else if (w->cur[w->page] == 18) menuPutHelpBar(-D_0c29f798, 416.0f, 0);
    else menuPutHelpBar(-D_0c29f798, 416.0f, 1);
    putLevelCTFontAssist(0x1017, D_0c09da70, 19, w->cur[w->page], off);
    if (w->cur[w->page] == 1) {
        Init_Window_Sprite(2);
        if (PutWindow(1, D_0c29f79c + 312, 112.0f) == 1) {
            putString(0x4023, D_0c29f79c + 328, 120.0f, 1.0f, D_0c09ef08[w->cur[w->page]]);
            putString(0x4020, D_0c29f79c + 328, 140.0f, 1.0f, D_0c09d910[D_0c29ef48 & 3].text);
            menuPutSprites(D_0c0ee420[D_0c29ef48 & 3], &D_0c29f75c, D_0c29f79c + 572, 200);
            if (0U) ;
            for (i = 0; i < 5; i++) {
                putString(0x4020, D_0c29f79c + 344, y = i * 18 + 158, 1.0f, D_0c09f2c8[5 * lang][i]);
                x = D_0c29f79c + 444;
                if (i == 3 && (D_0c29ef48 & 3) == 2 && !(D_0c2881f0.c00 & 32)) text = lang * 32 + D_0c09f288[0];
                else text = D_0c09f2c8[(D_0c29ef48 & 3) + 1 + lang * 5][i];
                if (0U) { D_0c29f79c = 0x4020; }
                putString(0x4020, x, y, 1.0f, text);
            }
        }
    } else if (w->cur[w->page] >= 2 && w->cur[w->page] <= 17) {
        if (PutWindow(1, D_0c29f79c + 312, 112.0f) == 1) {
            putString(0x23, D_0c29f79c + 400, 232.0f, 1.0f, D_0c0a0f94);
            putString(0x20, D_0c29f79c + 510, 232.0f, 1.0f, D_0c0a0efc);
            putString(0x4023, D_0c29f79c + 328, 120.0f, 1.0f, D_0c09ef08[w->cur[w->page]]);
            putString(0x23, D_0c29f79c + 328, 146.0f, 1.0f, D_0c0a0fa0);
            menuPutSprites(D_0c0ee480[w->cur[w->page] - 2][GetNowLanguage()], &D_0c29f75c, D_0c29f79c + 344, 178);
        }
        if ((w->flag & 4) && D_0c29ef1c == 0) {
            if (D_0c29eed4.trg & 1) callBoxAdvice();
            if (D_0c29eed4.trg & 2) {
                D_0c0ee328[0] = D_0c0a0e28[w->cur[w->page] + 2];
                Voice_Request(D_0c0ee328, 0, 127, 0);
            }
        }
    } else {
        Init_Window_Sprite(1);
        Init_Window_Sprite(2);
    }
    return menuEnterStep();
}

int menuOptionHandler(void)
{
    WINDOW *w = &D_0c29eee0[0];
    int off = 0;

    menuOpenStep();
    if (D_0c0401f0() == 0) off = 128;
    menuCursor(0, 9, off);
    menuPutFrame();
    menuPutSprites(D_0c09fc58, &D_0c29f75c, D_0c29f798 + 8, 24);
    if (w->cur[w->page] == 6 || w->cur[w->page] == 8) menuPutHelpBar(-D_0c29f798, 416.0f, 0);
    else menuPutHelpBar(-D_0c29f798, 416.0f, 2);
    putLevelCTFontAssist(0x817, D_0c09e518, 9, w->cur[w->page], off);
    return menuEnterStep();
}

void menuRecordsHandler(void)
{
    int i, n, off = 0;
    float x;

    menuOpenStep();
    for (i = D_0c2881f0.num + 1; i < 5; i++)
        off |= 1 << i;
    menuCursor(0, 6, off);
    menuPutFrame();
    menuPutSprites(D_0c09fcb0, &D_0c29f75c, D_0c29f798 + 8, 24);
    menuPutHelpBar(-D_0c29f798, 416.0f, 0);
    putLevelCTFontAssist(279, D_0c09e6a4, 6, (&D_0c29eee0[0])->cur[(&D_0c29eee0[0])->page], off);
    for (i = 1; i < 5; i++) {
        n = D_0c29f79c;
        if (i & 1) x = n - 64;
        else x = -64 - n;
        PutStringFixPfont(23, D_0c09e6a4[i].x + x, D_0c09e6a4[i].y, &D_0c2881f0.player[i - 1], 20.0f, 1.0f);
    }
    menuEnterStep();
}

int menuSaveLoadHandler(void)
{
    WINDOW *w = &D_0c29eee0[0];
    int i, n, off = 0, x, y, mask;
    float x1, x2, y1;

    menuOpenStep();
    if (!buIsReady(D_0c29eec0))
        off = 3;
    n = D_0c2881f0.num;
    if (n >= 4)
        off |= 4;
    else if (n <= 0)
        off |= 24;
    menuCursor(0, 6, off);
    menuPutFrame();
    menuPutSprites(D_0c09fce0, &D_0c29f75c, D_0c29f798 + 8, 24);
    menuPutHelpBar(-D_0c29f798, 416.0f, 0);
    putLevelCTFontAssist(279, D_0c09ebcc, 6, w->cur[w->page], off);
    if (w->cur[w->page] <= 1)
        mask = 0;
    else {
        n = 0xffffffff << D_0c2881f0.num;
        if (w->cur[w->page] == 2)
            mask = ~n;
        else if (w->cur[w->page] <= 4)
            mask = n;
        else
            mask = 15;
    }
    for (i = 0; i < 4; i++) {
        float fx, fy;

        if (i & 1)
            fx = D_0c29f79c;
        else
            fx = -D_0c29f79c;
        fy = i * 80 + 136;
        D_0c29f794 += 0.02f;
        menuPutSprites(D_0c0ee580[i], &D_0c29f75c, fx + 504.0f, fy);
        if (!(mask & (1 << i)))
            menuPutSprites(D_0c0a0bd8, &D_0c29f75c, fx + 364.0f, fy);
        else {
            D_0c29f75c.alpha = 0.8f;
            menuPutSprites(D_0c0a0be8, &D_0c29f75c, fx + 364.0f, fy);
            D_0c29f75c.alpha = 1.0f;
        }
        D_0c29f794 -= 0.02f;
        putRecordUnit(23, fx + 364.0f, fy + -8.0f, i + 1, 1, 0, 16);
        if (i < D_0c2881f0.num)
            PutStringFixPfont(23, fx + 504.0f, fy + -8.0f, &D_0c2881f0.player[i], 20.0f, 1.0f);
        else
            putString(23, fx + 504.0f, fy + -8.0f, 1.0f, D_0c0a0fa8);
    }
    if ((w->flag & 4) && (D_0c29eed4.trg & 2) && D_0c29ef1c == 0) {
        switch (w->cur[w->page]) {
        case 0:
            SetScreen(3);
            callSaveData(0);
            break;
        case 1:
            SetScreen(3);
            callLoadData(0);
            break;
        case 2:
        case 3:
        case 4:
            D_0c29ef30 = D_0c1ebf54;
            D_0c29ef34 = D_0c1ebf58;
            SetWindow(11);
            nlsndSeqRequest(0x605a9);
            break;
        }
    }
    return menuEnterStep();
}

void menuTopHandler(void)
{

    menuOpenStep();
    menuCursor(0, 7, 0);
    menuPutFrame();
    menuPutSprites(D_0c09fb38, &D_0c29f75c, D_0c29f798 + 8, 24);
    menuPutHelpBar(-D_0c29f798, 416.0f, 0);
    putLevelCTFontAssist(279, D_0c09ecd4, 7, (&D_0c29eee0[0])->cur[(&D_0c29eee0[0])->page], 0);
    menuEnterStep();
}

/* Not in this unit (+tail): the rest of the file, as far as the functions above call it. */
void menuFileRest(void)
{
    W256 W64 W64
}
void callNameEntry(void)
{
    W16 W4 W4 W1 W1
}
void callNameDelete(void)
{
    W16 W4 W4
}
void callBoxAdvice(void)
{
    W16 W16 W4 W4
}
void callLoadData(int n)
{
    W16 W16
}
void callSaveData(int n)
{
    W64 W16 W4 W4 W4 W1 W1
}
void callWarnning(int n)
{
    W16 W4 W1 W1 W1
}
void callGoBackAdvertise(void)
{
    W16 W16 W4 W4 W4 W1 W1
}
int CheckBoxFlag(int n)
{
    W64 W16 W16 W4 W4 W4 return 0;
}
int padPortAConnected(void)
{
    W64 W64 W16 W16 W4 W4 W4 W1 return 0;
}
int D_0c0401f0(void)
{
    W16 W16 W4 W4 W1 return 0;
}
int GetNowLanguage()
{
    W4 W1 W1 W1 return 0;
}
