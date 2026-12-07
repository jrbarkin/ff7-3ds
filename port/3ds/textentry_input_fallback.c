/* Weak stand-in until the input area's contract (input_native.h) is merged: its strong definition wins at
 * link. The lead deletes this file at integration. */
#if __has_include("input_native.h")
#include "input_native.h"
#else
void plat_input_suppress_until_release(void);
#endif

__attribute__((weak)) void plat_input_suppress_until_release(void) {}
