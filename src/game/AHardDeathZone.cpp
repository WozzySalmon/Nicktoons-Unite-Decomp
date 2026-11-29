// Unit 0x7F15FB5C-0x7F1603D4 (was game/Unk7F15FB5C.cpp): AHardDeathZone.
// The strings after "bad_alloc" in this unit's .rodata come from
// TTextureFactory.h, as in game/AParticleGravity.cpp.
#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/AHardDeathZone.h"
#include "game/APlayerEntity.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195F00.h"
#include "toshi/TPString8.h"

extern TINT lbl_80195C18 __asm__("lbl_80195C18");
extern TUINT32 lbl_80197CFC __asm__("lbl_80197CFC");
extern TDeathZoneList lbl_80197404 __asm__("lbl_80197404");

// Loaded into f30/f31 in fn_7F160038.
static const TFLOAT s_fZero = 0.0f;
static const TFLOAT s_fOne = 1.0f;

TDEFINE_CLASS(AHardDeathZone, ADeathZone, 0x10000, 16);

AHardDeathZone::AHardDeathZone()
{
    m_fUnk1D0 = 0.0f;
    m_pEntity1D4 = TNULL;
}

AHardDeathZone::~AHardDeathZone() {}

void AHardDeathZone::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (TDeathZoneList::IsEmpty(&m_oList))
        return;

    TDeathZoneNode &a_rNode = static_cast<TDeathZoneNode &>(a_rObject);
    TDeathZoneNode *a_pNode = &a_rNode;
    if (!a_pNode->GetClass()->IsA(&APlayerEntity::ms_oClass))
        return;
    // The node is the player's TObject subobject, 0x18 into the entity.
    APlayerEntity *pPlayer = static_cast<APlayerEntity *>(&static_cast<ANTWorldEntity &>(a_rObject));
    if (!pPlayer->Unk7F080388())
        return;

    TDeathZoneNodeRef it = TDeathZoneList::Begin(&m_oList);
    TBOOL bFound = TFALSE;
    TDeathZoneNodeRef end = TDeathZoneList::End(&m_oList);

    while (it.m_pNode != end.m_pNode) {
        TINT iCompare;
        {
            TPString8 strFirst;
            strFirst = a_pNode->m_pName9C;
            TPString8 strSecond(it.m_pNode->m_pUnk08->m_strUnkB4);
            iCompare = ((const TString8 *)strFirst)->CompareNoCase(((const TString8 *)strSecond)->m_pBuffer, -1);
        }

        if (iCompare == 0) {
            if (it.m_pNode->m_iUnk14 == 2)
                bFound = TTRUE;
            else {
                it.m_pNode->m_iUnk14 = 2;
                it.m_pNode->m_pUnk08->m_iUnk24 = 0;
            }
        }
        it.m_pNode = it.m_pNode->m_pNext;
    }

    if (m_iState1C8 == 3 && !bFound) {
        m_pEntity1D4 = pPlayer;
        m_iState1C8 = 2;
        pPlayer->m_uiFlags528 = 1;
        TUnk7F0115C4::ms_pSingleton->GetCurrentState()->SetColourIndex(1);
    }
}

void AHardDeathZone::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);
    if (TUnk80195F00::ms_pSingleton->Unk7F23AC40() != 0) {
        if (lbl_80195C18 == 0)
            Unk7F15EFE4();
        return;
    }

    AGameState *pState = TUnk7F0115C4::ms_pSingleton->GetCurrentState();
    if (m_iState1C8 == 2) {
        m_fUnk1D0 += a_fDeltaTime * 5.0f;
        if (!(m_fUnk1D0 < 1.0f))
            m_iState1C8 = 1;
        else
            AGameState::SetColour(1, (TUINT32)(TINT)(m_fUnk1D0 * 255.0f));
    } else if (m_iState1C8 == 1) {
        Unk7F160038();
        m_fUnk1D0 -= a_fDeltaTime;
        if (!(m_fUnk1D0 > 0.0f)) {
            pState->SetColourIndex(0);
            m_iState1C8 = 3;
        } else {
            AGameState::SetColour(1, (TUINT32)(TINT)(TMath::Min(1.0f, m_fUnk1D0) * 255.0f));
        }
    }
    Unk7F15F814();
}

void AHardDeathZone::Unk7F160038()
{
    APlayerEntity *pPlayer = m_pEntity1D4;
    if (!pPlayer)
        return;

    pPlayer->m_uiFlags528 = 0;
    pPlayer->m_iUnk24 = lbl_80197CFC | 0x108;
    TVector4 vPos;
    ADeathZone::Unk7F15EED4(&vPos, this);

    TUnk80195D14::ms_pSingleton->m_apPlayers[0]->Unk7F084118(vPos);
    TVector4 v1 = vPos + TVector4(0.0f, 0.0f, 1.0f, 1.0f);
    TUnk80195D14::ms_pSingleton->m_apPlayers[1]->Unk7F084118(v1);
    TVector4 v2 = vPos + TVector4(1.0f, 0.0f, 0.0f, 1.0f);
    TUnk80195D14::ms_pSingleton->m_apPlayers[2]->Unk7F084118(v2);
    TVector4 v3 = vPos + TVector4(1.0f, 0.0f, 1.0f, 1.0f);
    TUnk80195D14::ms_pSingleton->m_apPlayers[3]->Unk7F084118(v3);
    for (;;) {
        if (TDeathZoneList::IsEmpty(&m_oList))
            break;
        TDeathZoneList::PushBack(&lbl_80197404, TDeathZoneList::PopFront(&m_oList));
    }
    m_pEntity1D4 = TNULL;
}

void AHardDeathZone::Unk7F084654()
{
    ADeathZone::Unk7F084654();
    for (TINT i = 0; i < 15; i++)
        ;
}
