/* @unit 0C0875F4-0C087608 +abs=__slow_strcmp1=0C087E9C -pic=1 */
/* CT1 US twin of Crazy Taxi 2's 0c09472c. */
extern int _slow_strcmp1(const char *left, const char *right);

int strcmp(const char *left, const char *right)
{
    int result = _slow_strcmp1(left, right);
    return result;
}
