#include <windows.h>
#include <math.h>
#include <limits.h>

__declspec(dllexport) float SinIntegral(float a, float b, float e)
{
    if (!isfinite(a) || !isfinite(b) || !isfinite(e) || e <= 0)
        return NAN;

    double left = fmin(a, b);
    double end = fmax(a, b);
    if ((end - left) / e > 10000000.0)
        return NAN;

    double sum = 0.0;
    while (left < end) {
        double right = fmin(left + e, end);
        if (right <= left)
            return NAN;
#ifdef SECOND
        double height = (sin(left) + sin(right)) / 2.0;
#else
        double height = sin(left);
#endif
        sum += height * (right - left);
        left = right;
    }
    return (float)(a > b ? -sum : sum);
}

__declspec(dllexport) char *translation(long x)
{
#ifdef SECOND
    const unsigned long base = 3;
#else
    const unsigned long base = 2;
#endif
    char digits[sizeof(long) * CHAR_BIT];
    unsigned long n = x < 0 ? 0UL - (unsigned long)x : (unsigned long)x;
    size_t count = 0;
    do {
        digits[count++] = (char)('0' + n % base);
        n /= base;
    } while (n);

    char *result = HeapAlloc(GetProcessHeap(), 0, count + 2);
    if (!result)
        return NULL;
    size_t pos = 0;
    if (x < 0)
        result[pos++] = '-';
    while (count)
        result[pos++] = digits[--count];
    result[pos] = '\0';
    return result;
}
