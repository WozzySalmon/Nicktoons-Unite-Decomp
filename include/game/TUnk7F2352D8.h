#ifndef GAME_TUNK7F2352D8_H
#define GAME_TUNK7F2352D8_H

class TMatrix44;

// A listener kept by the object at AParticleEmitterType+0xE0. Its vtable's
// seventh slot is called with a render matrix for each particle. The code
// that calls it is in game/AParticleEmitterMesh.cpp.
class TUnk7F2352D8 {
public:
    virtual void Unk0() = 0;
    virtual void Unk1() = 0;
    virtual void Unk2() = 0;
    virtual void Unk3() = 0;
    virtual void Unk4() = 0;
    virtual void Unk5() = 0;
    virtual void Unk6(const TMatrix44 &a_rMatrix) = 0;
};

#endif
