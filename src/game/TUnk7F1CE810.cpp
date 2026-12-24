// Unit 0x7F1CE810-0x7F1CEA3C: the start-up screen TUnk7F1CE810.
#include <new>
#include "toshi/PPropertyReader.h"
#include "toshi/TInputGCDeviceController.h"
#include "toshi/TPString8.h"
#include "game/TUnk7F20EFA4.h"
#include "game/TUnk7F1CAEC0.h"
#include "game/TUnk7F1CBB30.h"
#include "game/TUnk7F1CEA3C.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnk7F1D08E0.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"
#include "game/AMusicManager.h"
#include "game/TUnk7F1C84DC.h"
#include "game/AInGameMainMenuState.h"
#include "game/ANickToonsWorldState.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk7F20E4B0.h"
#include "game/TUnk7F20BF94.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk801956D8.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk80195958.h"
#include "game/TUnk80195698.h"
#include "toshi/TMath.h"
#include "game/AGoddardSaveState.h"
#include "game/AWeaponGhostFist.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AInputMapManager.h"
#include "game/ASSeqState.h"
#include "game/T2GUITextureSection.h"
#include "game/TUnk801956C0.h"
#include "game/TUnk801956A0.h"
#include "game/TUnk7F02FA7C.h"
#include "game/TUnk7F02FA7C.h"
#include "game/AControllerRemovedState.h"

TUnk7F1CE810::TUnk7F1CE810(AInGameMainMenuState *a_pState)
    : TUnk7F1CEA3C(a_pState)
{
    m_pUnk138 = TNULL;
    m_pUnk138 = new T2GUIRectangle();
    m_pUnk138->SetAttachment(0, 6);
    m_pUnk138->m_uiFlags &= ~1;
    m_pUnk12C->AddChildTail(m_pUnk138);
}

TUnk7F1CE810::~TUnk7F1CE810()
{
    OnDeactivate();
    if (m_pUnk138) {
        m_pUnk138->RemoveFromParent();
        delete m_pUnk138;
        m_pUnk138 = TNULL;
    }
}

void TUnk7F1CE810::ShowCharacterMessage(const TWCHAR *a_wszText, TINT a_iCharacter)
{
    ShowMessage(a_wszText);
    if (a_iCharacter) {
        T2GUITextureSection *pSection = ASSeqState::GetPortrait(a_iCharacter);
        m_pUnk138->Create(pSection->GetWidth(), pSection->GetHeight());
        // The material is read first; each corner's UV pair is copied
        // through TVector2's array constructor (a load and a store per float).
        T2GUIMaterial *pMaterial = pSection->GetMaterial();
        TVector2 v0(&pSection->m_fUnk1C);
        TVector2 v1(&pSection->m_fUnk24);
        TVector2 v2(&pSection->m_fUnk2C);
        TVector2 v3(&pSection->m_fUnk34);
        m_pUnk138->SetTextureAndUVs(pMaterial, &v0.x, &v1.x, &v2.x, &v3.x);
        m_pUnk138->m_uiFlags |= 1;
    }
}
