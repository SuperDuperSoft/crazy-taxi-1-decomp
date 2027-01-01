/* @unit 0C07A8A0-0C07B5A0 +r28 -align16 -round=zero -extra=a=400 -macsave=1 +bsym=0C2B4AC8 +dsym=0C148800 +abs=_D_0c2b0694=0C2B0694,_D_0c2b06a0=0C2B06A0,_nlCalcPoint4=0C076180,_nlMultiMatrix8=0C076EB0,_nlMultiPushedMatrix=0C076F70,_nlPopMatrix=0C077210,_nlPushMatrix=0C077260,_nl_cull_mode=0C14844C,_nl_list=0C2B615C,_nl_near_clip=0C2B507C,_nl_screen_height=0C148630,_nl_screen_width=0C14862C,_prefetch=0C080DCA */
/* Ninja library lines (nlSingleLine, nlMultiLine): a line is sent as thick quads, split into steps so that it follows the depth. */
typedef int Sint32;
typedef unsigned int Uint32;

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

extern void nlPushMatrix(void *matrix);
extern void nlPopMatrix(Sint32 count);
extern void nlMultiMatrix8(void *matrix);
extern void nlMultiPushedMatrix(void);
extern void nlCalcPoint4(VEC3 *from, VEC4 *to);
extern float _builtin_sqrtf(float);
#define sqrtf _builtin_sqrtf
extern void prefetch(void *address);

typedef struct {
    Sint32 max;
    Sint32 level;
    void *top;
} MATRIXSTACK;

extern MATRIXSTACK D_0c2b06a0[];
extern MATRIXSTACK D_0c2b0694[];
extern float nl_screen_width;
extern float nl_screen_height;
extern Uint32 nl_cull_mode;
extern float nl_near_clip;
extern Uint32 *nl_list;

static Sint32 nlSingleLineSub(VEC3 *a, VEC3 *b, Uint32 color, Sint32 flags);
static Sint32 nlMultiLineSub(Uint32 *list, Sint32 flags);
static Uint32 *nlLineSendHeader(Uint32 address);
static void nlLineClipPoint(VEC4 *a, VEC4 *b, VEC4 *out);
static Sint32 nlLineCalcFogA(VEC4 *p);
static void nlLineCalcFogB(VEC4 *a, VEC4 *b, VEC4 *out, float side);
static void nlLineCalcFogC(VEC4 *a, VEC4 *b, VEC4 *out, float side);
static Sint32 nlLineCalcColor(VEC4 *a, VEC4 *b);
static Sint32 nlLineClipNear(VEC4 *a, VEC4 *b);
static void nlLineSendVertex(Uint32 *sq, VEC3 *v, Uint32 *color);
static void nlLineSendQuadA(Uint32 *sq, VEC3 *a, VEC3 *b, Uint32 *color, float dx, float dy);
static void nlLineSendQuadB(Uint32 *sq, VEC3 *a, VEC3 *b, Uint32 *color, float dx, float dy);
static void nlLineSendQuadC(Uint32 *sq, VEC3 *a, VEC3 *b, Uint32 *color, float dx, float dy);
static void nlLineSendQuadD(Uint32 *sq, VEC3 *a, VEC3 *b, Uint32 *color, float dx, float dy);
static void nlLineSendQuadE(Uint32 *sq, VEC3 *a, Uint32 *color, float d);
static Uint32 *nlLineDrawThick(Uint32 *sq, VEC3 *a, VEC3 *b, Uint32 *color);

/* +dsym keeps these objects in the disc data. The nonzero initializers
   reserve their layout in the compiler's D section and are never linked. */
static float line_div = 64.0f;
static float line_thickness = 1.0f;
static float line_matrix[4][4] = { { 1.0f } };
static Uint32 line_header[8] = { 1 };
static Uint32 line_header_trnsl[8] = { 1 };

static float line_right;
static float line_bottom;
static float line_left;
static float line_top;

Sint32 nlSingleLine(VEC3 *a, VEC3 *b, Uint32 color)
{
    return nlSingleLineSub(a, b, color, 0);
}

Sint32 nlSingleLineUseViewMatrix(VEC3 *a, VEC3 *b, Uint32 color)
{
    return nlSingleLineSub(a, b, color, 2);
}

Sint32 nlSingleLineTrnsl(VEC3 *a, VEC3 *b, Uint32 color)
{
    return nlSingleLineSub(a, b, color, 1);
}

Sint32 nlSingleLineUseViewMatrixTrnsl(VEC3 *a, VEC3 *b, Uint32 color)
{
    return nlSingleLineSub(a, b, color, 3);
}

Sint32 nlMultiLine(Uint32 *list)
{
    return nlMultiLineSub(list, 0);
}

Sint32 nlMultiLineUseViewMatrix(Uint32 *list)
{
    return nlMultiLineSub(list, 2);
}

Sint32 nlMultiLineTrnsl(Uint32 *list)
{
    return nlMultiLineSub(list, 1);
}

Sint32 nlMultiLineUseViewMatrixTrnsl(Uint32 *list)
{
    return nlMultiLineSub(list, 3);
}

void nlLineSetDiv(float div)
{
    line_div = div;
}

void nlLineSetThickness(float thickness)
{
    line_thickness = thickness;
}

void nlLineBlendFunc(Uint32 src, Uint32 dst)
{
    src &= 7;
    dst &= 7;
    line_header_trnsl[2] &= 0x1fffffff;
    line_header_trnsl[2] &= 0xe3ffffff;
    line_header_trnsl[2] |= src << 29;
    line_header_trnsl[2] |= dst << 26;
}

static Sint32 nlSingleLineSub(VEC3 *a, VEC3 *b, Uint32 color, Sint32 flags)
{
    Uint32 *sq;
    Sint32 ret;
    VEC4 from;
    VEC4 to;
    float w;
    register Uint32 *list;

    sq = nlLineSendHeader(flags);
    nlPushMatrix(line_matrix);
    nlMultiMatrix8(D_0c2b06a0[0].top);
    if (flags & 2) nlMultiMatrix8(D_0c2b0694[0].top);
    nlMultiPushedMatrix();
    nlCalcPoint4(a, &from);
    nlCalcPoint4(b, &to);
    nlPopMatrix(1);
    if (!nlLineClipNear(&from, &to)) return 0;
    if ((ret = nlLineCalcColor(&from, &to)) == 0) return 0;
    w = 1.0f / from.z;
    from.x = from.x * w + line_right;
    from.y = from.y * w + line_bottom;
    w = 1.0f / to.z;
    to.x = to.x * w + line_right;
    to.y = to.y * w + line_bottom;
    sq = nlLineDrawThick(sq, (VEC3 *)&from, (VEC3 *)&to, &color);
    if (flags & 1) list = &nl_list[2];
    else list = &nl_list[0];
    *list = (*list & 0xfc000000) | ((Uint32)sq & 0x03ffffff);
    return 1;
}
static Sint32 nlMultiLineSub(Uint32 *list, Sint32 flags)
{
    VEC4 from;
    VEC4 to;
    Uint32 color;
    Uint32 *end;
    Uint32 *sq;
    Sint32 count;
    Uint32 i;
    float w;

    sq = nlLineSendHeader(flags);
    nlPushMatrix(line_matrix);
    nlMultiMatrix8(D_0c2b06a0[0].top);
    if (flags & 2) nlMultiMatrix8(D_0c2b0694[0].top);
    nlMultiPushedMatrix();
    while (*list) {
        count = *list++;
        color = *list++;
        for (i = 0; i < count; i++) {
            nlCalcPoint4((VEC3 *)list, &from);
            nlCalcPoint4((VEC3 *)list + 1, &to);
            if (!nlLineClipNear(&from, &to)) goto next;
            if (!nlLineCalcColor(&from, &to)) goto next;
            w = 1.0f / from.z;
            from.x = from.x * w + line_right;
            from.y = from.y * w + line_bottom;
            w = 1.0f / to.z;
            to.x = to.x * w + line_right;
            to.y = to.y * w + line_bottom;
            sq = nlLineDrawThick(sq, (VEC3 *)&from, (VEC3 *)&to, &color);
next:
            list += 3;
        }
        list += 3;
    }
    nlPopMatrix(1);
    if (flags & 1) end = &nl_list[2];
    else end = &nl_list[0];
    *end = (*end & 0xfc000000) | ((Uint32)sq & 0x03ffffff);
    return 1;
}

static Uint32 *nlLineSendHeader(Uint32 address)
{
    Uint32 *header;
    Uint32 *sq;
    Sint32 i;

    line_right = nl_screen_width * 0.5f;
    line_bottom = nl_screen_height * 0.5f;
    line_left = -1.0f - line_right;
    line_top = -1.0f - line_bottom;
    line_matrix[0][0] = line_right;
    line_matrix[1][1] = -line_bottom;
    if (address & 1) {
        header = line_header_trnsl;
        address = nl_list[2];
    } else {
        header = line_header;
        address = nl_list[0];
    }
    header[0] &= 0xfffcffff;
    header[0] |= nl_cull_mode << 16 | 0x008c0000;
    *(Uint32 *)0xff00003c = *(Uint32 *)0xff000038 = address >> 24;
    sq = (Uint32 *)((address & 0x03ffffff) | 0xe0000000);
    address = (Uint32)sq;
    i = 0;
    do {
        *(Uint32 *)address = *header++;
        address += 4;
        i++;
    } while (i < 8);
    prefetch(sq);
    sq += 8;
    return sq;
}

static void nlLineClipPoint(VEC4 *a, VEC4 *b, VEC4 *out)
{
    float near;
    float t;

    near = nl_near_clip;
    t = a->z;
    t = (near - t) / (b->z - t);
    out->z = near;
    out->x = a->x + (b->x - a->x) * t;
    out->y = a->y + (b->y - a->y) * t;
}

static Sint32 nlLineCalcFogA(VEC4 *p)
{
    register float x;
    register float y;
    float right;
    float top;
    float z;
    float left;
    float bottom;
    Sint32 sides = 0;

    y = p->y;
    z = p->z;
    right = z;
    bottom = z;
    left = z;
    x = p->x;
    top = z;
    right *= line_right;
    bottom *= line_bottom;
    left *= line_left;
    top *= line_top;
    if (x > right) sides = 2;
    else if (x < left) sides = 1;
    if (y > bottom) sides |= 8;
    else if (y < top) sides |= 4;
    return sides;
}

static void nlLineCalcFogB(VEC4 *a, VEC4 *b, VEC4 *out, float side)
{
    VEC3 v;
    float dz;
    float dy;
    register float dx;
    register float z;
    register float y;
    register float x;

    x = a->x;
    y = a->y;
    z = a->z;
    dx = b->x - x;
    dy = b->y - y;
    dz = b->z - z;
    if (dz == 0.0f) {
        v.z = z;
        v.x = side * v.z;
        if (dx == 0.0f) v.y = out->y;
        else v.y = dy * (v.x - x) / dx + y;
    } else {
        v.z = (dz * x - dx * z) / (side * dz - dx);
        v.x = side * v.z;
        v.y = dy * (v.z - z) / dz + y;
    }
    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
}

static void nlLineCalcFogC(VEC4 *a, VEC4 *b, VEC4 *out, float side)
{
    VEC3 v;
    float dz;
    register float dy;
    float dx;
    register float z;
    register float y;
    register float x;

    x = a->x;
    y = a->y;
    z = a->z;
    dx = b->x - x;
    dy = b->y - y;
    dz = b->z - z;
    if (dz == 0.0f) {
        v.z = z;
        v.y = side * v.z;
        if (dy == 0.0f) v.x = out->x;
        else v.x = dx * (v.y - y) / dy + x;
    } else {
        v.z = (dz * y - dy * z) / (side * dz - dy);
        v.y = side * v.z;
        v.x = dx * (v.z - z) / dz + x;
    }
    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
}

static Sint32 nlLineCalcColor(VEC4 *a, VEC4 *b)
{
    Sint32 sa;
    Sint32 sides;
    VEC4 *out;

    while (1) {
        sa = nlLineCalcFogA(a);
        sides = nlLineCalcFogA(b);
        if (sa & sides) return 0;
        if (sa == 0 && sides == 0) break;
        if (sa) sides = sa;
        if (sa == 0) out = b;
        else out = a;
        if (sides & 1) nlLineCalcFogB(a, b, out, line_left);
        else if (sides & 2) nlLineCalcFogB(a, b, out, line_right);
        else if (sides & 4) nlLineCalcFogC(a, b, out, line_top);
        else if (sides & 8) nlLineCalcFogC(a, b, out, line_bottom);
        else if (sides == sa) ;
    }
    return 1;
}

static Sint32 nlLineClipNear(VEC4 *a, VEC4 *b)
{
    if (a->z < nl_near_clip) {
        if (b->z < nl_near_clip) return 0;
        nlLineClipPoint(a, b, a);
    } else if (b->z < nl_near_clip) {
        nlLineClipPoint(a, b, b);
    }
    return 1;
}

static void nlLineSendVertex(Uint32 *sq, VEC3 *v, Uint32 *color)
{
    Uint32 *from;
    Uint32 c;
    Sint32 i;

    from = (Uint32 *)v;
    c = *color;
    for (i = 0; i < 4; i++) {
        if (i == 3) *sq++ = 0xf0000000;
        else *sq++ = 0xe0000000;
        *sq++ = *from++;
        *sq++ = *from++;
        *sq++ = *from++;
        *sq++ = c;
        *sq++ = 0;
        *sq++ = c;
        *sq = 0;
        prefetch(sq);
        sq++;
    }
}

static void nlLineSendQuadA(Uint32 *sq, VEC3 *a, VEC3 *b, Uint32 *color, float dx, float dy)
{
    VEC3 v[4];

    v[0].x = a->x + dy + dx;
    v[0].y = a->y - dx + dy;
    v[0].z = a->z;
    v[1].x = a->x - dy + dx;
    v[1].y = a->y + dx + dy;
    v[1].z = a->z;
    v[2].x = b->x + dy - dx;
    v[2].y = b->y - dx - dy;
    v[2].z = b->z;
    v[3].x = b->x - dy - dx;
    v[3].y = b->y + dx - dy;
    v[3].z = b->z;
    nlLineSendVertex(sq, v, color);
}

static void nlLineSendQuadB(Uint32 *sq, VEC3 *a, VEC3 *b, Uint32 *color, float dx, float dy)
{
    VEC3 v[4];

    v[0].x = a->x + dy + dx;
    v[0].y = a->y - dx + dy;
    v[0].z = a->z;
    v[1].x = a->x - dy + dx;
    v[1].y = a->y + dx + dy;
    v[1].z = a->z;
    v[2].x = b->x + dy;
    v[2].y = b->y - dx;
    v[2].z = b->z;
    v[3].x = b->x - dy;
    v[3].y = b->y + dx;
    v[3].z = b->z;
    nlLineSendVertex(sq, v, color);
}

static void nlLineSendQuadC(Uint32 *sq, VEC3 *a, VEC3 *b, Uint32 *color, float dx, float dy)
{
    VEC3 v[4];

    v[0].x = a->x + dy;
    v[0].y = a->y - dx;
    v[0].z = a->z;
    v[1].x = a->x - dy;
    v[1].y = a->y + dx;
    v[1].z = a->z;
    v[2].x = b->x + dy;
    v[2].y = b->y - dx;
    v[2].z = b->z;
    v[3].x = b->x - dy;
    v[3].y = b->y + dx;
    v[3].z = b->z;
    nlLineSendVertex(sq, v, color);
}

static void nlLineSendQuadD(Uint32 *sq, VEC3 *a, VEC3 *b, Uint32 *color, float dx, float dy)
{
    VEC3 v[4];

    v[0].x = a->x + dy;
    v[0].y = a->y - dx;
    v[0].z = a->z;
    v[1].x = a->x - dy;
    v[1].y = a->y + dx;
    v[1].z = a->z;
    v[2].x = b->x + dy - dx;
    v[2].y = b->y - dx - dy;
    v[2].z = b->z;
    v[3].x = b->x - dy - dx;
    v[3].y = b->y + dx - dy;
    v[3].z = b->z;
    nlLineSendVertex(sq, v, color);
}

static void nlLineSendQuadE(Uint32 *sq, VEC3 *a, Uint32 *color, float d)
{
    VEC3 v[4];

    v[0].x = a->x - d;
    v[0].y = a->y - d;
    v[0].z = a->z;
    v[1].x = a->x + d;
    v[1].y = a->y - d;
    v[1].z = a->z;
    v[2].x = a->x - d;
    v[2].y = a->y + d;
    v[2].z = a->z;
    v[3].x = a->x + d;
    v[3].y = a->y + d;
    v[3].z = a->z;
    nlLineSendVertex(sq, v, color);
}

static Uint32 *nlLineDrawThick(Uint32 *sq, VEC3 *a, VEC3 *b, Uint32 *color)
{
    Sint32 n;
    Sint32 nx;
    float oy;
    Sint32 i;
    float scale;
    Sint32 ny;
    float dx;
    float ox;
    float dy;
    float length;
    float half;
    static VEC3 line_step;
    static VEC3 line_from;
    static VEC3 line_to;

    dx = a->x - b->x;
    dy = a->y - b->y;
    length = dx * dx + dy * dy;
    half = line_thickness * 0.5f;
    if (length == 0.0f) {
        if (a->z <= b->z) nlLineSendQuadE(sq, a, color, half);
        else nlLineSendQuadE(sq, b, color, half);
        sq += 32;
        return sq;
    } else {
        length = 1.0f / sqrtf(length) * half;
        ox = dx * length;
        oy = dy * length;
    }
    scale = 1.0f / line_div;
    nx = (Sint32)(dx * scale);
    ny = (Sint32)(dy * scale);
    if (nx < 0) nx = -nx;
    if (ny < 0) ny = -ny;
    n = nx < ny ? nx : ny;
    a->z = 1.0f / a->z;
    b->z = 1.0f / b->z;
    if (n > 1) {
        scale = 1.0f / (float)n;
        line_step.x = dx * scale;
        line_step.y = dy * scale;
        line_step.z = (a->z - b->z) * scale;
        line_from.x = b->x;
        line_to.x = line_from.x + line_step.x;
        line_from.y = b->y;
        line_to.y = line_from.y + line_step.y;
        line_from.z = b->z;
        line_to.z = line_from.z + line_step.z;
        nlLineSendQuadD(sq, &line_to, &line_from, color, ox, oy);
        sq += 32;
        for (i = 1; i < n - 1; i++) {
            line_from.x += line_step.x;
            line_to.x += line_step.x;
            line_from.y += line_step.y;
            line_to.y += line_step.y;
            line_from.z += line_step.z;
            line_to.z += line_step.z;
            nlLineSendQuadC(sq, &line_to, &line_from, color, ox, oy);
            sq += 32;
        }
        line_from.x += line_step.x;
        line_to.x += line_step.x;
        line_from.y += line_step.y;
        line_to.y += line_step.y;
        line_from.z += line_step.z;
        line_to.z += line_step.z;
        nlLineSendQuadB(sq, &line_to, &line_from, color, ox, oy);
        sq += 32;
    } else {
        nlLineSendQuadA(sq, a, b, color, ox, oy);
        sq += 32;
    }
    return sq;
}
