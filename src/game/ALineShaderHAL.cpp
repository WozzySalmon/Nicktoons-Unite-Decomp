// Unit 0x7F04CB98-0x7F04D188: the GameCube line shader, its material and
// mesh (include/game/ALineShaderHAL.h).

#include <new>
// The original's .rodata has "" and "[ERROR] %s is to long..." after
// "bad_alloc" (the "" hides in the padding), from this header's SetName.
#include "toshi/TRenderName.h"
#include "toshi/TRenderInterface.h"
#include "dolphin/gx.h"
#include "game/ALineShaderHAL.h"

TDEFINE_CLASS(ALineShaderHAL, ALineShader, 0x10000, 4);
TDEFINE_CLASS(ALineMaterialHAL, ALineMaterial, 0x10000, 4);
TDEFINE_CLASS(ALineMeshHAL, ALineMesh, 0x10000, 4);

ALineShaderHAL::ALineShaderHAL() {}

TBOOL ALineShaderHAL::Create()
{
    if (ALineShader::Create() == TFALSE)
        return TFALSE;
    return TTRUE;
}

void ALineShaderHAL::OnDestroy()
{
    TShader::OnDestroy();
}

TMaterial *ALineShaderHAL::CreateMaterial(const TCHAR *a_szName)
{
    return TNULL;
}

void ALineShaderHAL::Render(void *a_pRenderPacket)
{
}

TMesh *ALineShaderHAL::CreateMesh(const TCHAR *a_szName)
{
    return TNULL;
}

// MakeGXMatrix copies the renderer's 3x4 model-view matrix, negating part of
// it. The rest sets up GX's fixed-function pipeline for one coloured line
// and writes its two vertices straight into the FIFO.
void ALineShaderHAL::AddLineDirect(const TVector3 &a_rcStart, const TVector3 &a_rcEnd, TUINT32 a_uiStartColour,
                                   TUINT32 a_uiEndColour)
{
    TGXMatrix oModelView;

    MakeGXMatrix(&oModelView, &TRenderInterface::GetSingleton()->GetCurrentContext()->m_oModelViewMatrix);
    GXLoadPosMtxImm(&oModelView, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOp(0, 4);
    GXSetChanCtrl(0, 0, 1, 1, 0, 0, 2);
    GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);
    GXSetCullMode(0);
    GXBegin(0xB0, 0, 2);

    TFLOAT fX = a_rcStart.x, fY = a_rcStart.y, fZ = a_rcStart.z;
    GXWGFifo[0].m_fValue = fX;
    GXWGFifo[0].m_fValue = fY;
    GXWGFifo[0].m_fValue = fZ;
    GXWGFifo[0].m_uiValue = a_uiStartColour;
    fX = a_rcEnd.x;
    fY = a_rcEnd.y;
    fZ = a_rcEnd.z;
    GXWGFifo[0].m_fValue = fX;
    GXWGFifo[0].m_fValue = fY;
    GXWGFifo[0].m_fValue = fZ;
    GXWGFifo[0].m_uiValue = a_uiEndColour;
}
