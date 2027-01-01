/* @unit 0C034888-0C034A88 +r01 +abs=_D_0c26f340=0C26F340,_nlObjPutUseViewMatrix=0C078FC0,_nlTriPutSetAttrib=0C079DC0,_nlTriPutSetClipping=0C07A170,_nlTriPutSetPoint=0C07A1C0,_nlTriPutTextureInit=0C079D80 -macsave=1 -extra=a=400 -round=zero */
/* CT1 PutGridPoly, adapted from CT2 US 0C02D188-0C02D388. It draws one square of a grid on the map as a box of four walls, one unit higher and lower than asked. */

extern int D_0c26f340[];
void nlTriPutTextureInit(int *p, int v, int tex);
void nlTriPutSetAttrib(int *p, int, int, int, float, float, float, float, float, float, float, float,
                  int, int, int, int, int, int);
void nlTriPutSetPoint(int *p, int n, float x, float y, float z,
                      float, float, float, float, float);
void nlTriPutSetClipping(int *p, float x, float y, float z, float r);
void nlObjPutUseViewMatrix(int *p);

void PutGridPoly(int gx, int gz, float top, float bottom, float size)
{
    float x0, z0;

    nlTriPutTextureInit(D_0c26f340, -1, 0);
    nlTriPutSetAttrib(D_0c26f340, 1, 0, -1, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                 0, 0, 0, 0, 0, 10);
    D_0c26f340[8] |= 0xC0;

    x0 = (float)gx * size;
    z0 = (float)gz * size;
    top += 1.0f;
    bottom -= 1.0f;
    nlTriPutSetPoint(D_0c26f340, 0, x0, bottom, z0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    nlTriPutSetPoint(D_0c26f340, 1, x0, top, z0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    nlTriPutSetPoint(D_0c26f340, 2, x0 + size, bottom, z0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    nlTriPutSetPoint(D_0c26f340, 3, x0 + size, top, z0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    nlTriPutSetPoint(D_0c26f340, 4, x0 + size, bottom, z0 + size, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    nlTriPutSetPoint(D_0c26f340, 5, x0 + size, top, z0 + size, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    nlTriPutSetPoint(D_0c26f340, 6, x0, bottom, z0 + size, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    nlTriPutSetPoint(D_0c26f340, 7, x0, top, z0 + size, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    nlTriPutSetPoint(D_0c26f340, 8, x0, bottom, z0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    nlTriPutSetPoint(D_0c26f340, 9, x0, top, z0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    size *= 0.5f;
    nlTriPutSetClipping(D_0c26f340, x0 + size, (top + bottom) * 0.5f, z0 + size,
                        size * 1.41f + (top - bottom) * 0.5f);
    nlObjPutUseViewMatrix(D_0c26f340);
}
