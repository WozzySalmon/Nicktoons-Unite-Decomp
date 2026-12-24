// Unit 0x7F0DC3B4-0x7F0DCBC4 (was game/Unk7F0DC3B4.cpp): AGhostGuard
// (include/game/AGhostGuard.h, include/game/AGhost.h).

#include <new>
// Nothing here uses these directly, but the original's .rodata has their
// strings after "bad_alloc" (TRenderName.h's "", the message and the two
// HAL names), so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AGhostGuard.h"
#include "game/AWeaponGhostBaton.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "toshi/TPString8Static.h"

// Pooled string (a TPString8Static fills it in).
static TPString8Static s_strGhostGuard = "ghostguard";

TDEFINE_CLASS(AGhostGuard, AGhost, 0x10000, 16);

AGhostGuard::AGhostGuard()
    : AGhost(s_strGhostGuard.m_oString)
{
    CreateComponents();
    ResetGhost();

    m_iUnk404 = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_pAnimD0->GetModelRef()->Unk7F05C1C0(TString8("ch_r_locator"));

    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    m_pUnk400 = new AWeaponGhostBaton();
    m_pUnk400->Unk7F18BA14(pChar);

    m_pUnk400->Unk7F1940D4(m_iUnk430 != 3);
    this->AGhostGuard::UpdateAttachments();

    AModelInstance *pModel = m_pUnk400->Unk7F18B468();
    {
        TString8 sSecondLocator("locator_01");
        m_iUnk41C = pModel->Unk7F05C1C0(sSecondLocator);
    }

    m_uiUnk420 = 0x30E62EFF;
    m_fUnk424 = 0.9f;
    m_iUnk414 = 0;
    m_iUnk410 = 0;

    pChar->m_pAnimD0->GetModelRef()->Unk7F05D948(&AGhostGuard::UpdateAttachmentsCallback, this);
}

AGhostGuard::~AGhostGuard()
{
    delete m_pUnk400;
}

// The product comes back by value: the original copies it to a temporary
// and then into mOut.
static inline TMatrix44 Multiply(const TMatrix44 &a_rcLeft, const TMatrix44 &a_rcRight)
{
    TMatrix44 mResult;
    mResult.Multiply(a_rcLeft, a_rcRight);
    return mResult;
}

void AGhostGuard::UpdateAttachments()
{
    TMatrix44 mBone, mLocal, mOut;

    static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_pAnimD0->GetModelRef()->Unk7F05C214(m_iUnk404, mBone);
    static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_pAnimD0->GetModelRef()->m_pUnk04->GetLocalMatrixImp(mLocal);

    mOut = Multiply(mLocal, mBone);

    m_pUnk400->Unk7F18B468()->Unk7F05BBDC(mOut);
}

void AGhostGuard::UpdateAttachmentsCallback(void *a_pArg)
{
    static_cast<AGhostGuard *>(a_pArg)->UpdateAttachments();
}

void AGhostGuard::Unk7F083758(TVector4 &a_rOut)
{
    ANTWorldEntity::Unk7F083758(a_rOut);
    a_rOut.Multiply(TVector4(2.0f, 2.0f, 1.0f));
}

// Inline in the original: emitted after the static initialiser, in this
// order.
inline TINT AGhostGuard::Unk145()
{
    return 0xF;
}

inline TINT AGhostGuard::Unk7F080474()
{
    return 0;
}

inline void AGhostGuard::PostCreate()
{
    ANTWorldEntityAnimated::PostCreate();
}
