// Unit 0x7F04F9F8-0x7F0511F0 (was game/Unk7F04F9F8.cpp): the GameCube HAL
// effects shader, its material and its mesh (include/game/AFXShaderHAL.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRenderInterface.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "game/AFXShaderHAL.h"
#include "toshi/TRenderPacket.h"
#include "game/TUnk7F050818.h"
#include "game/TUnk7F050A5C.h"
#include "game/TUnk7F0508F4.h"
#include "game/TUnk7F050A70.h"
#include "toshi/TTexture.h"
#include "game/AFXMaterial.h"
#include "game/AFXMesh.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AApplication.h"

extern TMatrix44 s_aUnk800EF800;
extern TUnk30 s_aUnk800EF8D0[0x500];
extern TUnk30 s_aUnk800FE8D0[0x500];

extern TINT lbl_80195820 __asm__("lbl_80195820");
extern TUINT8 lbl_80195858[] __asm__("lbl_80195858");
extern TFLOAT lbl_80195824 __asm__("lbl_80195824");

static struct SUnk800EF800Init {
    SUnk800EF800Init()
    {
        s_aUnk800EF800 = TMatrix44::IDENTITY;
    }
} s_Unk800EF800Init;

TDEFINE_CLASS(AFXShaderHAL, AFXShader, 0x10000, 16);
TDEFINE_CLASS(AFXMaterialHAL, AFXMaterial, 0x10000, 4);
TDEFINE_CLASS(AFXMeshHAL, AFXMesh, 0x10000, 4);

AFXShaderHAL::AFXShaderHAL()
{
}

AFXShaderHAL::~AFXShaderHAL()
{
}

TBOOL AFXShaderHAL::Create()
{
    m_oUnk34.Create(this, -0x172);
    m_oUnk48.Create(this, 0x5DC);
    m_oUnk5C.Create(this, 0x898);
    m_iUnk70 = 0;
    Validate();
    TShader::Create();
    m_pUnk74 = CreateMaterial("no_mat");
    m_pUnk74->Create(AFXMaterial::BLENDMODE_DEFAULT);
    return TTRUE;
}

void AFXShaderHAL::OnDestroy()
{
    TShader::OnDestroy();
}

AFXMesh *AFXShaderHAL::CreateMesh(const TCHAR *a_szName)
{
    AFXMeshHAL *pMesh = new AFXMeshHAL();
    pMesh->m_pOwnerShader = this;
    return pMesh;
}

AFXMaterial *AFXShaderHAL::CreateMaterial(const TCHAR *a_szName)
{
    AFXMaterialHAL *pMaterial = new AFXMaterialHAL();
    pMaterial->m_pShader = this;
    return pMaterial;
}

void AFXShaderHAL::Flush()
{
    TRenderInterface::ms_pSingleton->GetCurrentContext();
    Unk8003E07C(1, 3, 1);
    Unk8003DFD0(1, 4, 5, 0xF);
    Unk8003A67C();
    Unk80039F8C();
    m_oUnk34.Render();
    m_oUnk48.Render();
    Unk8003E0B0(1);
}

void AFXShaderHAL::StartFlush()
{
    Unk8003E024(1);
    Unk8003E1E4(1, 0);
    Unk8003DA04(6, 0x80, 1, 0, 0);
    Unk8003E07C(1, 3, 1);
    Unk8003DFD0(1, 4, 5, 0xF);
    Unk8003DAD4(0, 0, 0, 4);
    Unk8003DAD4(1, 1, 1, 4);
    Unk8003DAD4(2, 2, 2, 4);
    if (lbl_80195820) {
        TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
        TFLOAT fOne = 1.0f;
        TVector4 oFogColour = pContext->m_FogColor;
        TFLOAT fStart = pContext->m_fFogDistanceStart;
        TFLOAT fEnd = pContext->m_fFogDistanceEnd;
        TFLOAT fFar = TUnk7F055728::ms_pSingleton->m_fUnk14;
        GXColor oColour = { (TUINT8)(oFogColour.x * 255.0f), (TUINT8)(oFogColour.y * 255.0f),
                            (TUINT8)(oFogColour.z * 255.0f), 0xFF };
        Unk8003DC98(2, fStart, fEnd, fOne, fFar, oColour);
        Unk8003DEAC(0, 0, 0);
    }
}

void AFXShaderHAL::EndFlush()
{
    GXColor oColour = { 0, 0, 0, 0 };
    Unk8003DC98(0, 0.0f, 1.0f, 0.1f, 1.0f, oColour);
    Unk8003E024(1);
    Unk8003E07C(1, 3, 1);
    Unk8003E0B0(1);
}

AFXMaterialHAL::AFXMaterialHAL()
    : m_pUnk54(TNULL)
{
    m_iUnk94 = 0;
    m_fUnk98 = 0.0f;
    for (TINT i = 0; i < 5; i++) {
        m_aUnk58[i].Set(0.0f, 0.0f);
        m_aUnk80[i] = 0;
    }
}

TBOOL AFXMaterialHAL::Create(AFXMaterial::BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode);
    SetBlendMode(a_eBlendMode);
    return TMaterial::Create();
}

void AFXMaterialHAL::OnDestroy()
{
    Unk7F050114(TNULL, 0);
    TMaterial::OnDestroy();
}

void AFXMaterialHAL::Unk7F050114(void *a_pUnk, TINT /*a_iUnk*/)
{
    if (a_pUnk != m_pUnk54) {
        if (m_pUnk54 != TNULL) {
            ((TOrderTable *)m_pUnk54)->DeregisterMaterial(m_pRegMaterial);
        }
        if (a_pUnk != TNULL) {
            ((TOrderTable *)a_pUnk)->RegisterMaterial(this);
        }
        m_pUnk54 = a_pUnk;
    }
}

// Puts the material in the shader's order table for its blend mode.
void AFXMaterialHAL::SetBlendMode(AFXMaterial::BLENDMODE a_eBlendMode)
{
    switch (a_eBlendMode) {
    case 0:
        Unk7F050114(&static_cast<AFXShaderHAL *>(AFXShader::GetSingleton())->m_oUnk34, 0);
        break;
    case 1:
        Unk7F050114(&static_cast<AFXShaderHAL *>(AFXShader::GetSingleton())->m_oUnk48, 0);
        break;
    case 2:
        Unk7F050114(&static_cast<AFXShaderHAL *>(AFXShader::GetSingleton())->m_oUnk5C, 0);
        break;
    case 3:
        Unk7F050114(&static_cast<AFXShaderHAL *>(AFXShader::GetSingleton())->m_oUnk48, 0);
        break;
    case 4:
        Unk7F050114(&static_cast<AFXShaderHAL *>(AFXShader::GetSingleton())->m_oUnk48, 0);
        break;
    case 5:
        Unk7F050114(&static_cast<AFXShaderHAL *>(AFXShader::GetSingleton())->m_oUnk48, 0);
        break;
    }
    AFXMaterial::SetBlendMode(a_eBlendMode);
}

void AFXMaterialHAL::Unk7F050240(TINT a_iUnk)
{
    m_iUnk94 = a_iUnk;
}

void AFXMaterialHAL::Unk7F050248(TINT a_iIndex, TFLOAT a_fUnk0, TFLOAT a_fUnk1)
{
    m_aUnk58[a_iIndex].x = a_fUnk0;
    m_aUnk58[a_iIndex].y = a_fUnk1;
}

void AFXMaterialHAL::Unk7F050260(TINT a_iIndex, TINT a_iUnk)
{
    m_aUnk80[a_iIndex] = a_iUnk;
}

void AFXMaterialHAL::PreRender()
{
    // Not decompiled yet: the original is 0x59C bytes.
}

void AFXMaterialHAL::PostRender()
{
}

AFXMeshHAL::AFXMeshHAL()
{
    m_pUnk20 = TNULL;
}

void Unk7F050810(TUnk7F050818 *p)
{
    TINT i = 0;
    TINT j = 0;
    if (p->m_aUnkC[0] != 0xFF) {
        do {
            TUINT8 b = p->m_aUnkC[i];
            i++;
            Unk8003E4B8(&s_aUnk800EF8D0[b], j);
            Unk8003E508(&s_aUnk800FE8D0[b], j);
            j += 3;
            if (i > 9) break;
        } while (p->m_aUnkC[i] != 0xFF);
    }
    Unk8003E2D0(p->m_iUnk0, p->m_iUnk4);
}

TBOOL AFXMeshHAL::Render()
{
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    TRenderContext *pContext = pRenderer->GetCurrentContext();
    if (!(lbl_80195824 < pContext->m_fUnk3B0))
        return TTRUE;

    TRegMaterial *pReg = (TRegMaterial *)m_pMaterial->m_pRegMaterial;
    TRenderPacket *pPacket = pReg->AddRenderPacket(this);
    pPacket->SetModelViewMatrix(pContext->m_oModelViewMatrix);
    pPacket->m_uiUnk50 = (TUINT32)pContext->m_pCurrentSkeletonInstance;
    pPacket->m_oUnk58 = pContext->m_AmbientColor.AsVector3();
    pPacket->m_oUnk64 = pRenderer->m_LightColour.AsBasisVector3(BASISVECTOR_RIGHT);
    pPacket->m_oUnk70 = pRenderer->m_LightDirection.AsBasisVector3(BASISVECTOR_RIGHT);
    pPacket->m_auiUnk7C = (TUINT8)(pContext->m_fUnk3B0 * 255.0f);
    s_aUnk800EF800 = pContext->m_oWorldViewMatrix;
    return TTRUE;
}

void AFXShaderHAL::Render(void *a_pRenderPacket)
{
    // Not decompiled yet: the original is 0x464 bytes.
}

TBOOL AFXMeshHAL::Unk7F050EBC(void *a_pUnk)
{
    Validate();
    m_pUnk20 = a_pUnk;
    TINT i = 0;
    TINT count = ((TUnk7F050A5C *)m_pUnk20)->m_iCount;
    if (i < count) {
        do {
            TUnk7F050A5C *pData = (TUnk7F050A5C *)m_pUnk20;
            TUnk7F050818 *pNode = &pData->m_pNodes[i];
            Unk80015714((void *)pNode->m_iUnk0, (unsigned int)pNode->m_iUnk4);
            i++;
        } while (i < ((TUnk7F050A5C *)m_pUnk20)->m_iCount);
    }
    m_State |= 1;
    return TTRUE;
}

void AFXMeshHAL::OnDestroy()
{
    AFXMesh::OnDestroy();
}

