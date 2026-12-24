#ifndef GAME_TUNK80195D40_H
#define GAME_TUNK80195D40_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class ANTCharEntity;

// Placeholder for the object whose pointer is at lbl_80195D40. Only the
// function APickupSolid's constructor calls on it is known; its own unit is
// still the original's code. The name is the singleton's address.
class TUnk80195D40 {
public:
    // The caller passes the pickup and 2.0f; fn_7F1D947C uses only its this
    // (checked in its own code), but the original's caller has both.
    void AddShadow(void *a_pPickup, TFLOAT a_fUnk) __asm__("AddShadow__14AShadowManagerPvf");
    void Unk7F1DC898() __asm__("__16TUnk7F1DC898Beam");
    void Create(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3) __asm__("Create__16TUnk7F1DC898Beamifff");
    void Unk7F1DCBC0(TINT a_iUnk) __asm__("_._16TUnk7F1DC898Beam");
    void Stop() __asm__("Stop__16TUnk7F1DC898Beam");
    void Update(const TVector4 &a_rVector, TFLOAT a_fUnk) __asm__("Update__16TUnk7F1DC898BeamRC8TVector4f");
    void UpdateBillboards() __asm__("UpdateBillboards__16TUnk7F1DC898Beam");
    void Fire(TVector4 *a_pTarget, TVector4 *a_pSource) __asm__("Fire__16TUnk7F1DC898BeamRC8TVector4T1");

    static TUnk80195D40 *ms_pSingleton __asm__("_t10TSingleton1Z14AShadowManager.ms_pSingleton");

    ANTCharEntity *m_pOwner; // 0x0: set to the enclosing character
    TUINT8 m_aUnk04[0x68];   // 0x4..0x6B
    TINT m_iUnk6C;           // 0x6C
    TUINT8 m_aUnk70[0x30];   // 0x70..0x9F
};

#endif
