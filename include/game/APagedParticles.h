#ifndef GAME_APAGEDPARTICLES_H
#define GAME_APAGEDPARTICLES_H

#include "game/AParticleSystemBase.h"
#include "game/TPagedArrayBlocks.h"

class APagedParticles : public AParticleSystemBase {
public:
    APagedParticles();
    virtual ~APagedParticles();
    virtual void SetCount(TINT a_iCount);   // slot 6
    virtual void Unk7F2220E0(TFLOAT a_fA, TFLOAT a_fB) // slot 8
    {
        m_fEndSize = a_fA;
        m_fStartSize = a_fB;
    }
    virtual void InitParticles(); // slot 12: pure in the base
    virtual void Reset();                   // slot 13
    virtual TBOOL Update(TFLOAT a_fDeltaTime);
    virtual void Render();

private:
    void AllocatePages() TSTRIPPED;

public:
    TUnkVec4Pages m_oPositions;   // 0x30
    TUnkFloatPages m_oAges;       // 0x40
    TUnkColourPages m_oColours;   // 0x50
    TFLOAT m_fAgeSpeed;              // 0x60
    TFLOAT m_fStartSize;              // 0x64
    TFLOAT m_fEndSize;              // 0x68
    TINT m_iUnk6C;                // 0x6C
};

#endif
