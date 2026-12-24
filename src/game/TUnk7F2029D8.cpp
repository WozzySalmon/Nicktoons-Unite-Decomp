// Unit 0x7F2029D8-0x7F203068: TUnk7F2029D8.
#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnk7F202744.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnk7F219FDC.h"
#include "game/TUnk7F20E260.h"
#include "game/TUnk7F20E4B0.h"
#include "game/TUnk7F203F38.h"
#include "game/TUnk7F204B5C.h"
#include "game/TUnk7F204C60.h"
#include "game/TUnk7F20A894.h"
#include "game/TUnk7F20B2E8.h"
#include "game/TUnk7F20C4B8.h"
#include "game/TUnk7F20B0CC.h"
#include "game/TUnk7F20CD9C.h"
#include "game/TUnk7F204E20.h"
#include "game/TUnk7F20E668.h"
#include "game/TUnk7F203B2C.h"
#include "game/TUnk7F2034D0.h"
#include "game/TUnk7F20BF94.h"
#include "game/ARandom.h"
#include "game/TUnk7F21171C.h"
#include "game/TUnk7F2132F0.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195C40.h"
#include "game/AInputMapManager.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/TUnk8019565C.h"
#include "game/T2GUIPolygon.h"
#include "game/TUnk7F215A70.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/TUnk801956C0.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80195DE0.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195D1C.h"
#include "game/TUnk7F20D7D0.h"
#include "game/TUnk80195D0C.h"
#include "toshi/PPropertyReader.h"
#include "game/AGUIFrame.h"
#include "game/AGUISystem.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2GUITransform.h"
#include "game/A2GUIRenderer.h"

// ---- TUnk7F2029D8: the plasma background ----

extern TFLOAT lbl_80195DD8;

extern TFLOAT lbl_80195DDC;

TUnk7F2029D8::TUnk7F2029D8(const TCHAR *a_szMatLib, const TCHAR *a_szGradient, const TCHAR *a_szCloud, const TCHAR *a_szCloudAdditive)
{
    m_fUnk5C = m_fUnk58 = 0.0f;
    m_iUnk60 = ATextureLibraryManager::ms_pSingleton->LoadLibrary(a_szMatLib);
    Unk7F2AEFB4();
    TUtil::MemClear(m_apPicture, 0xC);
    Init(a_szGradient, a_szCloud, a_szCloudAdditive);
}

TUnk7F2029D8::~TUnk7F2029D8()
{
    Clear();
    ATextureLibraryManager::ms_pSingleton->UnloadLibrary(m_iUnk60);
    Unk7F2AEFB4();
}

void TUnk7F2029D8::Tick(TFLOAT a_fDeltaTime)
{
    UpdatePicture(0, a_fDeltaTime);
    UpdatePicture(1, a_fDeltaTime);
    UpdatePicture(2, a_fDeltaTime);
}

void TUnk7F2029D8::Init(const TCHAR *a_szGradient, const TCHAR *a_szCloud, const TCHAR *a_szCloudAdditive)
{
    // The pictures are filled in order through a running index (the
    // original indexes m_apPicture with a register holding 0, 4 and 8).
    TINT iPicture = 0;
    m_apPicture[iPicture] = new T2GUIPolygon();
    m_apPicture[iPicture]->CreateBuffers(4);
    m_apPicture[iPicture]->m_iUnk30 = m_apPicture[iPicture]->m_iUnk2C = 0;
    m_apPicture[iPicture]->m_iUnk3C = 0x911CBCFF;
    T2GUIMaterial *pGradient = Unk7F2AECAC(a_szGradient)->GetMaterial();
    pGradient->Unk7(0);
    m_apPicture[iPicture]->m_pUnk4C = pGradient;
    AddChildTail(m_apPicture[iPicture]);

    iPicture++;
    m_apPicture[iPicture] = new T2GUIPolygon();
    m_apPicture[iPicture]->CreateBuffers(4);
    m_apPicture[iPicture]->m_iUnk30 = m_apPicture[iPicture]->m_iUnk2C = 0;
    T2GUIMaterial *pCloud = Unk7F2AECAC(a_szCloud)->GetMaterial();
    pCloud->Unk7(0);
    m_apPicture[iPicture]->m_pUnk4C = pCloud;
    m_apPicture[iPicture]->m_iUnk3C = 0x911CBCFF;
    AddChildTail(m_apPicture[iPicture]);

    iPicture++;
    m_apPicture[iPicture] = new T2GUIPolygon();
    m_apPicture[iPicture]->CreateBuffers(4);
    m_apPicture[iPicture]->m_iUnk30 = m_apPicture[iPicture]->m_iUnk2C = 0;
    T2GUIMaterial *pCloudAdditive = Unk7F2AECAC(a_szCloudAdditive)->GetMaterial();
    pCloudAdditive->Unk7(3);
    m_apPicture[iPicture]->m_pUnk4C = pCloudAdditive;
    m_apPicture[iPicture]->m_iUnk3C = 0x911CBCFF;
    AddChildTail(m_apPicture[iPicture]);
}

void TUnk7F2029D8::Clear()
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

void TUnk7F2029D8::UpdatePicture(TINT a_iIndex, TFLOAT a_fDeltaTime)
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
        m_fUnk58 = a_fDeltaTime * lbl_80195DD8 + m_fUnk58;
        TMath::NormaliseAngle(m_fUnk58);
        TVector2 vOffset;
        vOffset.Set(0.0f, 1.0f);
        vOffset.Rotate(m_fUnk58);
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
        TFLOAT fScroll = a_fDeltaTime * lbl_80195DDC + m_fUnk5C;
        m_fUnk5C = fScroll;
        if (fScroll >= 1.0f)
            m_fUnk5C = 0.0f;
        TVector2 *pPos = reinterpret_cast<TVector2 *>(m_apPicture[a_iIndex]->m_pFloats54);
        pPos[0].Set(0.0f, 0.0f);
        pPos[1].Set(fWidth, 0.0f);
        pPos[2].Set(0.0f, fHeight);
        pPos[3].Set(fWidth, fHeight);
        TVector2 *pUV = reinterpret_cast<TVector2 *>(m_apPicture[a_iIndex]->m_pFloats58);
        pUV[0].Set(0.0f, m_fUnk5C);
        pUV[1].Set(1.0f, m_fUnk5C);
        pUV[2].Set(0.0f, m_fUnk5C + 1.0f);
        pUV[3].Set(1.0f, m_fUnk5C + 1.0f);
        return;
    }
    }
}

void TUnk7F2029D8::SetAlpha(TFLOAT a_fAlpha)
{
    T2GUIPolygon **ppPicture = m_apPicture;
    for (TINT i = 3; i != 0; i--) {
        T2GUIPolygon *pPicture = *ppPicture++;
        if (pPicture)
            pPicture->SetAlpha(a_fAlpha);
    }
}

TFLOAT TUnk7F2029D8::GetPictureAlpha(TINT a_iIndex)
{
    return m_apPicture[a_iIndex]->GetAlpha();
}

// Stand-in for a stripped function: its 0.0f sits after TUnk7F2029D8::UpdatePicture's
// constants, before the vtable.
static TSTRIPPED void TUnk7F2029D8_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = 0.0f; }
