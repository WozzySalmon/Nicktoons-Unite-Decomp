// Unit 0x7F04BF88-0x7F04C7F8 (was game/ASpriteShaderHAL.cpp): the GameCube sprite
// shader, its material and its mesh (include/game/ASpriteShaderHAL.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc" (TRenderName.h's "" and its message, then the two HAL names),
// so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/ASpriteShaderHAL.h"

TDEFINE_CLASS(ASpriteShaderHAL, ASpriteShader, 0x10000, 16);
TDEFINE_CLASS(ASpriteMaterialHAL, ASpriteMaterial, 0x10000, 4);
TDEFINE_CLASS(ASpriteMeshHAL, ASpriteMesh, 0x10000, 4);

ASpriteShaderHAL::ASpriteShaderHAL() {}

ASpriteShaderHAL::~ASpriteShaderHAL() {}

TBOOL ASpriteShaderHAL::Create()
{
    TBOOL bCreated = ASpriteShader::Create();
    if (bCreated) {
        m_pLineMaterial = (ASpriteMaterial *)CreateMaterial("LineMat");
        m_pFillMaterial = (ASpriteMaterial *)CreateMaterial("FillMat");

        m_pLineMaterial->Create();
        m_pFillMaterial->Create();
        m_pLineMaterial->SetPrimitiveType(1);
        m_pLineMaterial->SetBlendMode(ASpriteMaterial::BLENDMODE_TRANSLUCENT);
        m_pFillMaterial->SetBlendMode(ASpriteMaterial::BLENDMODE_TRANSLUCENT);
    }
    return bCreated;
}

void ASpriteShaderHAL::OnDestroy()
{
    ASpriteShader::OnDestroy();
}

TBOOL ASpriteShaderHAL::Validate()
{
    if (IsValidated())
        return TTRUE;
    return TShader::Validate();
}

void ASpriteShaderHAL::Invalidate()
{
    if (IsValidated())
        TShader::Invalidate();
}

ASpriteMesh *ASpriteShaderHAL::CreateMesh(TINT a_iUnk)
{
    Validate();
    ASpriteMeshHAL *pMesh = new ASpriteMeshHAL();
    pMesh->m_pOwnerShader = this;
    return pMesh;
}

ASpriteMesh *ASpriteShaderHAL::CreateMeshPool(TINT a_iNumMeshes, TUINT32 *a_puiStride)
{
    ASpriteMeshHAL *pMeshes = (ASpriteMeshHAL *)TMalloc(sizeof(ASpriteMeshHAL) * a_iNumMeshes);

    for (TINT i = 0; i < a_iNumMeshes; i++) {
        ASpriteMeshHAL *pMesh = new (&pMeshes[i]) ASpriteMeshHAL();
        pMesh->m_pOwnerShader = this;
    }

    *a_puiStride = sizeof(ASpriteMeshHAL);
    return pMeshes;
}

TMaterial *ASpriteShaderHAL::CreateMaterial(const TCHAR *a_szName)
{
    Validate();
    ASpriteMaterialHAL *pMaterial = new ASpriteMaterialHAL();
    pMaterial->m_pShader = this;
    pMaterial->SetFlags(1, TTRUE);
    return pMaterial;
}

void ASpriteShaderHAL::Unk7F04C430(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F04C434(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F04C438(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F04C43C(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F04C440(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F04C444(TINT a_iUnk, TINT a_iUnk2) {}
void ASpriteShaderHAL::Unk7F04C448(TINT a_iUnk, TINT a_iUnk2) {}
void ASpriteShaderHAL::Unk7F04C44C(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F04C450(TINT a_iUnk) {}

void ASpriteShaderHAL::SetMaterial(ASpriteMaterial *a_pMaterial)
{
    ASpriteShader::SetMaterial(a_pMaterial);
}

void ASpriteShaderHAL::SetColour(const void *a_pColour)
{
    const TUINT8 *p = (const TUINT8 *)a_pColour;
    m_uiColour = (p[1] << 24) | (p[2] << 16) | (p[3] << 8) | p[0];
}

void ASpriteShaderHAL::Unk7F04BD98(TINT a_iUnk)
{
    ASpriteShader::Unk7F04BD98(a_iUnk);
}

void ASpriteShaderHAL::Unk7F04C4C4() {}
void ASpriteShaderHAL::Unk7F04C4C8(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F04C4CC() {}
void ASpriteShaderHAL::Unk7F04C4D0() {}

void ASpriteShaderHAL::BeginMeshGeneration()
{
    ASpriteShader::BeginMeshGeneration();
}

void ASpriteShaderHAL::EndMeshGeneration()
{
    ASpriteShader::EndMeshGeneration();
}

void ASpriteShaderHAL::Render(void *a_pRenderPacket) {}
void ASpriteShaderHAL::Flush() {}

ASpriteMaterialHAL::ASpriteMaterialHAL()
{
    for (TUINT32 i = 0; i < 1; i++)
        m_auiUnk48[i] = 0;
}

ASpriteMaterialHAL::~ASpriteMaterialHAL() {}

void ASpriteMaterialHAL::PreRender() {}
void ASpriteMaterialHAL::PostRender() {}

ASpriteMeshHAL::ASpriteMeshHAL() {}

ASpriteMeshHAL::~ASpriteMeshHAL() {}

TBOOL ASpriteMeshHAL::Create(TUINT32 a_uiFlags, TUINT16 a_uiMaxVertices, TUINT16 a_uiMaxIndices)
{
    m_uiFlags = a_uiFlags;
    m_State |= State_Created;
    return TTRUE;
}

TBOOL ASpriteMeshHAL::Render()
{
    return TTRUE;
}
