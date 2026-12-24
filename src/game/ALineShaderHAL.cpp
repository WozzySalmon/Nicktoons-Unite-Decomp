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
    Unk8003E4B8(&oModelView, 0);
    Unk8003972C();
    Unk80038EA4(9, 1);
    Unk80038EA4(0xB, 1);
    Unk80039764(0, 9, 1, 4, 0);
    Unk80039764(0, 0xB, 1, 5, 0);
    Unk8003BE80(1);
    Unk8003A21C(0);
    Unk8003DAD4(0, 0xFF, 0xFF, 4);
    Unk8003D640(0, 4);
    Unk8003BEBC(0, 0, 1, 1, 0, 0, 2);
    Unk8003BEBC(2, 0, 1, 1, 0, 0, 2);
    Unk8003AD0C(0);
    Unk8003AAEC(0xB0, 0, 2);

    GXFIFO *pFIFO = (GXFIFO *)0xCC000000;
    TFLOAT fX = a_rcStart.x, fY = a_rcStart.y, fZ = a_rcStart.z;
    pFIFO->m_oData.m_fValue = fX;
    pFIFO->m_oData.m_fValue = fY;
    pFIFO->m_oData.m_fValue = fZ;
    pFIFO->m_oData.m_uiValue = a_uiStartColour;
    fX = a_rcEnd.x;
    fY = a_rcEnd.y;
    fZ = a_rcEnd.z;
    pFIFO->m_oData.m_fValue = fX;
    pFIFO->m_oData.m_fValue = fY;
    pFIFO->m_oData.m_fValue = fZ;
    pFIFO->m_oData.m_uiValue = a_uiEndColour;
}
