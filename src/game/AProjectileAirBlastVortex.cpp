// Unit 0x7F17985C-0x7F17A2F4: AProjectileAirBlastVortex
// (include/game/AProjectileAirBlastVortex.h).

#include <new>
// The original's .rodata has TRenderName.h's "[ERROR]" string and the two
// TTextureFactory HAL strings after "bad_alloc", before this unit's floats.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileAirBlastVortex.h"
#include "game/ASoundManager.h"
#include "game/TUnk8019599C.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"

// Pooled names, filled in by another unit's TPString8Initialiser table.
extern TPString8 lbl_80196E40 __asm__("lbl_80196E40");
// The default keyframe table TUnk7F1E50DC's 0x30 field points back to.
extern TUINT8 lbl_8009BD48[] __asm__("lbl_8009BD48");
extern TMatrix44 lbl_8012EE10 __asm__("lbl_8012EE10");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

TDEFINE_CLASS(AProjectileAirBlastVortex, AProjectile, 0x10000, 16);

AProjectileAirBlastVortex::AProjectileAirBlastVortex()
    : AProjectile(0xA)
    , m_oUnk48(0.0f)
    , m_oUnk8C(1.0f, 1.0f)
    , m_oUnkD0(0.5f, 2.0f, 0.25f, 30.0f)
{
    m_iUnk164 = -1;
    m_pUnk160 = TNULL;

    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_vortexblowerpart01");
        m_aModels[0] = pManager->Unk7F05F25C(oName);
    }
    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_vortexblowerpart02");
        m_aModels[1] = pManager->Unk7F05F25C(oName);
    }

    for (TINT i = 0; i < 2; i++) {
        m_aModels[i]->Unk7F05C010(0);
        m_aModels[i]->Unk7F05BBDC(lbl_8012EE10);
        m_aModels[i]->Unk7F05C808();
    }

    TFLOAT fMinimum = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk5C;
    m_oUnk48.Unk7F1E4F90(1.0f / fMinimum, 1.0f);
    m_oUnk48.Unk7F1E4F90(-1.0f / (TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk60 - fMinimum), 0.0f);
    m_oUnk8C.Unk7F1E5128(-0.5f, 2.0f);
}

AProjectileAirBlastVortex::~AProjectileAirBlastVortex()
{
    for (TINT i = 0; i < 2; i++) {
        AModelInstance *pModel = m_aModels[i];
        m_aModels[i] = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    m_oUnk8C.m_pUnk30 = lbl_8009BD48;
}

void AProjectileAirBlastVortex::Unk11(const TMatrix44 &a_rcTransform)
{
    m_vUnk10 = a_rcTransform.GetTranslation();
    m_matUnk120 = a_rcTransform;

    for (TINT i = 0; i < 2; i++) {
        m_aModels[i]->Unk7F05C5A0(0.0f);
        m_aModels[i]->Unk7F05BBDC(a_rcTransform);
        m_aModels[i]->Unk7F05C010(1);
    }

    m_oUnk48.Unk7F1E5038();
    m_oUnk8C.Unk7F1E51A8();
    m_oUnk8C.m_iUnk34 = 0;
    m_oUnkD0.Unk7F1E2310();

    void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196E40, m_vUnk10, a_rcTransform.AsBasisVector4(BASISVECTOR_RIGHT), 1);
    if (pEffect)
        pEffect = ((TUnk7F22CE88Obj *)pEffect)->Unk7F22CE88Ex(lbl_80196E40);
    m_pUnk160 = (TUnk7F22CE88Obj *)pEffect;

    TINT iSound = m_iUnk164;
    if (iSound == -1)
        m_iUnk164 = ASoundManager::ms_pSingleton->Unk7F03CE84(
            0x7A, *(const TVector3 *)&m_vUnk10, -1.0f);
}

void AProjectileAirBlastVortex::Unk06()
{
    if (m_iUnk164 != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iUnk164);
        m_iUnk164 = -1;
    }
    AProjectile::Unk06();
    m_aModels[0]->Unk7F05C010(0);
    m_aModels[1]->Unk7F05C010(0);
    if (m_pUnk160) {
        m_pUnk160->m_pUnkC->m_pUnk0->Unk7F22CF48Ex(0, 1);
        m_pUnk160 = TNULL;
    }
}

void AProjectileAirBlastVortex::Unk07()
{
    Unk06();
}

void AProjectileAirBlastVortex::Unk03(TFLOAT a_fDeltaTime)
{
    m_oUnk48.Unk7F1E504C(a_fDeltaTime);
    TFLOAT fValue = m_oUnk48.m_fUnk38;
    if (!(fValue > 0.0f)) {
        Unk08();
        return;
    }
    if (!(fValue < 1.0f))
        m_oUnk8C.m_iUnk34 = 1;
    TMath::Unk7F28FC74(fValue, 0.0f, 1.0f);
    if (m_oUnk8C.m_iUnk34)
        m_oUnk8C.Unk7F1E51C4(a_fDeltaTime);

    TVector4 oColour(m_oUnk8C.m_fUnk24, m_oUnk8C.m_fUnk24, 1.0f, 1.0f);
    m_oUnkD0.Unk7F1E2370(a_fDeltaTime);

    TVector4 oPosition(m_oUnkD0.m_vUnk20);
    oPosition.y = 0.0f;
    TMatrix44 oMatrix;
    TMatrix44::Unk7F293658(oPosition, m_matUnk120, oPosition);
    oPosition.Add(m_vUnk10);

    for (TINT i = 0; i < 2; i++) {
        m_aModels[i]->Unk7F05C5A0(fValue);
        m_aModels[i]->m_vUnk20 = oColour;
        m_aModels[i]->Unk7F05BDBC(oMatrix);
        oMatrix.Unk7F2932B8(TUnk8019599C::ms_pSingleton->m_pUnk34->m_afUnk54[i] * a_fDeltaTime);
        m_aModels[i]->Unk7F05BBDC(oMatrix);
    }

    if (m_pUnk160) {
        m_pUnk160->m_pUnkC->m_vUnk90 = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
        oPosition.y -= TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk64;
        m_pUnk160->m_pUnkC->m_pUnk0->m_vUnk20 = oPosition;
    }
}

void Unk7F17A1E0(AProjectileAirBlastVortex *a_pObject)
{
    a_pObject->m_aModels[0]->Unk7F05BF24();
}
