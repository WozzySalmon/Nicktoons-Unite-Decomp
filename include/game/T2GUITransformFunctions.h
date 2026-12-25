#ifndef GAME_T2GUITRANSFORMFUNCTIONS_H
#define GAME_T2GUITRANSFORMFUNCTIONS_H

#include "toshi/Defines.h"
class TVector4;

// T2GUITransform's constructor and PreMultiply (toshi/T2GUITransform.cpp)
// that take their object as a plain float array; to be replaced by
// T2GUITransform locals.
void T2GUITransform_Construct(TVector4 *a_pOut) __asm__("__14T2GUITransform");
void T2GUITransform_PreMultiply(void *a_pOut, const TFLOAT *a_pValues) __asm__("PreMultiply__14T2GUITransformRC14T2GUITransform");

#endif
