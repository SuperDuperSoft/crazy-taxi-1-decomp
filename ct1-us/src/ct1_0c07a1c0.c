/* @unit 0C07A1C0-0C07A210 -align16 -round=zero -macsave=1 */
/* Crazy Taxi 1 US 0C07A1C0-0C07A210: one corner of a triangle that is drawn by hand. The first and the last word get bit 0 set. */

typedef struct { float x, y, z, u, v, base, ofs, w; } POINT;
typedef struct { char head[112]; POINT p[1]; } TRI;

void nlTriPutSetPoint(TRI *t, int i, float x, float y, float z, float u, float v, float base, float ofs, float w)
{
    int one = 1;
    POINT *p, *q;

    q = t->p;
    p = (POINT *)(i * 32);
    p = (POINT *)((int)p + (int)q);
    *(int *)&p->x = *(int *)&x | one;
    p->y = y;
    p->z = z;
    p->u = u;
    p->v = v;
    p->base = base;
    p->ofs = ofs;
    *(int *)&p->w = *(int *)&w | one;
}
