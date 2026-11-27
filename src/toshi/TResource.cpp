// Unit 0x7F2A64BC-0x7F2A692C (the end of the old game/Unk7F2A4DB4.cpp):
// TResource and TNullResource (include/toshi/TResource.h), as in
// OpenBarnyard.

#include <new>
#include "toshi/TResource.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

TDEFINE_CLASS(TResource, TObject, 0x10000, 4);
TDEFINE_CLASS(TNullResource, TResource, 0x10000, 4);

TResource::TResource()
{
    m_eState = 0;
    m_uiUId = 0;
    m_szName[0] = '\0';
}

TResource::~TResource()
{
    m_eState |= STATE_DEAD;
}

TBOOL TResource::Create()
{
    m_eState |= STATE_CREATED;
    return TTRUE;
}

void TResource::OnDestroy()
{
    m_eState &= ~STATE_CREATED;
    m_eState |= STATE_DYING;
}

TBOOL TResource::Validate()
{
    if (m_eState & STATE_DYING)
        return TFALSE;
    m_eState |= STATE_VALID;
    return TTRUE;
}

TRenderInterface *TResource::GetRenderer() const
{
    return TRenderInterface::GetSingleton();
}

void TResource::SetName(const TCHAR *a_szName)
{
    TCHAR szName[16];
    if (a_szName == TNULL) {
        a_szName = szName;
        szName[0] = 'r';
        szName[1] = 'e';
        szName[2] = 's';
        szName[3] = ':';
        TStringManager::String8IntToString(m_uiUId, szName + 4, 10);
    }
    if (TStringManager::String8Length(a_szName) > MAXNAMELEN)
        TUtil::Log("[ERROR] %s is to long, needs to be less then %d characters\n", a_szName, MAXNAMELEN);
    TStringManager::String8Copy(m_szName, a_szName, -1);
}

void TResource::DestroyResource()
{
    GetRenderer()->DestroyResource(this);
}

// Inline, so it comes after the static initialiser, and after
// TNullResource's inline destructor because it is defined last.
inline void TResource::Invalidate()
{
    m_eState &= ~STATE_VALID;
}
