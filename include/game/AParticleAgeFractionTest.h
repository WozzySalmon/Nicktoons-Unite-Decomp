#ifndef GAME_APARTICLEAGEFRACTIONTEST_H
#define GAME_APARTICLEAGEFRACTIONTEST_H

#include "game/AParticleTest.h"
#include "game/AParticle.h"

// AParticleAgeTest on the particle's age divided by its lifetime (0x10
// bytes): passes particles whose fraction is in [MinAgeFrac, MaxAgeFrac); a
// MaxAgeFrac of -1 (the default) means 1. Its destructor is implicit. The
// code is in src/game/AParticleAgeFractionTest.cpp.
class AParticleAgeFractionTest : public AParticleTest {
    TDECLARE_CLASS();

public:
    AParticleAgeFractionTest();

    virtual void Create(AParticleAffector *a_pAffector, const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
        __asm__("fn_7F237D98");
    virtual TBOOL Test(const AParticle *a_pParticle) __asm__("fn_7F237DE8");
    virtual TFLOAT GetFraction(const AParticle *a_pParticle) __asm__("fn_7F237E44");

    TFLOAT m_fMinAgeFrac; // 0x8: "MinAgeFrac" (required), 0 at first
    TFLOAT m_fMaxAgeFrac; // 0xC: "MaxAgeFrac" (optional), -1 at first
};

#endif
