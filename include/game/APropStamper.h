#ifndef GAME_APROPSTAMPER_H
#define GAME_APROPSTAMPER_H

#include "game/AWorldPropAnimated.h"
#include "game/TUnk7F0628F4.h"
#include "toshi/T2DynamicVector.h"

class TUnk7F022F6C;

class APropStamper : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    struct TUnk1B8 {
        ANTWorldEntity *m_pUnk0; // 0x0
        TUINT8 m_aUnk4[0xC];     // 0x4
        TVector4 m_vUnk10;       // 0x10
        TFLOAT m_fUnk20;         // 0x20
        TUINT8 m_aUnk24[0xC];    // 0x24
    };

    APropStamper();
    virtual ~APropStamper();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties); // slot 34
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43
    virtual void Unk7F082B04(const TVector4 &a_rcColour); // slot 66

    void Unk7F138FF8();
    TINT Unk7F139284(const char *a_pName);
    void Unk7F1392E8(TFLOAT a_fDeltaTime);
    void Unk7F139414();
    void Unk7F139444();

    TINT m_iUnk170;                                        // 0x170
    TINT m_iUnk174;                                        // 0x174
    TFLOAT m_fUnk178;                                      // 0x178
    TFLOAT m_fUnk17C;                                      // 0x17C
    TUnk7F022F6C *m_pUnk180;                               // 0x180
    TUnk7F022F6C *m_pUnk184;                               // 0x184
    TUINT8 m_aUnk188[0x8];                                 // 0x188
    TVector4 m_vUnk190;                                    // 0x190
    T2DynamicVector<ANTWorldEntity *> m_oUnk1A0;            // 0x1A0
    T2DynamicVector<TUnk1B8> m_oUnk1B8;                     // 0x1B8
    TUnk7F0628F4 m_oUnk1D0;                                 // 0x1D0
    TINT m_iUnk200;                                         // 0x200
    TUINT8 m_aUnk204[0xC];                                  // 0x204
    TVector4 m_vUnk210;                                     // 0x210
    TFLOAT m_fUnk220;                                       // 0x220
    TFLOAT m_fUnk224;                                       // 0x224
    TINT m_iUnk228;                                         // 0x228
    TFLOAT m_fUnk22C;                                       // 0x22C
    TFLOAT m_fUnk230;                                       // 0x230
    TUINT8 m_aUnk234[0xC];                                  // 0x234
};

template <> void T2DynamicVector<APropStamper::TUnk1B8>::Clear();
template <> TINT T2DynamicVector<APropStamper::TUnk1B8>::Size() const;
template <> T2DynamicVector<APropStamper::TUnk1B8>::Iterator T2DynamicVector<APropStamper::TUnk1B8>::Begin();
template <> T2DynamicVector<APropStamper::TUnk1B8>::Iterator T2DynamicVector<APropStamper::TUnk1B8>::End();
template <> T2DynamicVector<APropStamper::TUnk1B8>::Iterator T2DynamicVector<APropStamper::TUnk1B8>::Find(const APropStamper::TUnk1B8 &a_rValue);
template <> T2DynamicVector<APropStamper::TUnk1B8>::Iterator T2DynamicVector<APropStamper::TUnk1B8>::Erase(const Iterator &a_rIterator);

#endif
