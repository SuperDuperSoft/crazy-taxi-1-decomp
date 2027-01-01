/* @unit 0C02C810-0C02CC04 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02C810-0C02CC04: replay loop and end roll states
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC pos; int c0c; float ground; int c14; float y; } HIT;
typedef struct { char c00[84]; int i54; char c58[32]; VEC pos; short rx, ry, rz; char c8a[34]; short ax, aae, az, ab2; float mat[16]; char cf4[44]; int i120; } CAR;
typedef struct { VEC p; int i0c, i10, i14; } SPOT;                     /* 24 bytes */
typedef struct { char c00[8]; VEC pos; int c14; signed char spot[16]; } POINT;    /* 40 bytes */

extern int CourseMode, D_0c1ebf54, D_0c1ebf58, D_0c1ebf60, D_0c177208, D_0c2a2b10;
extern CAR D_0c176e4c[];
extern short D_0c1775da;
extern char D_0c1775c0[], D_0c5aa130[], D_0c5aa228[];
extern void *D_0c0e4114[];
extern POINT D_0c0d9e08[246];
extern SPOT D_0c177274[64];
extern void (*D_0c08a554[16])(void);

void ExecAdvCamera(void);
void camUpdate(int n);
void Exec_Fog(void);
void execPlayer(int n);
void execPlayerADV(int n);
int replay(int n);
void exec_CarMain(void);
int getKyakuOffFlag(void);
void exec_KyakuMain(void);
void ExecSetObject(void);
void ExecKyakuArea(void);
void ExecHelicopter(void);
void Act_Execute(void);
void nlPushUnitMatrix(void);
void nlTranslateV(VEC *v);
void nlRotateAY(int a);
void nlRotateAX(int a);
void nlRotateAZ(int a);
void nlPushMatrix(int n);
void nlPopMatrix(int n);
void nlTranslate(float x, float y, float z);
void nlGetMatrix(float *m);
void nlObjPutUseViewMatrix(void *obj);
HIT *GetCollision2D(VEC *v, float r);
void entryCarPut(int n);
void trafficControl(int n);
void crowdSpawn(void);
void nlExecuteEvent(void);
void ExecColliObj(void);
void PutCourse(void);
void GoiTool(int n);
void Sound_Init(void);
void gdc_StopStreamSongAll(void);
void nlSetBackColor(int a, int b, int c);
int replayChangeControl(int n);
void Initialize_Replay(void);
void setReplayType(int n);
void SetAdvCamera(void *p, int n);
void MotionBlurOn(void);
void SetMotionBlurStrength(float f);
void SetMotionBlurColor(float r, float g, float b);
void InitEndRoll(void);
void ExecRenderTexture1st(void);
void ExecRenderTexture2nd(void);
void ExecEndRoll(void);

void exec_loop_Replay(void)
{
    VEC v;
    HIT *h;
    POINT *p;
    int i;
    VEC *w;

    if (0) ExecAdvCamera();                         /* code left out of the release, by the registers */
    ExecAdvCamera();
    camUpdate(0);
    Exec_Fog();
    if (D_0c1ebf54 == 0) execPlayer(0);
    else execPlayerADV(0);
    if (replay(0) != 4) {
        exec_CarMain();
        if (!getKyakuOffFlag()) exec_KyakuMain();
        ExecSetObject();
        ExecKyakuArea();
        if (CourseMode == 0) ExecHelicopter();
        Act_Execute();
    } else {
        w = &(*D_0c176e4c).pos;
        nlPushUnitMatrix();
        nlTranslateV(&(*D_0c176e4c).pos);
        nlRotateAY((unsigned short)(*D_0c176e4c).ry);
        nlRotateAX((unsigned short)(*D_0c176e4c).rx);
        nlRotateAZ((unsigned short)(*D_0c176e4c).rz);
        nlPushMatrix(0);
        nlRotateAX((unsigned short)(*D_0c176e4c).ax);
        nlRotateAZ((unsigned short)(*D_0c176e4c).az);
        nlTranslate(0.0f, -2.5f, 0.0f);
        nlGetMatrix((*D_0c176e4c).mat);
        nlObjPutUseViewMatrix(D_0c0e4114[D_0c177208]);
        nlPopMatrix(1);
        nlPopMatrix(1);
        p = D_0c0d9e08;
        i = 246;
        do {
            v = p->pos;
            h = GetCollision2D(&v, 0.0f);
            v.y = h->y;
            nlPushMatrix(0);
            nlTranslateV(&v);
            nlRotateAY((unsigned short)D_0c1775da);
            nlObjPutUseViewMatrix(D_0c5aa130);
            nlPopMatrix(1);
            v = D_0c177274[p->spot[0]].p;
            h = GetCollision2D(&v, 0.0f);
            v.y = h->y;
            nlPushMatrix(0);
            nlTranslateV(&v);
            nlRotateAY((unsigned short)D_0c1775da);
            nlObjPutUseViewMatrix(D_0c5aa228);
            nlPopMatrix(1);
            p++;
        } while (--i);
    }
    entryCarPut(1);
    if (replay(0) != 4) trafficControl(1);
    if (replay(0) != 4) crowdSpawn();
    if (replay(0) != 4) {
        nlExecuteEvent();
        ExecColliObj();
    }
    PutCourse();
    GoiTool(1);
}

void gameState12(void)
{
    void (*init)(void);

    Sound_Init();
    gdc_StopStreamSongAll();
    nlSetBackColor(0, 0, 0);
    D_0c2a2b10 = 1;
    replayChangeControl(-1);
    init = Initialize_Replay;
    init();
    setReplayType(3);
    SetAdvCamera(D_0c1775c0, 1);
    MotionBlurOn();
    MotionBlurOn();
    SetMotionBlurStrength(0.5f);
    SetMotionBlurColor(0.9f, 0.8f, 0.5f);
    InitEndRoll();
    D_0c1ebf58++;
    D_0c1ebf60 = 0;
}

void gameState13(void)
{
    void (*exec)(void);

    D_0c1ebf60++;
    ExecRenderTexture1st();
    if (!replayChangeControl(3)) {
        exec = exec_loop_Replay;
        exec();
    }
    ExecRenderTexture2nd();
    ExecEndRoll();
}

void GameExecState(void)
{
    void (*exec)(void) = D_0c08a554[D_0c1ebf58 % 16];

    if (exec == 0) D_0c1ebf58 = 0;
    else exec();
}
