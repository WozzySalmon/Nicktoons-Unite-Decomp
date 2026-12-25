// Unit 0x7F2AE894-0x7F2AE940: T2GUIRenderer (include/game/T2GUIRenderer.h),
// the abstract base of the GUI renderer.

#include <new>
#include "game/T2GUIRenderer.h"
#include "toshi/TMemory.h"

T2GUIRenderer::T2GUIRenderer()
{
}

T2GUIRenderer::~T2GUIRenderer()
{
}

void T2GUIRenderer::SetTransform(const T2GUITransform &a_rTransform)
{
    m_oTransform = a_rTransform;
}

void T2GUIRenderer::SetColour(TINT a_iColour)
{
    m_iColour = a_iColour;
}
