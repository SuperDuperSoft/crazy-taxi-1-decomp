/* @unit 0C048984-0C048AA0 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C048984-0C048AA0: run the traffic lights at a crossing. */

typedef struct { float x, y, z; } VEC;
typedef struct {
    int head[5];
    int flag;                       /* 14: low 4 bits phase, 0x10 changing, 0x1000 waits for the car */
    int id[12];                     /* 18 */
    int pt[12];                     /* 48 */
    VEC pos;                        /* 78 */
    int time;                       /* 84 */
    int count;                      /* 88 */
} SIGNAL;
typedef struct { char pad[120]; VEC pos; } CAR;

extern CAR *D_0c29f7f0;
extern float D_0c29f7d8;
float nlLength(VEC *a, VEC *b);
void courseStatusEntry(int id, int pt);

void signalExec(SIGNAL *p)
{
    int i;
    int start, end;
    int wait, phase;
    float d;

    if (p->flag & 0x1000) {
        d = nlLength(&D_0c29f7f0->pos, &p->pos);
        if (d > D_0c29f7d8 && d < D_0c29f7d8 + 30.0f) {
            p->flag = 0;
            p->count = 8;
            p->flag |= 0x1010;
        }
    }
    if (p->count < 0) {
        wait = p->flag & 0x1000;
        phase = p->flag & 15;
        phase = (phase + 1) % 2;
        p->flag = wait + phase;
        p->count = p->time;
    } else if (p->count < 180) {
        p->flag |= 16;
    }
    for (i = 0, start = (p->flag & 15) * 6, end = start + 6; i < 12; i++) {
        if (i < start || i >= end || (p->flag & 16)) {
            if (p->id[i]) {
                courseStatusEntry(p->id[i], p->pt[i]);
            }
        }
    }
    p->count--;
}
