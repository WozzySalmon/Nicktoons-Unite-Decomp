// Unit 0x7F1D9410-0x7F1D9754: TUnk7F1D9410, the list of TUnk7F1D8D04 effects (include/game/TUnk7F1D9410.h).
// Split from the old game/Unk7F1D9410.cpp, which held this file and its
// neighbours: each had its own "bad_alloc" in .rodata.
#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk7F05EF50.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"
#include "game/ARandom.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195B1C.h"
#include "game/TUnk7F1D9410.h"
#include "game/TUnk7F1DB3D8.h"
#include "game/ANTCharEntity.h"
#include "game/AWalker.h"
#include "game/AWalkerSchedule.h"
#include "game/AEnemy.h"
#include "game/APlayerEntity.h"
#include "game/AShield.h"
#include "game/ACollisionManager2.h"
#include "game/TUnk7F063540.h"

extern T2GlobalAllocator lbl_80197624;
extern TPString8 lbl_80196FAC __asm__("lbl_80196FAC");
extern TPString8 lbl_80196FB0 __asm__("lbl_80196FB0");
extern TPString8 lbl_80196FB4 __asm__("lbl_80196FB4");
extern TPString8 lbl_80196FB8 __asm__("lbl_80196FB8");
extern TPString8 lbl_80196FBC __asm__("lbl_80196FBC");
extern TUnk8019599C *lbl_8019599C __asm__("lbl_8019599C");
extern const TFLOAT lbl_8009AC5C;
extern TPString8 lbl_80197118 __asm__("lbl_80197118");
extern TPString8 lbl_80197184 __asm__("lbl_80197184");
extern TPString8 lbl_80197188 __asm__("lbl_80197188");
extern TPString8 lbl_8019718C __asm__("lbl_8019718C");
extern TPString8 lbl_80197190 __asm__("lbl_80197190");
extern TPString8 lbl_801971F4 __asm__("lbl_801971F4");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
void Unk7F05D374(AModelInstance *a_pModel) __asm__("Unk7F05D374__14AModelInstance");
extern const TFLOAT lbl_801984D0;
extern const TFLOAT lbl_801984C8;
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");
extern const TFLOAT lbl_801984CC;

static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

// Defined after Unk7F1D9558, where the original has it.
template <>
void T2DynamicVector<TUnk7F1D8D04>::PushBack(const TUnk7F1D8D04 &a_rEntry);

TUnk7F1D9410::TUnk7F1D9410()
    : m_oList(&lbl_80197624, 0x200, 0x200)
{
    Unk7F1D9558();
}

void TUnk7F1D9410::Unk7F1D947C(void *a_pOwner, TFLOAT a_fUnk)
{
    T2DynamicVector<TUnk7F1D8D04> *pList = &m_oList;
    TUnk7F1D8D04 oElement(a_pOwner, a_fUnk);
    pList->PushBack(oElement);
}

void TUnk7F1D9410::Unk7F1D94B8()
{
    T2DynamicVector<TUnk7F1D8D04>::Iterator it = m_oList.Begin();
    while (it != m_oList.End()) {
        it.Get()->Unk7F1D8D90();
        ++it;
    }
}

void TUnk7F1D9410::Unk7F1D9558()
{
    m_oList.Clear();
    TUnk7F1D8D04::Unk7F1D8D84();
}

// The list's Clear is chosen in game/ABob.cpp's object (0x7F08FDEC); its
// destructor and vtable are this unit's.
template <>
void T2DynamicVector<TUnk7F1D8D04>::PushBack(const TUnk7F1D8D04 &a_rEntry)
{
    Grow(1, sizeof(TUnk7F1D8D04));
    TUnk7F1D8D04 *pEntry = (TUnk7F1D8D04 *)(m_iNumElements * sizeof(TUnk7F1D8D04) + (TUINT)m_poElements);
    if (pEntry != TNULL)
        new (pEntry) TUnk7F1D8D04(a_rEntry);
    m_iNumElements++;
}

template T2DynamicVector<TUnk7F1D8D04>::Iterator T2DynamicVector<TUnk7F1D8D04>::Begin();

template T2DynamicVector<TUnk7F1D8D04>::Iterator T2DynamicVector<TUnk7F1D8D04>::End();

// Inline, so GCC writes it (and the class's vtable) at the end of the unit,
// after the template instances, as in the original.
inline TUnk7F1D9410::~TUnk7F1D9410()
{
}
