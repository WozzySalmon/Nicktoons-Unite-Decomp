// game/ALoadingIcon.cpp (0x7F013380-0x7F0136F8): the loading icon
// (ALoadingIcon in include/game/AApplication.h). The input helpers before it
// are in game/AInputHelpers.cpp.

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc" (TRenderName.h's "" and "[ERROR]" message, then the two HAL
// names), so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/AApplication.h"
#include "game/ALoadingScreenState.h"
#include "game/T2GUIRectangle.h"
#include "game/T2GUIRenderer.h"
#include "game/A2GUIRenderer.h"
#include "game/TResetMonitor.h"
#include "game/TLoadingCallback.h"
#include "game/T2GUIElement.h"

ALoadingIcon::ALoadingIcon()
{
    m_iFrame = 0;
    T2GUIElement *pRoot = lbl_80196140->m_pRootElement;
    m_iLibrary = ATextureLibraryManager::ms_pSingleton->LoadLibrary("data/common/LoadIcon.ttl");
    m_pMaterial = ((T2GUIRenderer *)lbl_80196140->GetUnk00())->CreateMaterialFromName("LoadIcon.tga");

    m_pBackground = new T2GUIRectangle();
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    m_pBackground->SetDimensions(fWidth, fHeight);
    m_pBackground->m_iColour = 0xFF;
    m_pBackground->m_uiFlags |= 1;
    pRoot->AddChildHead(m_pBackground);

    m_pIcon = new T2GUIRectangle();
    m_pIcon->SetDimensions(50.0f, 50.0f);
    m_pIcon->m_iColour = -1;
    m_pIcon->m_uiFlags |= 1;
    m_pIcon->SetWholeTexture((TINT)m_pMaterial);
    m_pIcon->m_iPivot = m_pIcon->m_iAnchor = 8;
    m_pIcon->SetTransform(-24.0f, -24.0f, 0.0f);
    pRoot->AddChildTail(m_pIcon);
}

ALoadingIcon::~ALoadingIcon()
{
    m_pIcon->RemoveFromParent();
    if (m_pIcon)
        delete m_pIcon;
    m_pBackground->RemoveFromParent();
    if (m_pBackground)
        delete m_pBackground;
    ((T2GUIRenderer *)lbl_80196140->GetUnk00())->DestroyMaterial(m_pMaterial);
    ATextureLibraryManager::ms_pSingleton->UnloadLibrary(m_iLibrary);
}

TBOOL ALoadingIcon::Update(TFLOAT a_fDeltaTime)
{
    ARenderer *pApp = g_oTheApp.m_pRenderer;
    TLoadingCallback::ms_pInstance->RunCallback();
    TResetMonitor::ms_pSingleton->CheckReset(1);
    m_iFrame++;
    if (m_iFrame == 5) {
        pApp->Update(a_fDeltaTime);
        return TFALSE;
    }
    if (m_iFrame > 5) {
        TVector2 vecUV0;
        TVector2 vecUV1;
        TVector2 vecUV2;
        TVector2 vecUV3;
        m_pIcon->GetUV(&vecUV0, &vecUV1, &vecUV2, &vecUV3);
        m_pIcon->SetUV(&vecUV3, &vecUV0, &vecUV1, &vecUV2);
        if (lbl_80196140 != TNULL)
            lbl_80196140->Update(a_fDeltaTime);
        pApp->Update(a_fDeltaTime);
        return TFALSE;
    }
    pApp->Update(a_fDeltaTime);
    return TTRUE;
}
