// Unit 0x7F2402A8-0x7F240314: AGameProgress.
#include <new>
#include "game/AApplication.h"
#include "game/AGameplayData.h"

// A class whose only virtual function is empty (vtable 0x800A8678, one
// slot); nothing in the retail game makes one, so its constructor and size
// are unknown.
class TUnk7F2402A8 {
public:
    virtual void Unk00();
};

void TUnk7F2402A8::Unk00()
{
}

void AGameProgress::Init()
{
    m_aProgress[0] = 0;
    m_aProgress[3] = 0;
    m_aProgress[1] = (TUINT16)AGameplayData::ms_pSingleton->m_pGeneral->m_iLives;
    m_aProgress[2] = 0;
    for (TINT i = 0; i < 16; i++) {
        m_auiWeapons[i] = 3;
        m_auiWeaponTimers[i] = 0;
    }
    m_auiWeapons[0] = 0;
    m_auiWeapons[7] = 0;
    m_auiWeapons[8] = 0;
    m_auiWeapons[12] = 0;
}
