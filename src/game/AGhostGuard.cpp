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
    Unk7F0D6570();
    Unk7F0D65B0();

    {
        TRef<AModelInstance> ref(((AAnimatableObject *)m_oListenerD4.m_pCaller)->GetModelRef());
        AModelInstance *pUnk = ref.Get();
        TString8 sLocator("ch_r_locator");
        m_iUnk404 = pUnk->Unk7F05C1C0(sLocator);
    }

    AWeaponGhostBaton *pBaton = new AWeaponGhostBaton();
    m_pUnk400 = pBaton;
    pBaton->Unk7F18BA14((ANTCharEntity *)this);

    TBOOL bUnk = (m_iUnk430 == 3) ? TFALSE : TTRUE;
    m_pUnk400->Unk7F1940D4(bUnk);
    this->AGhostGuard::Unk7F084708();

    AModelInstance *pModel = m_pUnk400->Unk7F18B468();
    {
        TString8 sSecondLocator("locator_01");
        m_iUnk41C = pModel->Unk7F05C1C0(sSecondLocator);
    }

    m_uiUnk420 = 0x30E62EFF;
    m_fUnk424 = 0.9f;
    m_iUnk414 = 1;
    m_iUnk410 = 0;

    {
        TRef<AModelInstance> ref(((ANTCharEntity *)this)->m_pAnimD0->GetModelRef());
        AModelInstance *pUnk = ref.Get();
        pUnk->Unk7F05D948(&AGhostGuard::Unk7F0DC9E4, this);
    }
}

AGhostGuard::~AGhostGuard()
{
    delete m_pUnk400;
}

void AGhostGuard::Unk7F084708()
{
    TMatrix44 mBone, mLocal, mOut;

    {
        TRef<AModelInstance> ref(((AAnimatableObject *)m_oListenerD4.m_pCaller)->GetModelRef());
        AModelInstance *pUnk = ref.Get();
        pUnk->Unk7F05C214(m_iUnk404, mBone);
    }
    {
        TRef<AModelInstance> ref(((ANTCharEntity *)this)->m_pAnimD0->GetModelRef());
        AModelInstance *pUnk = ref.Get();
        pUnk->m_pUnk04->GetLocalMatrixImp(mLocal);
    }

    TMatrix44 mMiddle, mResult;
    mResult.Multiply(mLocal, mBone);
    mMiddle = mResult;
    mOut = mMiddle;

    m_pUnk400->Unk7F18B468()->Unk7F05BBDC(mOut);
}

void AGhostGuard::Unk7F0DC9E4(void *a_pArg)
{
    static_cast<AGhostGuard *>(a_pArg)->Unk7F084708();
}

void AGhostGuard::Unk7F083758(TVector4 &a_rOut)
{
    ANTWorldEntity::Unk7F083758(a_rOut);
    a_rOut.Multiply(TVector4(2.0f, 2.0f, 1.0f));
}

// Inline in the original: emitted after the static initialiser.
inline void AGhostGuard::Unk7F084654()
{
    ANTWorldEntityAnimated::Unk7F084654();
}

inline TINT AGhostGuard::Unk7F080474()
{
    return 0;
}

inline TINT AGhostGuard::Unk145()
{
    return 0xF;
}
