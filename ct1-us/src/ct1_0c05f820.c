/* @unit 0C05F820-0C05FA6C -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05F820-0C05FA6C: the picture on the memory card's screen. */

extern unsigned char D_0c2a7490[8][1536];     /* one picture for each card: two cards on each of the four controllers */
extern int D_0c2aa490;
int pdVmsLcdWrite1(unsigned int port, void *data);

#define CARD(port) ((port) / 6 * 2 + (port) % 6 - 1)

void lcdInit(void)
{
    int i, j;

    for (i = 0; i < 8; i++)
        for (j = 0; j < 1536; j++) D_0c2a7490[i][j] = 0;
}

void lcdSync(unsigned int port)
{
    int ret;
    int card = CARD(port);

    ret = pdVmsLcdWrite1(port, D_0c2a7490[card]);
}

void FUN_0c05f890(void)
{
}

void FUN_0c05f894(void)
{
    D_0c2aa490++;
}

void FUN_0c05f89e(void)
{
}

void lcdFillData(unsigned char c, unsigned int port)
{
    int x, y;
    unsigned char *p = D_0c2a7490[CARD(port)];

    for (y = 0; y < 32; y++)
        for (x = 0; x < 48; x++) p[y * 48 + x] = c;
}

void lcdSetData(unsigned char *data, int x, int y, int unused, unsigned int port)
{
    int w, h, i, j, o;
    unsigned char *p = D_0c2a7490[CARD(port)];

    w = (data[0] << 8) + data[1];
    h = (data[2] << 8) + data[3];
    data += 4;
    for (j = y; j < y + h; j++) {
        for (i = x; i < x + w; i++, data++) {
            if (i >= 0 && i < 48 && j >= 0 && j < 32) {
                o = j * 48 + i;
                p[o] = *data;
            }
        }
    }
}

void lcdResetData(unsigned int port, int all)
{
    int i, j;

    switch (all) {
    case 1:
        for (i = 0; i < 4; i++) {
            for (j = 1; j < 3; j++) {
                lcdFillData(128, i * 6 + j);
                lcdSync(i * 6 + j);
                lcdSync(i * 6 + j);
            }
        }
        break;
    default:
        lcdFillData(128, port / 6);
        lcdSync(port);
        lcdSync(port);
        break;
    }
}
