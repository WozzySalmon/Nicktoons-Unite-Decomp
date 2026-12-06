// Unit 0x7F1F9CB0-0x7F1FA3A8 (was game/Unk7F1F9CB0.cpp): the special-effect
// manager (TUnk7F1F9CB0) and ACrystal (include/game/ACrystal.h).
// The manager keeps 16 effect slots and forwards allocation, time and reset
// to them; a crystal's two keyframed values drive its scale and fade.

#include "game/TUnk7F1F9CB0.h"
#include <new>
#include "game/ACrystal.h"
#include "game/TUnk80195870.h"
#include "game/AModelInstance.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"



TUnk7F1F9CB0 *TUnk7F1F9CB0::ms_pSingleton = TNULL;

TUnk7F1F9CB0::TUnk7F1F9CB0()
{
    ms_pSingleton = this;
}

TUnk7F1F8870 *TUnk7F1F9CB0::Unk7F1F9D14(TINT a_iType, void *a_pUnk)
{
    TUnk7F1F8870 *pSlot = TNULL;
    TINT i = 0;
    TUnk7F1F8870 *pFirst = Slot(0);
    if (pFirst->m_uiUnk10 == 0) {
        pSlot = pFirst;
    } else {
        for (; i < 15; i++) {
            if (Slot(i + 1)->m_uiUnk10 == 0) {
                pSlot = Slot(i + 1);
                break;
            }
        }
    }
    if (pSlot != TNULL) {
        pSlot->Unk7F1F8A7C(a_iType, a_pUnk);
        return pSlot;
    }
    return TNULL;
}

void TUnk7F1F9CB0::Unk7F1F9DA0(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 16; i++) {
        TUnk7F1F8870 *pSlot = Slot(i);
        if (pSlot->m_uiUnk10 != 0)
            pSlot->Unk7F1F8D28(a_fDeltaTime);
    }
}

void TUnk7F1F9CB0::Unk7F1F9DFC()
{
    for (TINT i = 0; i < 16; i++) {
        TUnk7F1F8870 *pSlot = Slot(i);
        if (pSlot->m_uiUnk10 != 0)
            pSlot->Unk7F1F9684();
    }
}

TUnk7F1F9CB0::~TUnk7F1F9CB0()
{
    ms_pSingleton = TNULL;
}

// Stands for an inline member the original linker stripped: its 0.0f
// constant is the first float after ACrystal's "bad_alloc".
TSTRIPPED TFLOAT ACrystal::UnkStripped1() { return 0.0f; }

TDEFINE_CLASS(ACrystal, ANTWorldEntityStaticMesh, 0x10000, 16);

ACrystal::ACrystal()
    : m_oUnk100(0.0f), m_oUnk144(1.0f)
{
    m_iUnk188 = 0;
}

ACrystal::ACrystal(TFLOAT a_fUnk1, TFLOAT a_fUnk2)
    : m_oUnk100(a_fUnk1), m_oUnk144(a_fUnk2)
{
    m_iUnk188 = 0;
}

// Slot 72: loads the model named a_rModelName into the crystal's mesh.
void ACrystal::Unk7F1FA050(const TString8 &a_rModelName)
{
    TUnk7F059C10 *pMesh = &m_oUnkD0;
    TUnk80195870::ms_pSingleton->Unk7F059F60(&a_rModelName, pMesh);
    pMesh->m_pUnk2C->Unk7F05C808();
    pMesh->m_pUnk2C->Unk7F05CD80(1);
    Unk7F083FF4(TMatrix44::IDENTITY);
    Unk7F08461C(0);
    Unk7F0823C4(TFALSE);
}

void ACrystal::Unk7F1FA0E4()
{
    TVector4 vColour(0.001f, 0.001f, 0.001f, 1.0f);
    m_oUnkD0.m_vUnk10 = vColour;
    Unk7F08461C(1);
    m_oUnk100.Unk7F1E5038();
    m_oUnk144.Unk7F1E5038();
    m_iUnk188 = 1;
}

void ACrystal::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk188) {
        TUnk7F1E4F50 *pUnk144 = &m_oUnk144;
        pUnk144->Unk7F1E504C(a_fDeltaTime);
        TFLOAT fValue = pUnk144->m_fUnk38;
        if (!(fValue > 0.0f)) {
            m_iUnk188 = 0;
            Unk7F08461C(0);
        } else {
            TUnk7F1E4F50 *pUnk100 = &m_oUnk100;
            m_oUnkD0.m_fUnk28 = fValue;
            pUnk100->Unk7F1E504C(a_fDeltaTime);
            TFLOAT fNew = pUnk100->m_fUnk38;
            TMath::Clip(fNew, 0.001f, 1.0f);
            m_oUnkD0.m_vUnk10.Set(fNew, fNew, fNew, 1.0f);
        }
        ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);
    }
}
