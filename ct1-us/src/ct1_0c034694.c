/* @unit 0C034694-0C034888 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C034694-0C034888: draw one polygon of the collision map and its normal */

typedef struct { float x, y, z; } VEC;
typedef struct { VEC n; float d; float r; VEC p[4]; int kind; int nvert; } POLY;
typedef struct { int i0; float r, g, b; int i10[3]; } KIND;

extern int D_0c26ef60[];
extern KIND D_0c08ecc0[];           /* colour of each kind */
extern int D_0c0ec700[];            /* order of the corners */
extern VEC D_0c095b68;
void nlTriPutTextureInit(int *p, int v, int tex);
void nlTriPutSetAttrib(int *p, int, int, int, float, float, float, float, float, float, float, float,
                  int, int, int, int, int, int);
void nlTriPutSetPoint(int *p, int n, float x, float y, float z,
                      float, float, float, float, float);
void nlTriPutSetClipping(int *p, float x, float y, float z, float r);
void nlObjPutUseViewMatrix(int *p);
void nlScaleVector(VEC *out, VEC *in, float s);
void nlAddVector(VEC *a, VEC *b);
void nlAddVector3op(VEC *out, VEC *a, VEC *b);
void nlSingleLineUseViewMatrix(VEC *a, VEC *b, unsigned int color);

void PutCollisionPoly(POLY *poly)
{
    VEC v, cent, off;
    unsigned int color;
    int i;

    nlTriPutTextureInit(D_0c26ef60, -1, 0);
    nlTriPutSetAttrib(D_0c26ef60, 2, 0, -1, 0.5f, 0.5f,
                 D_0c08ecc0[poly->kind].r, D_0c08ecc0[poly->kind].g, D_0c08ecc0[poly->kind].b, 0.0f, 0.0f, 0.0f,
                 0, 0, 0, 0, 0, poly->nvert);
    D_0c26ef60[8] |= 0xC0;
    color = 0xFF000000;
    color |= (unsigned char)(int)(D_0c08ecc0[poly->kind].r * 255.0f) << 16;
    color |= (unsigned char)(int)(D_0c08ecc0[poly->kind].g * 255.0f) << 8;
    color |= (unsigned char)(int)(D_0c08ecc0[poly->kind].b * 255.0f);
    nlScaleVector(&off, &poly->n, 0.01f);
    cent = D_0c095b68;
    for (i = 0; i < poly->nvert; i++) {
        nlAddVector3op(&v, &off, &poly->p[D_0c0ec700[i]]);
        nlAddVector(&cent, &v);
        nlTriPutSetPoint(D_0c26ef60, i, v.x, v.y, v.z, poly->n.x, poly->n.y, poly->n.z, 0.0f, 0.0f);
    }
    nlTriPutSetClipping(D_0c26ef60, poly->p[0].x, poly->p[0].y, poly->p[0].z, poly->r);
    nlObjPutUseViewMatrix(D_0c26ef60);
    nlScaleVector(&cent, &cent, 1.0f / poly->nvert);
    nlScaleVector(&v, &poly->n, poly->r * 0.1f);
    nlAddVector(&v, &cent);
    nlSingleLineUseViewMatrix(&v, &cent, color);
}
