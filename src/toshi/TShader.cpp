// Unit 0x7F2A692C-0x7F2A6EC8 (was game/Unk7F2A692C.cpp): one source file
// with TShader, TMaterial and TMesh (include/toshi/TShader.h, TMaterial.h,
// TMesh.h), as in OpenBarnyard. TMaterial's PreRender/PostRender and all of
// TMesh's virtual functions are inline: they come after the static
// initialiser.

#include <new>
#include "toshi/TShader.h"
#include "toshi/TMaterial.h"
#include "toshi/TMesh.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

TDEFINE_CLASS_NORUNTIME(TShader, TObject, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(TMaterial, TObject, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(TMesh, TObject, 0x10000, 1);

TShader::TShaderList TShader::sm_oShaderList;

TShader::TShaderList::TShaderList()
{
    m_pRoot = TNULL;
}

void TShader::TShaderList::AddShader(TShader *a_pShader)
{
    TShader *pLastShader = TNULL;
    TShader *pShader = m_pRoot;
    while (pShader) {
        pLastShader = pShader;
        pShader = pShader->m_pNextShader;
    }

    if (pLastShader == TNULL)
        m_pRoot = a_pShader;
    else
        pLastShader->m_pNextShader = a_pShader;

    a_pShader->m_pNextShader = TNULL;
}

void TShader::TShaderList::RemoveShader(TShader *a_pShader)
{
    TShader *pCurrShader = m_pRoot;
    TShader *pPrevShader = TNULL;
    TBOOL bFound = TFALSE;

    while (pCurrShader) {
        if (pCurrShader == a_pShader) {
            bFound = TTRUE;
            break;
        }
        pPrevShader = pCurrShader;
        pCurrShader = pCurrShader->m_pNextShader;
    }

    if (bFound) {
        if (pPrevShader)
            pPrevShader->m_pNextShader = pCurrShader->m_pNextShader;
        else
            m_pRoot = m_pRoot->m_pNextShader;
        pCurrShader->m_pNextShader = TNULL;
    }
}

TShader::TShader()
{
    m_State = 0;
    sm_oShaderList.AddShader(this);
}

TShader::~TShader()
{
    sm_oShaderList.RemoveShader(this);
}

void TShader::Flush()
{
}

TBOOL TShader::Create()
{
    m_State |= State_Created;
    return TTRUE;
}

void TShader::OnDestroy()
{
    m_State &= ~State_Created;
}

TBOOL TShader::Validate()
{
    m_State |= State_Validated;
    return TTRUE;
}

void TShader::Invalidate()
{
    m_State &= ~State_Validated;
}

TMaterial::TMaterial()
{
    m_Flags = 0;
    m_pShader = TNULL;
    m_iNumTex = 0;
    for (TUINT i = 0; i < 5; i++)
        m_pTextures[i] = TNULL;
    m_pRegMaterial = TNULL;
    m_szName[0] = '\0';
}

TMaterial::~TMaterial()
{
}

TBOOL TMaterial::Create()
{
    m_Flags |= FLAGS_CREATED;
    return TTRUE;
}

void TMaterial::OnDestroy()
{
    m_Flags &= ~FLAGS_CREATED;
}

void TMaterial::SetName(const TCHAR *a_szName)
{
    if (a_szName == TNULL)
        m_szName[0] = '\0';
    TINT iNameLen = TStringManager::String8Length(a_szName);
    if (iNameLen > 0x1F)
        TUtil::Log("[ERROR] %s is to long, needs to be less then %d characters\n", a_szName, 0x1F);
    TStringManager::String8Copy(m_szName, a_szName);
}

void TMaterial::SetFlags(TUINT32 a_eFlags, TBOOL a_bEnable)
{
    if (a_bEnable)
        m_Flags |= a_eFlags;
    else
        m_Flags &= ~a_eFlags;
}
