/* @unit 0C03007C-0C0301A4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C03007C-0C0301A4: clears the second texture coordinate of a model's strips.
 * Behind it: find the size of a model from its parts, and switch the shadow bits of a model. */

typedef struct {
    int flag;                       /* 00: 0 ends the list */
    int i4, i8, ic;
    float x, y, z, r;               /* 10: bounding ball */
    int i20;
    int tex;                        /* 24 */
    int pad[9];
    int size;                       /* 4C: bytes of strips after this header */
} MESH;
typedef struct { int flag; int num; } STRIP;
typedef struct { int flag; float x, y, z, r; int i14; MESH mesh[1]; } OBJ;

typedef struct { int flag; float x, y, z, u, v; int c, d; } XA;

void FUN_0c03007c(OBJ *obj)
{
    MESH *top;
    char *p, *data;
    char *c;
    int i, n, t, *q;

    if (obj->flag >= 0 && obj->mesh[0].flag != 0) {
        c = (char *)obj;
        c += 24;
        do {
            top = (MESH *)c;
            t = top->tex;
            p = (char *)top + 80;
            data = p;
            switch (top->tex) { case -3:
                for (;;) {
                    t = ((STRIP *)p)->flag;
                    if (t <= 0) break;
                    n = ((STRIP *)p)->num;
                    q = (int *)(p + 8);
                    for (i = 0; i < n; i++) {
                        if (*q & 1) {
                            *(int *)&((XA *)q)->v = 0;
                            q += 8;
                        } else {
                            q += 2;
                        }
                    }
                    p = (char *)q;
                }
            }
            c = data + top->size;
            t = *(int *)c;
        } while (t != 0);
    }
}

typedef struct {                    /* one part of a model: this head, then "size" bytes */
    int flag;                       /* 0 ends the list; C0 are the shadow bits */
    float f4[4];
    float y, z;                     /* 14 */
    float r;                        /* 1C */
    int i20[11];
    int size;                       /* 4C */
} PART;

typedef struct {
    int no;                         /* below 0: not loaded */
    int i4[2];
    float r;                        /* 0C */
    int i10[2];
    PART part;                      /* 18 */
} MODEL;

/* half of highest top plus lowest bottom */
void FUN_0c0300e8(MODEL *o)
{
    PART *p, *q;
    int f;
    float hi = -3.40282347e+38f, lo = 3.40282347e+38f;

    if (o->no < 0) return;
    if (o->part.flag == 0) return;
    q = &o->part;
    do {
        p = q++;
        if (p->y + p->r > hi) hi = p->y + p->r;
        if (p->y - p->r < lo) lo = p->y - p->r;
        q = (PART *)((char *)q + p->size);
        f = q->flag;
    } while (f);
    o->r = (hi + lo) * 0.5f;
}

void TggleObjShadow(MODEL *o)
{
    PART *p;
    PART *q;
    int f;
    int g;

    if (o->no < 0) return;
    if (o->part.flag == 0) return;
    q = &o->part;
    do {
        p = q++;
        while (0) ;
        if ((g = p->flag) & 0xc0) {
            p->flag &= ~0xc0;
        } else {
            if (0U) p->flag |= 0x80;            /* no code: one more use of 0x80 gives the constants Sega's registers */
            p->flag &= ~0xc0;
            p->flag |= 0x80;
        }
        q = (PART *)((char *)q + p->size);
        f = q->flag;
    } while (f);
}
