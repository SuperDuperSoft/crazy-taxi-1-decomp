/* @unit 0C039978-0C039994  */
/* Twin of Crazy Taxi 2's 0c031450; the same code with CT1's work area address, names and declarations. */
int syCfgInit(int);
int syCfgExit(void);

int CfgInit(void)
{
    return syCfgInit(0x0C2841F0);
}

int thunk_syCfgExit(void)
{
    return syCfgExit();
}
