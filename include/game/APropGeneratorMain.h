#ifndef GAME_APROPGENERATORMAIN_H
#define GAME_APROPGENERATORMAIN_H

#include "game/AWorldPropAnimated.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F069E78.h"
#include "toshi/TString8.h"
#include "game/TUnk7F1F6E64.h"
#include "toshi/TRef.h"
#include "toshi/T2Array.h"

class ADamageBarrier;
class AIceCube;
class APlayerEntity;
class APropInteractable;
class TUnk7F0699C0;
class AParticleSystemGeneric;

// The generator prop (0x260 bytes, 16-aligned). It holds four target entities
// and four damage barriers at 0x170 and 0x190, the names they were created
// from, ten counted models, two particle effects and a three-state charge
// cycle. Its code is in src/game/APropGeneratorMain.cpp.
class APropGeneratorMain : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropGeneratorMain();
    virtual ~APropGeneratorMain(); // slot 1

    virtual void Unk7F083C50(); // slot 22
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual void Unk7F0828CC(TUnk7F069E78 *a_pProperties); // slot 34
    virtual void Unk7F084654(); // slot 35
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43
    virtual TINT Unk7F08470C(); // slot 56
    virtual void Unk7F084714(TINT a_iUnk); // slot 58

    void Unk7F12CE78(TUnk7F069E78 *a_pProperties);
    void Unk7F12D230(TFLOAT a_fDeltaTime);
    void Unk7F12D868(TINT a_iUnk);
    void Unk7F12D944(TINT a_iUnk);
    void Unk7F12D9A8(TINT a_iUnk);
    void Unk7F12DA24();
    void Unk7F12DA50();
    void Unk7F12DC20();
    void Unk7F12E540();
    TString8 Unk7F12E568(TINT a_iIndex) const;
    TString8 Unk7F12E5C0(TINT a_iIndex) const;
    void Unk7F12E618(ANTWorldEntity *a_pEntity, TINT a_iIndex);
    void Unk7F12E628(ANTWorldEntity *a_pEntity, TINT a_iIndex);
    TINT Unk7F12E638();
    void Unk7F12E6C4();
    void Unk7F12F144(TFLOAT a_fDeltaTime);
    void Unk7F12F3F4(TINT a_iUnk);
    TINT Unk7F12F624();
    void Unk7F12F694();
    void Unk7F12F6E0();

    T2Array<APropInteractable *, 4> m_apTargets170; // 0x170: interactable props; slots 91/92 switch them
    T2Array<TCHAR *, 4> m_apszTargets180;           // 0x180: TMalloc'd copies
    T2Array<ADamageBarrier *, 4> m_apBarriers190;   // 0x190
    T2Array<TCHAR *, 4> m_apszBarriers1A0;          // 0x1A0: TMalloc'd copies
    // Ten separate references (the destructor releases them member by
    // member, in reverse, not with an array loop).
    TRef<AModelInstance> m_pModel1B0; // 0x1B0
    TRef<AModelInstance> m_pModel1B4; // 0x1B4
    TRef<AModelInstance> m_pModel1B8; // 0x1B8
    TRef<AModelInstance> m_pModel1BC; // 0x1BC
    TRef<AModelInstance> m_pModel1C0; // 0x1C0
    TRef<AModelInstance> m_pModel1C4; // 0x1C4
    TRef<AModelInstance> m_pModel1C8; // 0x1C8
    TRef<AModelInstance> m_pModel1CC; // 0x1CC
    TRef<AModelInstance> m_pModel1D0; // 0x1D0
    TRef<AModelInstance> m_pModel1D4; // 0x1D4
    AParticleSystemGeneric *m_pEffect1D8;         // 0x1D8
    AParticleSystemGeneric *m_pEffect1DC;         // 0x1DC
    TINT m_iState1E0;                      // 0x1E0
    TFLOAT m_fTimer1E4;                    // 0x1E4
    TFLOAT m_fTimer1E8;                    // 0x1E8
    TFLOAT m_fTimer1EC;                    // 0x1EC
    TFLOAT m_fTimer1F0;                    // 0x1F0
    TFLOAT m_fTimer1F4;                    // 0x1F4
    TINT m_iIndex1F8;                      // 0x1F8
    TUnk7F1F6E64 m_oValue1FC;              // 0x1FC
    TUnk7F1F6E64 m_oValue210;              // 0x210
    TUnk7F1F6E64 m_oValue224;              // 0x224
    TFLOAT m_fUnk238;                      // 0x238: charge angle
    TFLOAT m_fUnk23C;                      // 0x23C
    TFLOAT m_fUnk240;                      // 0x240
    TFLOAT m_fUnk244;                      // 0x244
    TFLOAT m_fSaved248;                    // 0x248
    TFLOAT m_fSaved24C;                    // 0x24C
    TFLOAT m_fSaved250;                    // 0x250
    TINT m_iSaved254;                      // 0x254
    TINT m_iSaved258;                      // 0x258
    TUINT8 m_aUnk25C[4];                   // 0x25C..0x25F
};

inline TINT APropGeneratorMain::Unk7F08470C() { return m_iState1E0 != 0 ? 1 : 0; }

#endif
