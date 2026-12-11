#ifndef TOSHI_TGUICOMPONENTFUNCTIONS_H
#define TOSHI_TGUICOMPONENTFUNCTIONS_H

#include "toshi/TGUIComponent.h"
#include "toshi/TGUIFunction.h"
#include "toshi/TGUIRectangle.h"
#include "toshi/TMath.h"

// The alpha (0-255) of a component's alpha function at a_fTime.
inline TINT TGUIComponent::ComputeAlphaFunction(TFLOAT a_fTime) const
{
    TINT iAlpha = TUINT8(TINT(m_apFunctions[Function_Alpha]->Compute(a_fTime) * 255.0f));
    TMath::Clip(iAlpha, 0, 255);
    return iAlpha;
}

// The offset of a component's size function at a_fTime: it grows the
// component by the size, centred.
inline void TGUIComponent::ComputeSizeFunction(TFLOAT a_fTime, TGUIRectangle &a_rOffset) const
{
    TINT iSize = TINT(m_apFunctions[Function_Size]->Compute(a_fTime));
    a_rOffset.m_iX = -iSize / 2;
    a_rOffset.m_iY = -iSize / 2;
    a_rOffset.m_iWidth = iSize;
    a_rOffset.m_iHeight = iSize;
}

#endif
