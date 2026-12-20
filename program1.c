#include "commands.h"

__declspec(dllimport) float SinIntegral(float a, float b, float e);
__declspec(dllimport) char *translation(long x);

int main(void)
{
    Library lib = {SinIntegral, translation, NULL, 1};
    return run(&lib, NULL);
}
