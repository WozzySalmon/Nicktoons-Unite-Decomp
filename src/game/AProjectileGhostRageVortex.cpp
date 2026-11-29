// Unit 0x7F184DDC-0x7F1856EC (was game/Unk7F184DDC.cpp):
// AProjectileGhostRageVortex (include/game/AProjectileGhostRageVortex.h).

#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AProjectileGhostRageVortex.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk7F05EF50.h"
#include "game/ASoundManager.h"

extern TPString8 lbl_80196E40 __asm__("lbl_80196E40");
extern TMatrix44 lbl_8012EE10 __asm__("lbl_8012EE10");

TDEFINE_CLASS(AProjectileGhostRageVortex, AProjectile, 0x10000, 16);

AProjectileGhostRageVortex::AProjectileGhostRageVortex()
    : AProjectile(0x17)
{
    m_pUnk48 = TNULL;
    m_fUnk60 = 0.0f;
    m_iUnk5C = -1;
    m_iUnk64 = -1;
    m_aRefUnk40[0] = ((TUnk7F05EF50 *)TUnk801958A0::ms_pSingleton)->Unk7F05F25C(TString8("fx_vortexblowerpart01", 0));
    m_aRefUnk40[1] = ((TUnk7F05EF50 *)TUnk801958A0::ms_pSingleton)->Unk7F05F25C(TString8("fx_vortexblowerpart02", 0));

    AModelInstance **ppModel = (AModelInstance **)m_aRefUnk40;
    TINT i = 2;
    do {
        (*ppModel)->Unk7F05C010(0);
        (*ppModel)->Unk7F05BBDC(lbl_8012EE10);
        (*ppModel)->Unk7F05C808();
        ppModel++;
    } while (--i);

    TFLOAT *pf = m_afUnk50;
    for (TINT j = 3; j > 0; j--)
        pf[j - 1] = 0.0f;
}

AProjectileGhostRageVortex::~AProjectileGhostRageVortex()
{
    TUnk7F05EF50 *pManager = (TUnk7F05EF50 *)TUnk801958A0::ms_pSingleton;
    for (TINT i = 0; i < 2; i++) {
        AModelInstance *pModel = m_aRefUnk40[i].Get();
        if (pModel) {
            m_aRefUnk40[i] = TNULL;
            pManager->Unk7F05F410(pModel);
        }
    }
}

void AProjectileGhostRageVortex::Unk10(ANTWorldEntity *a_pEntity, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3)
{
    m_pUnk4C = a_pEntity;
    m_afUnk50[0] = a_f1;
    m_afUnk50[1] = a_f2;
    m_afUnk50[2] = a_f3;
    Unk11(0);

    AModelInstance **ppModel = (AModelInstance **)m_aRefUnk40;
    TINT i = 2;
    do {
        (*ppModel)->Unk7F05C5A0(0.0f);
        (*ppModel)->Unk7F05C010(1);
        (*ppModel)->Unk7F05BEC0(m_pUnk4C->m_vTranslation);
        ppModel++;
    } while (--i);

    void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196E40, m_vUnk10, TVector4::VEC_POSX, 1);
    if (pEffect)
        m_pUnk48 = ((TUnk7F22CE88Obj *)pEffect)->Unk7F22CE88Ex(lbl_80196E40);
}
void AProjectileGhostRageVortex::Unk06()
{
    AProjectile::Unk06();
    m_pUnk4C = TNULL;
    m_aRefUnk40[0]->Unk7F05C010(0);
    m_aRefUnk40[1]->Unk7F05C010(0);
    if (m_pUnk48) {
        m_pUnk48->m_pUnkC->m_pUnk0->Unk7F22CF48Ex(0, 1);
        m_pUnk48 = TNULL;
    }
}

void AProjectileGhostRageVortex::Unk07()
{
    Unk06();
}

void AProjectileGhostRageVortex::Unk11(TINT a_iState)
{
    m_iUnk5C = a_iState;
    switch (a_iState) {
    case 0:
    if (m_iUnk64 == -1)
        m_iUnk64 = ASoundManager::ms_pSingleton->Unk7F03CE84(0x7A, *(const TVector3 *)&m_vUnk10, -1.0f);
    m_fUnk60 = m_afUnk50[m_iUnk5C];
        return;
    case 1:
    case 2:
    m_fUnk60 = m_afUnk50[m_iUnk5C];
        return;
    default:
    if (m_iUnk64 != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iUnk64);
        m_iUnk64 = -1;
    }
    m_iUnk5C = -1;
    Unk06();
    }
}
void AProjectileGhostRageVortex::Unk03(TFLOAT a_fDeltaTime)
{
    m_fUnk60 -= a_fDeltaTime;
    if (!(m_fUnk60 > 0.0f))
        Unk11(m_iUnk5C + 1);

    TFLOAT fScale;
    switch (m_iUnk5C) {
    case 0:
        fScale = 1.0f - m_fUnk60 / m_afUnk50[0];
        break;
    case 1:
        fScale = 1.0f;
        break;
    case 2:
        fScale = m_fUnk60 / m_afUnk50[0];
        break;
    default:
        return;
    }

    TMatrix44 oMatrix;
    TVector4 oPosition = m_pUnk4C->m_vTranslation;
    AModelInstance **ppModel = (AModelInstance **)m_aRefUnk40;
    TINT i = 2;
    do {
        (*ppModel)->Unk7F05C5A0(fScale * 0.7f);
        (*ppModel)->m_vUnk20.Set(fScale * 1.7f, fScale * 1.7f, fScale * 1.7f, 1.0f);
        (*ppModel)->Unk7F05BDBC(oMatrix);
        oMatrix.Unk7F2932B8(fScale * (a_fDeltaTime * 20.0f));
        (*ppModel)->Unk7F05BBDC(oMatrix);
        (*ppModel)->Unk7F05BEC0(oPosition);
        ppModel++;
    } while (--i);
    if (m_pUnk48) {
        TUnk7F22CF48Holder *pHolder = m_pUnk48->m_pUnkC;
        pHolder->m_vUnk90 = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
        pHolder->m_pUnk0->m_vUnk20 = oPosition;
    }
}
