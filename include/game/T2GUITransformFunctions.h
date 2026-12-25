#ifndef GAME_T2GUITRANSFORMFUNCTIONS_H
#define GAME_T2GUITRANSFORMFUNCTIONS_H

#include "toshi/Defines.h"
class TVector4;

// T2GUITransform's constructor and PreMultiply (toshi/T2GUITransform.cpp)
// that take their object as a plain float array; to be replaced by
// T2GUITransform locals.
void T2GUITransform_Construct(TVector4 *a_pOut) __asm__("__14T2GUITransform");

#endif
