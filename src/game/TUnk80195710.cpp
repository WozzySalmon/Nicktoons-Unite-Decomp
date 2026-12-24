// Unit 0x7F039DC4-0x7F03AE0C: TUnk80195710.
#include <new>
#include "game/ASoundManager.h"
#include "game/AApplication.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195710.h"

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

// The sound manager's memory blocks (the sound block is the second).
extern TMemory::MemBlock *g_pUnk800E86D0[3] __asm__("lbl_800E86D0");

// The music commands (their create functions are the manager's
// Play, FadeOut and SetPausedOverTime, the constructors inline).

// Type 1: fades the music out and stops it.
class TUnk80195710FadeOut : public TUnk80195710Command {
public:
    TUnk80195710FadeOut(TUnk80195710 *a_pManager, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_fDuration = a_fDuration;
        m_fTimeLeft = a_fDuration;
    }
    virtual ~TUnk80195710FadeOut() {}
    virtual TINT GetType() { return 1; }
    virtual void Start() {}
    virtual TBOOL Update(TFLOAT a_fDeltaTime)
    {
        if (m_fDuration <= 0.0f) {
            m_pManager->StopTrack();
            return TTRUE;
        }
        if (m_pManager->IsPlaying() == 0)
            return TTRUE;
        m_fTimeLeft -= a_fDeltaTime;
        if (m_fTimeLeft > 0.0f) {
            m_pManager->SetTrackVolume(m_fTimeLeft / m_fDuration);
            return TFALSE;
        }
        m_pManager->StopTrack();
        return TTRUE;
    }

    TFLOAT m_fTimeLeft; // 0xC
    TFLOAT m_fDuration; // 0x10
};

// Type 0: starts a track and fades it in over m_fDuration.
class TUnk80195710Play : public TUnk80195710Command {
public:
    TUnk80195710Play(TUnk80195710 *a_pManager, TINT a_iTrack, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_iTrack = a_iTrack;
        m_fElapsed = 0.0f;
        m_fDuration = a_fDuration;
    }
    virtual ~TUnk80195710Play() {}
    virtual TINT GetType() { return 0; }
    virtual TINT GetTrack() { return m_iTrack; }
    virtual void Start()
    {
        m_pManager->StopTrack();
        m_pManager->StartTrack(m_iTrack);
        if (m_fDuration <= 0.0f) {
            m_pManager->SetTrackVolume(1.0f);
            return;
        }
        m_pManager->SetTrackVolume(0.0f);
    }
    virtual TBOOL Update(TFLOAT a_fDeltaTime)
    {
        TBOOL bDone = TTRUE;
        if (m_fDuration <= 0.0f)
            return bDone;
        if (m_pManager->IsPlaying() == 0)
            return bDone;
        m_fElapsed += a_fDeltaTime;
        if (m_fElapsed < m_fDuration) {
            m_pManager->SetTrackVolume(m_fElapsed / m_fDuration);
            bDone = TFALSE;
            return bDone;
        }
        m_pManager->SetTrackVolume(1.0f);
        return bDone;
    }

    TINT m_iTrack;      // 0xC
    TFLOAT m_fElapsed;  // 0x10
    TFLOAT m_fDuration; // 0x14
};

// Type 2: fades the music out and pauses it.
class TUnk80195710Pause : public TUnk80195710Command {
public:
    TUnk80195710Pause(TUnk80195710 *a_pManager, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_fTimeLeft = a_fDuration;
        m_fDuration = a_fDuration;
    }
    virtual ~TUnk80195710Pause() {}
    virtual TINT GetType() { return 2; }
    virtual void Start() {}
    virtual TBOOL Update(TFLOAT a_fDeltaTime)
    {
        if (m_pManager->IsPlaying() == 0 || m_pManager->IsPaused() == 1)
            return TTRUE;
        if (m_fDuration <= 0.0f) {
            m_pManager->SetPaused(1);
            return TTRUE;
        }
        if (m_pManager->IsPlaying() == 0)
            return TTRUE;
        m_fTimeLeft -= a_fDeltaTime;
        if (m_fTimeLeft > 0.0f) {
            m_pManager->SetTrackVolume(m_fTimeLeft / m_fDuration);
            return TFALSE;
        }
        m_pManager->SetPaused(1);
        return TTRUE;
    }

    TFLOAT m_fTimeLeft; // 0xC
    TFLOAT m_fDuration; // 0x10
};

// Type 3: resumes the music with a fade in.
class TUnk80195710Resume : public TUnk80195710Command {
public:
    TUnk80195710Resume(TUnk80195710 *a_pManager, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_fElapsed = 0.0f;
        m_fDuration = a_fDuration;
    }
    virtual ~TUnk80195710Resume() {}
    virtual TINT GetType() { return 3; }
    virtual void Start()
    {
        if (m_pManager->IsPlaying() != 0) {
            m_pManager->SetPaused(0);
            if (m_fDuration <= 0.0f) {
                m_pManager->SetTrackVolume(1.0f);
                return;
            }
            m_pManager->SetTrackVolume(0.0f);
        }
    }
    virtual TBOOL Update(TFLOAT a_fDeltaTime)
    {
        TBOOL bDone = TTRUE;
        if (m_pManager->IsPlaying() == 0)
            return bDone;
        if (m_fDuration <= 0.0f)
            return bDone;
        if (m_pManager->IsPlaying() == 0)
            return bDone;
        m_fElapsed += a_fDeltaTime;
        if (m_fElapsed < m_fDuration) {
            m_pManager->SetTrackVolume(m_fElapsed / m_fDuration);
            bDone = TFALSE;
            return bDone;
        }
        m_pManager->SetTrackVolume(1.0f);
        return bDone;
    }

    TFLOAT m_fElapsed;  // 0xC
    TFLOAT m_fDuration; // 0x10
};

// Type 4: starts a streamed track (a track and two values for the
// sound manager) and fades it in over m_fDuration.
class TUnk80195710Stream : public TUnk80195710Command {
public:
    TUnk80195710Stream(TUnk80195710 *a_pManager, TINT a_iTrack, TINT a_iUnk10, TINT a_iUnk1C, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_iTrack = a_iTrack;
        m_iUnk10 = a_iUnk10;
        m_iUnk1C = a_iUnk1C;
        m_fElapsed = 0.0f;
        m_fDuration = a_fDuration;
    }
    virtual ~TUnk80195710Stream() {}
    virtual TINT GetType() { return 4; }
    virtual TINT GetTrack() { return m_iTrack; }
    virtual void Start()
    {
        m_pManager->StopTrack();
        m_pManager->PlayStreamed(m_iTrack, m_iUnk1C, m_iUnk10);
        if (m_fDuration <= 0.0f) {
            m_pManager->SetTrackVolume(1.0f);
            return;
        }
        m_pManager->SetTrackVolume(0.0f);
    }
    virtual TBOOL Update(TFLOAT a_fDeltaTime)
    {
        TBOOL bDone = TTRUE;
        if (m_fDuration <= 0.0f)
            return bDone;
        if (m_pManager->IsPlaying() == 0)
            return bDone;
        m_fElapsed += a_fDeltaTime;
        if (m_fElapsed < m_fDuration) {
            m_pManager->SetTrackVolume(m_fElapsed / m_fDuration);
            bDone = TFALSE;
            return bDone;
        }
        m_pManager->SetTrackVolume(1.0f);
        return bDone;
    }

    TINT m_iTrack;      // 0xC
    TINT m_iUnk10;      // 0x10
    TFLOAT m_fElapsed;  // 0x14
    TFLOAT m_fDuration; // 0x18
    TINT m_iUnk1C;      // 0x1C
};

TUnk80195710::TUnk80195710()
    : m_iUnk4(-1), m_iUnk8(-1), m_iUnkC(-1), m_fUnk10(0.0f), m_fUnk14(0.0f), m_iUnk18(0), m_pUnk1C(TNULL), m_iUnk20(0)
{
    m_oUnk2C.Reset();
    m_iUnk44 = 1;
}

TUnk80195710::~TUnk80195710()
{
}

// Runs the current command, takes the next one from the queue, and
// restarts the track after a random pause when it has ended.
void TUnk80195710::Update(TFLOAT a_fDeltaTime)
{
    if (m_pUnk1C != TNULL) {
        if (m_pUnk1C->Update(a_fDeltaTime) != 0) {
            delete m_pUnk1C;
            m_pUnk1C = TNULL;
        }
        if (m_pUnk1C == TNULL)
            goto NextCommand;
    } else {
    NextCommand:
        if (!m_oUnk24.IsEmpty()) {
            m_pUnk1C = static_cast<TUnk80195710Command *>(m_oUnk24.PopFront());
            m_pUnk1C->Start();
        }
    }
    switch (m_iUnk18) {
    case 1: {
        TINT iPlaying = ASoundManager::ms_pSingleton->IsCueActive(m_iUnk4);
        if (iPlaying == 0 && m_iUnk44 == 1) {
            TFLOAT fGap = m_fUnk14;
            if (fGap >= 0.0f) {
                m_fUnk10 = fGap * ARandom::ms_pSingleton->m_oRandom.GetFloat();
                m_iUnk18 = 2;
                return;
            }
            m_iUnk18 = iPlaying;
            m_iUnk4 = -1;
            return;
        }
        return;
    }
    case 2:
        m_fUnk10 -= a_fDeltaTime;
        if (m_fUnk10 <= 0.0f)
            Play(m_iUnk8, 1.0f, 30.0f);
        break;
    case 0:
        break;
    }
}

void TUnk80195710::HoldCommands(TINT a_iHold)
{
    if (a_iHold != 0) {
        m_iUnk20 = 1;
        return;
    }
    if (m_iUnk20 != 0) {
        m_iUnk20 = a_iHold;
        while (!m_oUnk28.IsEmpty())
            m_oUnk24.PushBack(m_oUnk28.PopFront());
    }
}

void TUnk80195710::QueueCommand(TUnk80195710Command *a_pCommand)
{
    if (m_iUnk20 != 0)
        m_oUnk28.PushBack(a_pCommand);
    else
        m_oUnk24.PushBack(a_pCommand);
}

void TUnk80195710::DeleteCommands()
{
    T2SList<TUnk80195710Command> *pList = &m_oUnk24;
    while (!pList->IsEmpty()) {
        TUnk80195710Command *pCommand = static_cast<TUnk80195710Command *>(pList->PopFront());
        delete pCommand;
    }
    pList = &m_oUnk28;
    while (!pList->IsEmpty()) {
        TUnk80195710Command *pCommand = static_cast<TUnk80195710Command *>(pList->PopFront());
        delete pCommand;
    }
    delete m_pUnk1C;
    m_pUnk1C = TNULL;
}

void TUnk80195710::Play(TINT a_iUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    m_fUnk14 = a_fUnk2;
    m_iUnk8 = a_iUnk;
    QueueCommand(new (g_pUnk800E86D0[0]) TUnk80195710Play(this, a_iUnk, a_fUnk1));
}

void TUnk80195710::UnkStripped0(TINT a_iTrack, TINT a_iUnk10, TINT a_iUnk1C, TFLOAT a_fDuration)
{
    QueueCommand(new (g_pUnk800E86D0[0]) TUnk80195710Stream(this, a_iTrack, a_iUnk10, a_iUnk1C, a_fDuration));
}

void TUnk80195710::FadeOut(TFLOAT a_fUnk)
{
    QueueCommand(new (g_pUnk800E86D0[0]) TUnk80195710FadeOut(this, a_fUnk));
}

void TUnk80195710::SetPausedOverTime(TINT a_iUnk, TFLOAT a_fUnk)
{
    if (a_iUnk != 0)
        QueueCommand(new (g_pUnk800E86D0[0]) TUnk80195710Pause(this, a_fUnk));
    else
        QueueCommand(new (g_pUnk800E86D0[0]) TUnk80195710Resume(this, a_fUnk));
}

TINT TUnk80195710::IsPaused()
{
    TINT iResult = 0;
    if (m_iUnk18 == 3 || ASoundManager::ms_pSingleton->IsCuePaused(m_iUnk4) != 0)
        iResult = 1;
    return iResult;
}

void TUnk80195710::StopTrack()
{
    if (m_iUnk4 != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iUnk4);
        m_iUnk4 = -1;
        m_iUnk18 = 0;
    }
}

void TUnk80195710::StartTrack(TINT a_iTrack)
{
    m_iUnk4 = ASoundManager::ms_pSingleton->PlayMusic(a_iTrack);
    if (m_iUnk4 != -1)
        m_iUnk18 = 1;
    else
        m_iUnk18 = 0;
}

TFLOAT TUnk80195710::GetMusicVolume()
{
    ASoundManager *pSound = ASoundManager::ms_pSingleton;
    return pSound->GetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"));
}

void TUnk80195710::SetTrackVolume(TFLOAT a_fVolume)
{
    if (IsPlaying() != 0) {
        ASoundManager *pSound = ASoundManager::ms_pSingleton;
        pSound->SetCueVolume(m_iUnk4, a_fVolume * GetMusicVolume());
    }
}

void TUnk80195710::Unk7F03A5C8()
{
    IsPlaying();
}

TBOOL TUnk80195710::IsPlaying()
{
    return m_iUnk4 != -1;
}

// Pauses (a_iPause 1) or unpauses the track.
void TUnk80195710::SetPaused(TINT a_iPause)
{
    if (IsPlaying()) {
        ASoundManager::ms_pSingleton->PauseCue(m_iUnk4, a_iPause);
        m_iUnk18 = a_iPause ? 3 : 1;
    }
}

void TUnk80195710::PlayStreamed(TINT a_iTrack, TINT a_iUnk1, TINT a_iUnk2)
{
    m_iUnk8 = a_iTrack;
    m_iUnk4 = ASoundManager::ms_pSingleton->PlayCueWithOptions(a_iTrack, a_iUnk1, a_iUnk2);
    if (m_iUnk4 != -1)
        m_iUnk18 = 1;
    else
        m_iUnk18 = 0;
}

TBOOL TUnk80195710::IsTrackPlaying(TINT a_iTrack)
{
    TBOOL bPlaying = TFALSE;
    if (m_iUnk4 != -1)
        bPlaying = m_iUnk8 == a_iTrack;
    T2SList<TUnk80195710Command>::Iterator it(m_oUnk24.Begin());
    T2SList<TUnk80195710Command>::Iterator itEnd(m_oUnk24.End());
    while (it != itEnd) {
        if (it->GetType() == 0 && it->GetTrack() == a_iTrack)
            bPlaying = TTRUE;
        it++;
    }
    return bPlaying;
}

void TUnk80195710::Stop()
{
    DeleteCommands();
    StopTrack();
    ASoundManager::ms_pSingleton->Reset();
}

void TUnk80195710::UnkStripped1(TINT a_iTrack, TINT a_iUnk10, TINT a_iUnk1C)
{
    UnkStripped0(a_iTrack, a_iUnk10, a_iUnk1C, 30.0f);
}

// A stand-in for another removed function: it ran a command's destructor
// directly (not through the vtable). The original's command vtable comes
// out with the others before the constants of the inline functions, and
// its destructor first among them, so an out-of-line function there used
// the vtable; the inlined destructor does.
static void UnkStripped2(TUnk80195710Command *a_pCommand) TSTRIPPED;
static void UnkStripped2(TUnk80195710Command *a_pCommand)
{
    a_pCommand->TUnk80195710Command::~TUnk80195710Command();
}
