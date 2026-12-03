// Unit 0x7F037D6C-0x7F042AD0: the sound manager, ASoundManager
// (include/game/ASoundManager.h), after some GUI elements that have no
// constructor of their own. The GUI elements and the functions not
// written yet are still the original's code. The class's create functions
// stay the original's too, until its constructor is written.
#include <new>
#include "game/ASoundManager.h"
#include "game/AApplication.h"
#include "toshi/TKernelInterface.h"

// FMOD and the OS, which this unit calls (their names are unknown).
extern "C" {
TINT fn_80028688(TINT);
void fn_800286F0(TINT);
void fn_8001A088(TINT);
void fn_7F2D7938(TINT);
void fn_7F2D75BC(void);
void fn_7F2DA7A0(TINT, TINT);
void fn_7F2D4C64(void *, TINT, TINT, TINT, TINT);
TINT fn_7F2D6EB0(TINT, TINT, TINT);
void fn_7F2DA7D8(void);
void fn_7F2E0BFC(TINT);
void fn_7F2D7CA4(TFLOAT);
void fn_7F2D7D34(TFLOAT);
void fn_7F2D7C44(TFLOAT);
}

TDEFINE_CLASS_EXTERN(ASoundManager, TTask, 0x10000, 16);

// Plays front-end sound a_iSound at full volume.
TINT ASoundManager::Unk7F03CBE8(TINT a_iSound)
{
    return Unk7F03CCBC(a_iSound, 0, -1, -2, -1, 1.0f, 0.0f);
}

TINT ASoundManager::Unk7F03CC28(TINT a_iSound, TSoundExtra a_oExtra)
{
    return Unk7F03CC8C(a_iSound, 0, a_oExtra, 1.0f, 0.0f);
}

TINT ASoundManager::Unk7F03CC8C(TINT a_iSound, TINT a_i0, TSoundExtra a_oExtra, TFLOAT a_fVolume, TFLOAT a_fPitch)
{
    return Unk7F03CCBC(a_iSound, a_i0, a_oExtra.m_i1, a_oExtra.m_i2, a_oExtra.m_i3, a_fVolume, a_fPitch);
}

void ASoundManager::Unk7F03D078(TINT a_iSound)
{
    Unk7F03D0A0(a_iSound, 0.0f);
}

void ASoundManager::Unk7F03D2F4(TINT a_iSound, TFLOAT a_fVolume)
{
    Unk7F03D31C(a_iSound, a_fVolume, 0.0f);
}

void ASoundManager::Unk7F03D768(TINT a_iSound, TFLOAT a_fPitch)
{
    Unk7F03D790(a_iSound, a_fPitch, 0.0f);
}

TFLOAT ASoundManager::Unk7F03D8EC(TINT a_iId)
{
    ASoundVoice *pVoices = m_aVoices;
    ASoundVoice *pVoice = &pVoices[a_iId];
    TFLOAT fPitch = 1.0f;
    if (a_iId == -1)
        return fPitch;
    if (pVoice->m_fUnk14 <= 0.0f)
        return fPitch;
    return pVoice->m_fPitch;
}

void ASoundManager::Unk7F03DCB8(TBOOL a_bOn)
{
    m_iUnkAAF10 = a_bOn;
    if (a_bOn == 0) {
        for (TINT i = 0; i < 128; i++)
            Unk7F03D2F4(i, 1.0f);
    }
}

TINT ASoundManager::Unk7F03E3D0(TINT a_iSound)
{
    if (a_iSound == -1)
        return 0;
    ASoundVoice *pVoices = m_aVoices;
    return pVoices[a_iSound].m_iUnk8;
}

TBOOL ASoundManager::Unk7F03E3B8()
{
    return ms_iUnk80195738 > 0;
}

// The index of the sound called a_rName, or -1.
TINT ASoundManager::Unk7F03CA00(const TPString8 &a_rName)
{
    TINT iSound = -1;
    NameMap::Iterator it = m_oNameMap.Find(a_rName);
    NameMap::Iterator oEnd = m_oNameMap.End();
    if (it != oEnd)
        iSound = it->m_Second;
    return iSound;
}

TFLOAT ASoundManager::Unk7F03D688(const TPString8 &a_rName)
{
    TFLOAT fVolume = 0.0f;
    NameMap::Iterator it = m_oGroupMap.Find(a_rName);
    NameMap::Iterator oEnd = m_oGroupMap.End();
    if (it != oEnd) {
        ASoundGroup *pGroups = m_aGroups;
        fVolume = pGroups[it->m_Second].m_fVolume;
    }
    return fVolume;
}

TINT ASoundManager::Unk7F03E370(TINT a_iSound)
{
    TINT iResult = 0;
    if (a_iSound != -1) {
        ASoundVoice *pVoices = m_aVoices;
        ASoundVoice *pVoice = &pVoices[a_iSound];
        if (pVoice->m_pSound != 0)
            iResult = pVoice->m_fUnk1C > 0.0f;
    }
    return iResult;
}

// Sets the music mode (2 is the menu music).
void ASoundManager::Unk7F03FD24(TINT a_iMode)
{
    m_iMusicMode = a_iMode;
    fn_7F2D7938(a_iMode);
    g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0.Unk7F2408F0(a_iMode);
    if (a_iMode == 2)
        fn_8001A088(0);
    else
        fn_8001A088(1);
}

void ASoundManager::Unk7F03FD90()
{
    fn_7F2D75BC();
    TFree(m_pUnkAAF58);
    fn_800286F0(0);
}

// Sets FMOD up with its buffers.
TBOOL ASoundManager::Unk7F03FC54()
{
    m_iUnkAAF4C = 0x300000;
    m_iUnkAAF50 = fn_80028688(m_iUnkAAF4C);
    fn_7F2DA7A0(m_iUnkAAF50, m_iUnkAAF4C);
    m_iUnkAAF54 = 0xBE000;
    m_pUnkAAF58 = TMalloc(m_iUnkAAF54, TNULL, TNULL, -1);
    fn_7F2D4C64(m_pUnkAAF58, m_iUnkAAF54, 0, 0, 0);
    if (fn_7F2D6EB0(0x7D1C, 0, 0) != 0) {
        fn_7F2DA7D8();
        fn_7F2E0BFC(0x5DC);
        fn_7F2D7CA4(1.0f);
        fn_7F2D7D34(1.0f);
        fn_7F2D7C44(1.0f);
        return TTRUE;
    }
    return TFALSE;
}

void ASoundManager::OnDestroy()
{
    m_oListener.Disconnect();
}

void ASoundManager::Unk15(TBOOL a_bUnk)
{
    Unk7F03E1AC(a_bUnk ^ 1);
}

void ASoundManager::OnDeactivate()
{
}

TBOOL ASoundManager::Unk7F03B770(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    static_cast<ASoundManager *>(a_pCaller)->Unk7F03E1AC(*static_cast<TINT *>(a_pData));
    return TTRUE;
}

void ASoundManager::OnChildDied(TClass *a_pClass, TTask *a_pDeletedTask)
{
}

TBOOL ASoundManager::OnCreate()
{
    if (Unk7F03FC54() == 1) {
        for (TINT iSound = 0x293; iSound < 0x2B3; iSound++)
            m_oUnkA8E18.Push(iSound);
    }
    m_oListener.Connect(&g_pKernel->m_oEmitter, this, Unk7F03B770, 0);
    return TTRUE;
}
