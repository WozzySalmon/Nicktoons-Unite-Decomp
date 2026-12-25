// Unit 0x7F2029D8-0x7F203068: APlasmaBackground.
#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/ACreditsLine.h"
#include "game/APlasmaBackground.h"
#include "game/AGUIFader.h"
#include "game/AGUIFadingPicture.h"
#include "game/AGUIFadingText.h"
#include "game/AHudIcon.h"
#include "game/AGUIMaterialPicture.h"
#include "game/AHudHealthIcon.h"
#include "game/AHudLivesCounter.h"
#include "game/AHudCharacterIcon.h"
#include "game/AHudPlayerIcon.h"
#include "game/AHudEnergyIcon.h"
#include "game/AHudWeaponIcon.h"
#include "game/ACharacterHud.h"
#include "game/AHudCountIcon.h"
#include "game/AButtonHint.h"
#include "game/AButtonHintRow.h"
#include "game/AHudPlayerIconRow.h"
#include "game/ARandom.h"
#include "game/AGUIMenuButton.h"
#include "game/AGUISpinEntry.h"
#include "toshi/TStringManager.h"
#include "game/AWeaponManager.h"
#include "game/AInputMapManager.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/AHudData.h"
#include "game/T2GUIPolygon.h"
#include "game/AMessageBoxHudElement.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/AMenuFont.h"
#include "toshi/T2Locale.h"
#include "game/AInGameHud.h"
#include "game/APlayerEntity.h"
#include "game/ATokenManager.h"
#include "game/AGUIQuestionBox.h"
#include "game/ALivesManager.h"
#include "toshi/PPropertyReader.h"
#include "game/AGUIFrame.h"
#include "game/AGUISystem.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2GUITransform.h"
#include "game/A2GUIRenderer.h"

// ---- APlasmaBackground: the plasma background ----

extern TFLOAT g_fCloudSpinSpeed;

extern TFLOAT g_fCloudScrollSpeed;

APlasmaBackground::APlasmaBackground(const TCHAR *a_szMatLib, const TCHAR *a_szGradient, const TCHAR *a_szCloud, const TCHAR *a_szCloudAdditive)
{
    m_fCloudOffset = m_fCloudAngle = 0.0f;
    m_iLibrary = ATextureLibraryManager::ms_pSingleton->LoadLibrary(a_szMatLib);
    T2GUITextureSectionManager_UpdateMaterials();
    TUtil::MemClear(m_apPicture, 0xC);
    Init(a_szGradient, a_szCloud, a_szCloudAdditive);
}

APlasmaBackground::~APlasmaBackground()
{
    Clear();
    ATextureLibraryManager::ms_pSingleton->UnloadLibrary(m_iLibrary);
    T2GUITextureSectionManager_UpdateMaterials();
}

void APlasmaBackground::Tick(TFLOAT a_fDeltaTime)
{
    UpdatePicture(0, a_fDeltaTime);
    UpdatePicture(1, a_fDeltaTime);
    UpdatePicture(2, a_fDeltaTime);
}

void APlasmaBackground::Init(const TCHAR *a_szGradient, const TCHAR *a_szCloud, const TCHAR *a_szCloudAdditive)
{
    // The pictures are filled in order through a running index (the
    // original indexes m_apPicture with a register holding 0, 4 and 8).
    TINT iPicture = 0;
    m_apPicture[iPicture] = new T2GUIPolygon();
    m_apPicture[iPicture]->CreateBuffers(4);
    m_apPicture[iPicture]->m_iPivot = m_apPicture[iPicture]->m_iAnchor = 0;
    m_apPicture[iPicture]->m_iColour = 0x911CBCFF;
    T2GUIMaterial *pGradient = T2GUITextureSectionManager_GetTextureSection(a_szGradient)->GetMaterial();
    pGradient->Unk7(0);
    m_apPicture[iPicture]->m_pMaterial = pGradient;
    AddChildTail(m_apPicture[iPicture]);

    iPicture++;
    m_apPicture[iPicture] = new T2GUIPolygon();
    m_apPicture[iPicture]->CreateBuffers(4);
    m_apPicture[iPicture]->m_iPivot = m_apPicture[iPicture]->m_iAnchor = 0;
    T2GUIMaterial *pCloud = T2GUITextureSectionManager_GetTextureSection(a_szCloud)->GetMaterial();
    pCloud->Unk7(0);
    m_apPicture[iPicture]->m_pMaterial = pCloud;
    m_apPicture[iPicture]->m_iColour = 0x911CBCFF;
    AddChildTail(m_apPicture[iPicture]);

    iPicture++;
    m_apPicture[iPicture] = new T2GUIPolygon();
    m_apPicture[iPicture]->CreateBuffers(4);
    m_apPicture[iPicture]->m_iPivot = m_apPicture[iPicture]->m_iAnchor = 0;
    T2GUIMaterial *pCloudAdditive = T2GUITextureSectionManager_GetTextureSection(a_szCloudAdditive)->GetMaterial();
    pCloudAdditive->Unk7(3);
    m_apPicture[iPicture]->m_pMaterial = pCloudAdditive;
    m_apPicture[iPicture]->m_iColour = 0x911CBCFF;
    AddChildTail(m_apPicture[iPicture]);
}

void APlasmaBackground::Clear()
{
    T2GUIPolygon **ppPicture = m_apPicture;
    for (TINT i = 3; i != 0; i--) {
        if (*ppPicture) {
            (*ppPicture)->RemoveFromParent();
            if (*ppPicture)
                delete *ppPicture;
            *ppPicture = TNULL;
        }
        ppPicture++;
    }
}

void APlasmaBackground::UpdatePicture(TINT a_iIndex, TFLOAT a_fDeltaTime)
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    switch (a_iIndex) {
    case 0: {
        TVector2 *pPos = reinterpret_cast<TVector2 *>(m_apPicture[a_iIndex]->m_pFloats54);
        pPos[0].Set(0.0f, 0.0f);
        pPos[1].Set(fWidth, 0.0f);
        pPos[2].Set(0.0f, fHeight);
        pPos[3].Set(fWidth, fHeight);
        TVector2 *pUV = reinterpret_cast<TVector2 *>(m_apPicture[a_iIndex]->m_pFloats58);
        pUV[0].Set(0.0f, 0.0f);
        pUV[1].Set(1.0f, 0.0f);
        pUV[2].Set(0.0f, 1.0f);
        pUV[3].Set(1.0f, 1.0f);
        return;
    }
    case 1: {
        m_fCloudAngle = a_fDeltaTime * g_fCloudSpinSpeed + m_fCloudAngle;
        TMath::NormaliseAngle(m_fCloudAngle);
        TVector2 vOffset;
        vOffset.Set(0.0f, 1.0f);
        vOffset.Rotate(m_fCloudAngle);
        TVector2 *pPos = reinterpret_cast<TVector2 *>(m_apPicture[a_iIndex]->m_pFloats54);
        pPos[0].Set(0.0f, 0.0f);
        pPos[1].Set(fWidth, 0.0f);
        pPos[2].Set(0.0f, fHeight);
        pPos[3].Set(fWidth, fHeight);
        TVector2 *pUV = reinterpret_cast<TVector2 *>(m_apPicture[a_iIndex]->m_pFloats58);
        pUV[0].Set(vOffset.x, vOffset.y);
        pUV[1].Set(vOffset.x + 2.0f, vOffset.y);
        pUV[2].Set(vOffset.x, vOffset.y + 2.0f);
        pUV[3].Set(vOffset.x + 2.0f, vOffset.y + 2.0f);
        return;
    }
    case 2: {
        TFLOAT fScroll = a_fDeltaTime * g_fCloudScrollSpeed + m_fCloudOffset;
        m_fCloudOffset = fScroll;
        if (fScroll >= 1.0f)
            m_fCloudOffset = 0.0f;
        TVector2 *pPos = reinterpret_cast<TVector2 *>(m_apPicture[a_iIndex]->m_pFloats54);
        pPos[0].Set(0.0f, 0.0f);
        pPos[1].Set(fWidth, 0.0f);
        pPos[2].Set(0.0f, fHeight);
        pPos[3].Set(fWidth, fHeight);
        TVector2 *pUV = reinterpret_cast<TVector2 *>(m_apPicture[a_iIndex]->m_pFloats58);
        pUV[0].Set(0.0f, m_fCloudOffset);
        pUV[1].Set(1.0f, m_fCloudOffset);
        pUV[2].Set(0.0f, m_fCloudOffset + 1.0f);
        pUV[3].Set(1.0f, m_fCloudOffset + 1.0f);
        return;
    }
    }
}

void APlasmaBackground::SetAlpha(TFLOAT a_fAlpha)
{
    T2GUIPolygon **ppPicture = m_apPicture;
    for (TINT i = 3; i != 0; i--) {
        T2GUIPolygon *pPicture = *ppPicture++;
        if (pPicture)
            pPicture->SetAlpha(a_fAlpha);
    }
}

TFLOAT APlasmaBackground::GetPictureAlpha(TINT a_iIndex)
{
    return m_apPicture[a_iIndex]->GetAlpha();
}

// Stand-in for a stripped function: its 0.0f sits after APlasmaBackground::UpdatePicture's
// constants, before the vtable.
static TSTRIPPED void APlasmaBackground_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; }
