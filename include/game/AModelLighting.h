#ifndef GAME_AMODELLIGHTING_H
#define GAME_AMODELLIGHTING_H

#include "toshi/Defines.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"

class ASkinRenderData;
class TUnk7F054460;

// The 0x20-byte camera description filled by AModelLight::SetUp.
class AModelLight {
public:
    AModelLight() {}
    void SetUp(TINT a_iKind, TFLOAT a_fRange, const TVector4 &a_rVec,
                     TUINT8 a_ucUnk14, TUINT8 a_ucUnk15, TUINT8 a_ucUnk16);
    // Blends the record's colour (0x14) with the global colour at
    // g_pLightingData + 0x1C by the distance a_fDistance: all the record's
    // colour up to half its range (0x10), fading to the global colour at
    // the full range. a_rPos isn't used.
    void GetColourAt(const TVector4 &a_rPos, TFLOAT a_fDistance, TUINT8 &a_ruRed, TUINT8 &a_ruGreen,
                     TUINT8 &a_ruBlue);
    void BlendWithGlobal(const TVector4 &a_rVec, TFLOAT a_fUnk, TUINT8 &a_ruc0, TUINT8 &a_ruc1,
                     TUINT8 &a_ruc2, TVector4 &a_rOut);

    TVector4 m_vPosition;   // 0x0
    TFLOAT m_fRange;    // 0x10
    TUINT8 m_aUnk14[4]; // 0x14
    TINT m_iKind;      // 0x18
    TUINT8 m_aUnk1C[4]; // 0x1C
};

// The split-screen viewfinder (0x24 bytes), whose one instance is in
// 0x80195844 (TSingleton's ms_pSingleton). It is made by the model manager
// (AModelManager::AModelManager) and deleted through AModelLighting::Destruct.
class AModel;
class AModelLighting : public TSingleton<AModelLighting> {
public:
    AModelLighting(TINT a_iMaxColours, TINT a_iMaxLights);
    void Destruct(TINT a_iUnk);
    void AddLight(TINT a_iParticle, TFLOAT a_fEntity, const TVector4 &a_rVec,
                     TUINT8 a_ucUnk1, TUINT8 a_ucVec, TUINT8 a_ucUnk3);
    void ClearLights();
    void UpdateModels();
    void LightInstance(class AModelInstance *a_pObject);
    static void LightModelCallback(AModel *a_pModel);

    TINT m_iMaxColours;      // 0x4
    TINT m_iMaxLights;      // 0x8
    TINT m_iUnk0C;      // 0xC
    TVector4 *m_pLightColours; // 0x10
    TUnk7F054460 *m_pUnk14; // 0x14
    TFLOAT m_fUnk18;    // 0x18
    AModelLight *m_pLights; // 0x1C
    TINT m_iNumLights;      // 0x20
};

#endif
