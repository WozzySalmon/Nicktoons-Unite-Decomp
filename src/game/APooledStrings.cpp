// Unit 0x7F045B60-0x7F045BDC: registers 476 pooled strings (property and
// class names, sorted) with the string pool at startup. Its data is split
// into the unit too: the table (.data 0x800B7098), its strings (.rodata
// 0x8004A46C) and the initialiser object (.bss 0x800E8F54).

#include <new>
#include "toshi/TPString8.h"

// The pooled strings, in .sbss. Defined somewhere else for now: this unit's
// .sbss isn't split (no .dtors here, so they have no destructor where they are
// defined). Names with a dot (class statics) are declared under a label.
extern TPString8 g_strAABBDimensions;
extern TPString8 g_strANickToonsIngameDebugState;
extern TPString8 g_strANickToonsIngameState;
extern TPString8 g_strAParticleSystemGeneric;
extern TPString8 g_strAdditive;
extern TPString8 g_strAffector;
extern TPString8 g_strAffectsPrimary;
extern TPString8 g_strAffectsSecondary;
extern TPString8 g_strAll;
extern TPString8 g_strAlpha;
extern TPString8 g_strAnimObjTypes;
extern TPString8 g_strAnimatableObjectType;
extern TPString8 g_strAnimateUVs;
extern TPString8 g_strAnimation;
extern TPString8 g_strAxis;
extern TPString8 g_strBackground;
extern TPString8 g_strBillboard;
extern TPString8 g_strBlasterAttach;
extern TPString8 g_strBlasterDetach;
extern TPString8 g_strBlendMode;
extern TPString8 g_strPooledBone;
extern TPString8 g_strBoneName;
extern TPString8 g_strBreakPoint;
extern TPString8 g_strBreakpoint;
extern TPString8 g_strBubbleBomb;
extern TPString8 g_strCanBeCulled;
extern TPString8 g_strChargeShield;
extern TPString8 g_strClass;
extern TPString8 g_strClassName;
extern TPString8 g_strColour;
extern TPString8 g_strConeHalfAngle;
extern TPString8 g_strCullWhenClipping;
extern TPString8 g_strDeactivateShield;
extern TPString8 g_strDefaultBlendInTime;
extern TPString8 g_strDefaultBlendOutTime;
extern TPString8 g_strDefaultFinishType;
extern TPString8 g_strDefaultSpeed;
extern TPString8 g_strDefaultWeight;
extern TPString8 g_strDialogInputMap;
extern TPString8 g_strDisableAmbientEffect;
extern TPString8 g_strDoodleBob;
extern TPString8 g_strPooledDoubleSided;
extern TPString8 g_strEffect;
extern TPString8 g_strEmitEndTime;
extern TPString8 g_strEmitFromCenter;
extern TPString8 g_strEmitRate;
extern TPString8 g_strEmitStartTime;
extern TPString8 g_strEmitStrategy;
extern TPString8 g_strEmitterType;
extern TPString8 g_strEndOfAnim;
extern TPString8 g_strExportedName;
extern TPString8 g_strField;
extern TPString8 g_strFireBlaster;
extern TPString8 g_strFireBubbles;
extern TPString8 g_strFireFreezeRay;
extern TPString8 g_strFirePoofer;
extern TPString8 g_strFireShrinker;
extern TPString8 g_strFlinch;
extern TPString8 g_strForce;
extern TPString8 g_strForceVariance;
extern TPString8 g_strForceVector;
extern TPString8 g_strGhostBlast;
extern TPString8 g_strGravity;
extern TPString8 g_strHalfAngle;
extern TPString8 g_strHeight;
extern TPString8 g_strHit;
extern TPString8 g_strImpactEnd;
extern TPString8 g_strImpactStart;
extern TPString8 g_strInclude;
extern TPString8 g_strInheritAngVel;
extern TPString8 g_strInheritDir;
extern TPString8 g_strInheritPosVel;
extern TPString8 g_strInitAlpha;
extern TPString8 g_strInstant;
extern TPString8 g_strInteraction;
extern TPString8 g_strInterpolateMode;
extern TPString8 g_strInwardVelocity;
extern TPString8 g_strLength;
extern TPString8 g_strLevelUpDialogInputMap;
extern TPString8 g_strLoop;
extern TPString8 g_strLoopUVs;
extern TPString8 g_strMagnitude;
extern TPString8 g_strMaterialName;
extern TPString8 g_strMaterialUVIndex;
extern TPString8 g_strMaxAge;
extern TPString8 g_strMaxAgeFrac;
extern TPString8 g_strMaxEmitCount;
extern TPString8 g_strMaxSpeed;
extern TPString8 g_strMessage;
extern TPString8 g_strMinAge;
extern TPString8 g_strMinAgeFrac;
extern TPString8 g_strMode;
extern TPString8 g_strModel;
extern TPString8 g_strModulate;
extern TPString8 g_strName;
extern TPString8 g_strPooledNamedAnimation;
extern TPString8 g_strNamedAnimationSet;
extern TPString8 g_strNumToPool;
extern TPString8 g_strNumToPreEmit;
extern TPString8 g_strOpaque;
extern TPString8 g_strOvershadowIcon;
extern TPString8 g_strParkManager;
extern TPString8 g_strParticleInitAngle;
extern TPString8 g_strParticleInitAngularSpeed;
extern TPString8 g_strParticleInitColour;
extern TPString8 g_strParticleInitSpeed;
extern TPString8 g_strParticleLifeTime;
extern TPString8 g_strParticleMaterial;
extern TPString8 g_strParticleSize;
extern TPString8 g_strPassFraction;
extern TPString8 g_strPlayAnimation;
extern TPString8 g_strPosition;
extern TPString8 g_strPowerUpName;
extern TPString8 g_strPowerUpTime;
extern TPString8 g_strRadius;
extern TPString8 g_strRate;
extern TPString8 g_strReleaseGhostFist;
extern TPString8 g_strRender;
extern TPString8 g_strShadow;
extern TPString8 g_strSlam;
extern TPString8 g_strSlide;
extern TPString8 g_strSlowTime;
extern TPString8 g_strSound;
extern TPString8 g_strSpawnType;
extern TPString8 g_strSpeed;
extern TPString8 g_strSpin;
extern TPString8 g_strPooledSprite;
extern TPString8 g_strStart;
extern TPString8 g_strStartFiring;
extern TPString8 g_strStatic;
extern TPString8 g_strStop;
extern TPString8 g_strStopFiring;
extern TPString8 g_strStopSlowTime;
extern TPString8 g_strSubtractive;
extern TPString8 g_strSummon;
extern TPString8 g_strSyncToEmitterPos;
extern TPString8 g_strTarget;
extern TPString8 g_strTargetDelay;
extern TPString8 g_strTargetDuration;
extern TPString8 g_strTargetRadius;
extern TPString8 g_strTargetRelHeight;
extern TPString8 g_strTargetSize;
extern TPString8 g_strTargetXZDist;
extern TPString8 g_strTest;
extern TPString8 g_strTextureFileName;
extern TPString8 g_strThis;
extern TPString8 g_strTime;
extern TPString8 g_strTimmyHealBox;
extern TPString8 g_strTranslucent;
extern TPString8 g_strType;
extern TPString8 g_strUV;
extern TPString8 g_strUVFramesPerSecond;
extern TPString8 g_strVoice;
extern TPString8 g_strWidth;
extern TPString8 g_strAbilityPodChargeDp;
extern TPString8 g_strAbilityPodChargeJn;
extern TPString8 g_strAbilityPodChargeSb;
extern TPString8 g_strAbilityPodChargeTt;
extern TPString8 g_strAbilityPodGasCloseDp;
extern TPString8 g_strAbilityPodGasCloseJn;
extern TPString8 g_strAbilityPodGasCloseSb;
extern TPString8 g_strAbilityPodGasCloseTt;
extern TPString8 g_strAbilityPodGasCloudDp;
extern TPString8 g_strAbilityPodGasCloudJn;
extern TPString8 g_strAbilityPodGasCloudSb;
extern TPString8 g_strAbilityPodGasCloudTt;
extern TPString8 g_strAbilityPodGlowShadow;
extern TPString8 g_strAirBlastGround;
extern TPString8 g_strAirPuff;
extern TPString8 g_strAirPuffFreeze;
extern TPString8 g_strAirPuffFreezeHit;
extern TPString8 g_strAirPuffMoving;
extern TPString8 g_strAirPuffMovingBig;
extern TPString8 g_strAirRing;
extern TPString8 g_strAirTrail;
extern TPString8 g_strAirVortex;
extern TPString8 g_strAmbientBubbles;
extern TPString8 g_strAnim;
extern TPString8 g_strAnimBounce;
extern TPString8 g_strAnimClose;
extern TPString8 g_strAnimDefault;
extern TPString8 g_strAnimIdle;
extern TPString8 g_strAnimJump;
extern TPString8 g_strAnimLoop;
extern TPString8 g_strAnimMain;
extern TPString8 g_strAnimMove;
extern TPString8 g_strAnimOff;
extern TPString8 g_strAnimOn;
extern TPString8 g_strAnimOpen;
extern TPString8 g_strAnimShake;
extern TPString8 g_strAnimStamp;
extern TPString8 g_strAwaken;
extern TPString8 g_strBob;
extern TPString8 g_strBobPaperplane;
extern TPString8 g_strBobcs;
extern TPString8 g_strBubble;
extern TPString8 g_strBubbleBombCharged;
extern TPString8 g_strBubbleBombExplosion;
extern TPString8 g_strBubbleTrail;
extern TPString8 g_strBubbles;
extern TPString8 g_strBubblesShield;
extern TPString8 pstr_GenCalamitous1 __asm__("_20APropShieldGenerator.ms_strGenCalamitous1");
extern TPString8 pstr_GenCalamitous2 __asm__("_20APropShieldGenerator.ms_strGenCalamitous2");
extern TPString8 pstr_GenCrocker1 __asm__("_20APropShieldGenerator.ms_strGenCrocker1");
extern TPString8 pstr_GenCrocker2 __asm__("_20APropShieldGenerator.ms_strGenCrocker2");
extern TPString8 pstr_GenPlankton1 __asm__("_20APropShieldGenerator.ms_strGenPlankton1");
extern TPString8 pstr_GenPlankton2 __asm__("_20APropShieldGenerator.ms_strGenPlankton2");
extern TPString8 g_strChained;
extern TPString8 g_strChainedStruggle;
extern TPString8 g_strCharge1;
extern TPString8 g_strCharge2;
extern TPString8 g_strCleftDecal;
extern TPString8 g_strCleftguyFragments;
extern TPString8 g_strCrockerbazookatrail;
extern TPString8 g_strCrockerexplodeDustring;
extern TPString8 g_strCrockerexplodeGround;
extern TPString8 g_strCrockerfootFire;
extern TPString8 g_strCrockerimplodeRing;
extern TPString8 g_strCrockerimplodeSphere;
extern TPString8 g_strCrockerspawnFiringglow;
extern TPString8 g_strCrockerstarseeker;
extern TPString8 g_strCrockerstarseekerExplosion;
extern TPString8 g_strCrockerstarseekerFiringglow;
extern TPString8 g_strCrockerstarseekerPuff;
extern TPString8 g_strCrockerstarseekerTrail;
extern TPString8 g_strCrockertoyzapFiringglow;
extern TPString8 g_strDanny;
extern TPString8 g_strDannycs;
extern TPString8 g_strDdtrooperExplodeDark;
extern TPString8 g_strDdtrooperExplodeLight;
extern TPString8 g_strDdtrooperFiringglow;
extern TPString8 g_strDdtrooperTrail;
extern TPString8 g_strDeath;
extern TPString8 g_strDeathIdle;
extern TPString8 g_strDeathStart;
extern TPString8 g_strDoor;
extern TPString8 g_strDoubleDuplicate;
extern TPString8 g_strDoubledupe;
extern TPString8 g_strDripWater;
extern TPString8 g_strDropglowMegahealth;
extern TPString8 g_strDustPuff;
extern TPString8 g_strDustRing;
extern TPString8 g_strDustRingVlad;
extern TPString8 g_strDustSkid;
extern TPString8 g_strEmpty;
extern TPString8 g_strEnemySpawn;
extern TPString8 g_strExplosionBarrel;
extern TPString8 g_strExplosionFairy;
extern TPString8 g_strExplosionGlass;
extern TPString8 g_strExplosionSparks;
extern TPString8 g_strExplosionSparksGreen;
extern TPString8 g_strExplosionSparksRed;
extern TPString8 g_strExplosionVlad;
extern TPString8 g_strExplosionWater;
extern TPString8 g_strFacing;
extern TPString8 g_strFastMissile;
extern TPString8 g_strFentonpunch1;
extern TPString8 g_strFentonpunch2;
extern TPString8 g_strFentonpunch3;
extern TPString8 g_strFireTorch;
extern TPString8 g_strFlare;
extern TPString8 g_strFlareExplosion;
extern TPString8 g_strFlareFlash;
extern TPString8 g_strFlareSmoke;
extern TPString8 g_strFlareTrail;
extern TPString8 g_strFlash;
extern TPString8 g_strFlashPickupCommon;
extern TPString8 g_strFlashPickupHealth;
extern TPString8 g_strFlashPickupMisc;
extern TPString8 g_strFlashPickupPower;
extern TPString8 g_strFlashPickupToken;
extern TPString8 g_strFlashSparks;
extern TPString8 g_strFleabotBall;
extern TPString8 g_strFleabotBallTrail;
extern TPString8 g_strFleabotMissile;
extern TPString8 g_strFleabotboss;
extern TPString8 g_strFleabotbossBall;
extern TPString8 g_strFleabotbossBallImpact;
extern TPString8 g_strFleabotbossBallTrail;
extern TPString8 g_strFleabotbossDustJumpdown;
extern TPString8 g_strFleabotbossDustJumpup;
extern TPString8 g_strFleabotbossExplosionSparks;
extern TPString8 g_strFleabotbossRecharge;
extern TPString8 g_strFleeLp;
extern TPString8 g_strFormat;
extern TPString8 g_strFreezeDecal;
extern TPString8 g_strFreezeDecalCentre;
extern TPString8 g_strFxCrockershield;
extern TPString8 g_strFxDdaytroopermissile;
extern TPString8 g_strFxDpshield;
extern TPString8 g_strFxIcecube;
extern TPString8 g_strFxInvulnerabilityshield;
extern TPString8 g_strFxJnshield;
extern TPString8 g_strFxLaserpulseeye;
extern TPString8 g_strFxPhasesoldiercharge;
extern TPString8 g_strFxPlanktonshield;
extern TPString8 g_strFxSbshield;
extern TPString8 g_strFxTtshield;
extern TPString8 g_strFxVladchargemissile;
extern TPString8 g_strFxVladshield;
extern TPString8 g_strFxWalkershield;
extern TPString8 g_strFxWalkershockwave;
extern TPString8 g_strGeneratorSparks;
extern TPString8 g_strGhostBlastFlash;
extern TPString8 g_strGhostDeath;
extern TPString8 g_strGhostFistChargeup;
extern TPString8 g_strGhostFistFire;
extern TPString8 g_strGhostfistStartrail;
extern TPString8 g_strGhostfistStartrailcharged;
extern TPString8 g_strGiantclam;
extern TPString8 g_strGiantclamRumble;
extern TPString8 g_strGiantclamSnap;
extern TPString8 g_strGiantclamSpit;
extern TPString8 g_strGloveSnowflake;
extern TPString8 g_strGlow;
extern TPString8 g_strGruntBall;
extern TPString8 g_strGruntBallTrail;
extern TPString8 g_strHarvesterCannonExplosion;
extern TPString8 g_strHarvesterCraterBubbles;
extern TPString8 g_strHarvesterWaterCannon;
extern TPString8 g_strHeadStars;
extern TPString8 g_strHeadStarsOrbit;
extern TPString8 g_strHealthmegaorbits;
extern TPString8 g_strIceRing;
extern TPString8 g_strIceShredsFreeze;
extern TPString8 g_strId;
extern TPString8 g_strPooledIdle;
extern TPString8 g_strIdle1;
extern TPString8 g_strIdle2;
extern TPString8 g_strIdleLp;
extern TPString8 g_strJackfenton;
extern TPString8 g_strJellyfish;
extern TPString8 g_strJellyfishharvester;
extern TPString8 g_strJfharvestAttack;
extern TPString8 g_strJfharvestChase;
extern TPString8 g_strJimmy;
extern TPString8 g_strJimmyWpncone;
extern TPString8 g_strJimmycs;
extern TPString8 g_strJumpDown;
extern TPString8 g_strJumpDownKarateSTATIC;
extern TPString8 g_strJumpDownSTATIC;
extern TPString8 g_strJumpEnd;
extern TPString8 g_strJumpEndKarateSTATIC;
extern TPString8 g_strJumpEndSTATIC;
extern TPString8 g_strJumpStart;
extern TPString8 g_strJumpStartSTATIC;
extern TPString8 g_strJumpUp;
extern TPString8 g_strJumpUpKarateSTATIC;
extern TPString8 g_strJumpUpSTATIC;
extern TPString8 g_strJumpSlam;
extern TPString8 g_strJumpSlamBob;
extern TPString8 g_strJumpSlamCleft;
extern TPString8 g_strPooledKnockBack;
extern TPString8 g_strKnockDown;
extern TPString8 g_strKnockStand;
extern TPString8 g_strLabels;
extern TPString8 g_strLaser;
extern TPString8 g_strLaserExplosion;
extern TPString8 g_strLaserFlash;
extern TPString8 g_strLuper;
extern TPString8 g_strLure;
extern TPString8 g_strMat;
extern TPString8 g_strMatlib;
extern TPString8 g_strMegahealthPickupGround;
extern TPString8 g_strMegapowerPickupGround;
extern TPString8 g_strMinifleabot;
extern TPString8 g_strMouthSpray;
extern TPString8 g_strNull;
extern TPString8 g_strOpen;
extern TPString8 g_strPhaseGlow;
extern TPString8 g_strPhaseSoldierExplodeDark;
extern TPString8 g_strPhaseSoldierExplodeLight;
extern TPString8 g_strPhaseSoldierSummon;
extern TPString8 g_strPhaseSoldierSummonChargeup;
extern TPString8 g_strPhasein;
extern TPString8 g_strPhaseout;
extern TPString8 g_strPickupDamage;
extern TPString8 g_strPickupInvul;
extern TPString8 g_strPickupUnlimitedPower;
extern TPString8 g_strPickupUnlimitedPowerDown;
extern TPString8 g_strPlank;
extern TPString8 g_strPlanktonBallImpact;
extern TPString8 g_strPlanktonBallTrail;
extern TPString8 g_strPlanktonExplosionSparks;
extern TPString8 g_strPlanktonLaserBubbles;
extern TPString8 g_strPlanktonLaserExplosion;
extern TPString8 g_strPlanktonLaserFlash;
extern TPString8 g_strPlanktonLaserGround;
extern TPString8 g_strPlayerDoubleDamage;
extern TPString8 g_strPlayerPickupDamageboost;
extern TPString8 g_strPlayerPickupInvulnerability;
extern TPString8 g_strPlayerPickupMegahealth;
extern TPString8 g_strPlayerPickupMegapower;
extern TPString8 g_strPlayerUnlimitedPower;
extern TPString8 g_strPooferPuff;
extern TPString8 g_strPooferStar;
extern TPString8 g_strPooferStarExplosion;
extern TPString8 g_strPopper;
extern TPString8 g_strPopperMineExplodeDark;
extern TPString8 g_strPopperMineExplodeLight;
extern TPString8 g_strPopperMineShockwave;
extern TPString8 g_strPowerup;
extern TPString8 g_strPowerupmegaorbits;
extern TPString8 g_strPowerupunlimitedorbits;
extern TPString8 g_strQBackHair;
extern TPString8 g_strRecoil;
extern TPString8 g_strRemedyProjectile;
extern TPString8 g_strRemedyRain;
extern TPString8 g_strRemedySparks;
extern TPString8 g_strRemedyTrail;
extern TPString8 g_strRunLp;
extern TPString8 g_strSeesaw;
extern TPString8 g_strSelection;
extern TPString8 g_strPooledShadow;
extern TPString8 g_strShieldBreakBob;
extern TPString8 g_strShieldBreakDanny;
extern TPString8 g_strShieldBreakJimmy;
extern TPString8 g_strShieldBreakTimmy;
extern TPString8 g_strShock;
extern TPString8 g_strShockwave;
extern TPString8 g_strShockwaveFleabot;
extern TPString8 g_strShockwavePhaseSholdier;
extern TPString8 g_strShockwaveVlad;
extern TPString8 g_strShoot;
extern TPString8 g_strShootLeft;
extern TPString8 g_strShootRight;
extern TPString8 g_strSlowMissile;
extern TPString8 g_strSmokeTorch;
extern TPString8 g_strSoakSlamImpact;
extern TPString8 g_strSoakSlamRipples;
extern TPString8 g_strSoundbanks;
extern TPString8 g_strSpark;
extern TPString8 g_strSpawn;
extern TPString8 g_strPooledSpin;
extern TPString8 g_strPooledSplashShieldImpact;
extern TPString8 g_strSprinkler;
extern TPString8 g_strStarTrail;
extern TPString8 g_strStarsShield;
extern TPString8 g_strStarsShieldImpact;
extern TPString8 g_strStartRecharge;
extern TPString8 g_strStartTurn;
extern TPString8 g_strStopRecharge;
extern TPString8 g_strStunnedFlinch;
extern TPString8 g_strStunnedLp;
extern TPString8 g_strStunnedWalk;
extern TPString8 g_strPooledSummon;
extern TPString8 g_strSwitch;
extern TPString8 g_strTimmy;
extern TPString8 g_strTimmychin;
extern TPString8 g_strTimmycs;
extern TPString8 g_strTurnLeft;
extern TPString8 g_strTurnRight;
extern TPString8 g_strPooledType;
extern TPString8 g_strUnfold;
extern TPString8 g_strVlad;
extern TPString8 g_strVladCluster;
extern TPString8 g_strVladFastMissileTrail;
extern TPString8 g_strVladFistChargeup;
extern TPString8 g_strVladFistFire;
extern TPString8 g_strVladMissile;
extern TPString8 g_strVladMissileExplosionSparks;
extern TPString8 g_strVladMissileImpact;
extern TPString8 g_strVladMissileTrail;
extern TPString8 g_strVladShield;
extern TPString8 g_strWalkLp;
extern TPString8 g_strWalker;
extern TPString8 g_strWalkerChainsExplosion;
extern TPString8 g_strWalkerChainsOrbit;
extern TPString8 g_strWalkerDash;
extern TPString8 g_strWalkerDashcharge;
extern TPString8 g_strWalkerDustTrail;
extern TPString8 g_strWalkerGhostblast;
extern TPString8 g_strWalkerJumpslam;
extern TPString8 g_strWalkerSlam;
extern TPString8 g_strWaterSpray;
extern TPString8 g_strWaterSprayRipples;

static TPString8Initialiser::StringMap s_aNameStrings[] = {
    { &g_strAABBDimensions, "AABBDimensions" },
    { &g_strANickToonsIngameDebugState, "ANickToonsIngameDebugState" },
    { &g_strANickToonsIngameState, "ANickToonsIngameState" },
    { &g_strAParticleSystemGeneric, "AParticleSystemGeneric" },
    { &g_strAdditive, "Additive" },
    { &g_strAffector, "Affector" },
    { &g_strAffectsPrimary, "AffectsPrimary" },
    { &g_strAffectsSecondary, "AffectsSecondary" },
    { &g_strAll, "All" },
    { &g_strAlpha, "Alpha" },
    { &g_strAnimObjTypes, "AnimObjTypes" },
    { &g_strAnimatableObjectType, "AnimatableObjectType" },
    { &g_strAnimateUVs, "AnimateUVs" },
    { &g_strAnimation, "Animation" },
    { &g_strAxis, "Axis" },
    { &g_strBackground, "Background" },
    { &g_strBillboard, "Billboard" },
    { &g_strBlasterAttach, "BlasterAttach" },
    { &g_strBlasterDetach, "BlasterDetach" },
    { &g_strBlendMode, "BlendMode" },
    { &g_strPooledBone, "Bone" },
    { &g_strBoneName, "BoneName" },
    { &g_strBreakPoint, "BreakPoint" },
    { &g_strBreakpoint, "Breakpoint" },
    { &g_strBubbleBomb, "BubbleBomb" },
    { &g_strCanBeCulled, "CanBeCulled" },
    { &g_strChargeShield, "ChargeShield" },
    { &g_strClass, "Class" },
    { &g_strClassName, "ClassName" },
    { &g_strColour, "Colour" },
    { &g_strConeHalfAngle, "ConeHalfAngle" },
    { &g_strCullWhenClipping, "CullWhenClipping" },
    { &g_strDeactivateShield, "DeactivateShield" },
    { &g_strDefaultBlendInTime, "DefaultBlendInTime" },
    { &g_strDefaultBlendOutTime, "DefaultBlendOutTime" },
    { &g_strDefaultFinishType, "DefaultFinishType" },
    { &g_strDefaultSpeed, "DefaultSpeed" },
    { &g_strDefaultWeight, "DefaultWeight" },
    { &g_strDialogInputMap, "DialogInputMap" },
    { &g_strDisableAmbientEffect, "DisableAmbientEffect" },
    { &g_strDoodleBob, "DoodleBob" },
    { &g_strPooledDoubleSided, "DoubleSided" },
    { &g_strEffect, "Effect" },
    { &g_strEmitEndTime, "EmitEndTime" },
    { &g_strEmitFromCenter, "EmitFromCenter" },
    { &g_strEmitRate, "EmitRate" },
    { &g_strEmitStartTime, "EmitStartTime" },
    { &g_strEmitStrategy, "EmitStrategy" },
    { &g_strEmitterType, "EmitterType" },
    { &g_strEndOfAnim, "EndOfAnim" },
    { &g_strExportedName, "ExportedName" },
    { &g_strField, "Field" },
    { &g_strFireBlaster, "FireBlaster" },
    { &g_strFireBubbles, "FireBubbles" },
    { &g_strFireFreezeRay, "FireFreezeRay" },
    { &g_strFirePoofer, "FirePoofer" },
    { &g_strFireShrinker, "FireShrinker" },
    { &g_strFlinch, "Flinch" },
    { &g_strForce, "Force" },
    { &g_strForceVariance, "ForceVariance" },
    { &g_strForceVector, "ForceVector" },
    { &g_strGhostBlast, "GhostBlast" },
    { &g_strGravity, "Gravity" },
    { &g_strHalfAngle, "HalfAngle" },
    { &g_strHeight, "Height" },
    { &g_strHit, "Hit" },
    { &g_strImpactEnd, "ImpactEnd" },
    { &g_strImpactStart, "ImpactStart" },
    { &g_strInclude, "Include" },
    { &g_strInheritAngVel, "InheritAngVel" },
    { &g_strInheritDir, "InheritDir" },
    { &g_strInheritPosVel, "InheritPosVel" },
    { &g_strInitAlpha, "InitAlpha" },
    { &g_strInstant, "Instant" },
    { &g_strInteraction, "Interaction" },
    { &g_strInterpolateMode, "InterpolateMode" },
    { &g_strInwardVelocity, "InwardVelocity" },
    { &g_strLength, "Length" },
    { &g_strLevelUpDialogInputMap, "LevelUpDialogInputMap" },
    { &g_strLoop, "Loop" },
    { &g_strLoopUVs, "LoopUVs" },
    { &g_strMagnitude, "Magnitude" },
    { &g_strMaterialName, "MaterialName" },
    { &g_strMaterialUVIndex, "MaterialUVIndex" },
    { &g_strMaxAge, "MaxAge" },
    { &g_strMaxAgeFrac, "MaxAgeFrac" },
    { &g_strMaxEmitCount, "MaxEmitCount" },
    { &g_strMaxSpeed, "MaxSpeed" },
    { &g_strMessage, "Message" },
    { &g_strMinAge, "MinAge" },
    { &g_strMinAgeFrac, "MinAgeFrac" },
    { &g_strMode, "Mode" },
    { &g_strModel, "Model" },
    { &g_strModulate, "Modulate" },
    { &g_strName, "Name" },
    { &g_strPooledNamedAnimation, "NamedAnimation" },
    { &g_strNamedAnimationSet, "NamedAnimationSet" },
    { &g_strNumToPool, "NumToPool" },
    { &g_strNumToPreEmit, "NumToPreEmit" },
    { &g_strOpaque, "Opaque" },
    { &g_strOvershadowIcon, "OvershadowIcon" },
    { &g_strParkManager, "ParkManager" },
    { &g_strParticleInitAngle, "ParticleInitAngle" },
    { &g_strParticleInitAngularSpeed, "ParticleInitAngularSpeed" },
    { &g_strParticleInitColour, "ParticleInitColour" },
    { &g_strParticleInitSpeed, "ParticleInitSpeed" },
    { &g_strParticleLifeTime, "ParticleLifeTime" },
    { &g_strParticleMaterial, "ParticleMaterial" },
    { &g_strParticleSize, "ParticleSize" },
    { &g_strPassFraction, "PassFraction" },
    { &g_strPlayAnimation, "PlayAnimation" },
    { &g_strPosition, "Position" },
    { &g_strPowerUpName, "PowerUpName" },
    { &g_strPowerUpTime, "PowerUpTime" },
    { &g_strRadius, "Radius" },
    { &g_strRate, "Rate" },
    { &g_strReleaseGhostFist, "ReleaseGhostFist" },
    { &g_strRender, "Render" },
    { &g_strShadow, "Shadow" },
    { &g_strSlam, "Slam" },
    { &g_strSlide, "Slide" },
    { &g_strSlowTime, "Slow_Time" },
    { &g_strSound, "Sound" },
    { &g_strSpawnType, "SpawnType" },
    { &g_strSpeed, "Speed" },
    { &g_strSpin, "Spin" },
    { &g_strPooledSprite, "Sprite" },
    { &g_strStart, "Start" },
    { &g_strStartFiring, "StartFiring" },
    { &g_strStatic, "Static" },
    { &g_strStop, "Stop" },
    { &g_strStopFiring, "StopFiring" },
    { &g_strStopSlowTime, "Stop_Slow_Time" },
    { &g_strSubtractive, "Subtractive" },
    { &g_strSummon, "Summon" },
    { &g_strSyncToEmitterPos, "SyncToEmitterPos" },
    { &g_strTarget, "Target" },
    { &g_strTargetDelay, "TargetDelay" },
    { &g_strTargetDuration, "TargetDuration" },
    { &g_strTargetRadius, "TargetRadius" },
    { &g_strTargetRelHeight, "TargetRelHeight" },
    { &g_strTargetSize, "TargetSize" },
    { &g_strTargetXZDist, "TargetXZDist" },
    { &g_strTest, "Test" },
    { &g_strTextureFileName, "TextureFileName" },
    { &g_strThis, "This" },
    { &g_strTime, "Time" },
    { &g_strTimmyHealBox, "Timmy_HealBox" },
    { &g_strTranslucent, "Translucent" },
    { &g_strType, "Type" },
    { &g_strUV, "UV" },
    { &g_strUVFramesPerSecond, "UVFramesPerSecond" },
    { &g_strVoice, "Voice" },
    { &g_strWidth, "Width" },
    { &g_strAbilityPodChargeDp, "ability_pod_charge_dp" },
    { &g_strAbilityPodChargeJn, "ability_pod_charge_jn" },
    { &g_strAbilityPodChargeSb, "ability_pod_charge_sb" },
    { &g_strAbilityPodChargeTt, "ability_pod_charge_tt" },
    { &g_strAbilityPodGasCloseDp, "ability_pod_gas_close_dp" },
    { &g_strAbilityPodGasCloseJn, "ability_pod_gas_close_jn" },
    { &g_strAbilityPodGasCloseSb, "ability_pod_gas_close_sb" },
    { &g_strAbilityPodGasCloseTt, "ability_pod_gas_close_tt" },
    { &g_strAbilityPodGasCloudDp, "ability_pod_gas_cloud_dp" },
    { &g_strAbilityPodGasCloudJn, "ability_pod_gas_cloud_jn" },
    { &g_strAbilityPodGasCloudSb, "ability_pod_gas_cloud_sb" },
    { &g_strAbilityPodGasCloudTt, "ability_pod_gas_cloud_tt" },
    { &g_strAbilityPodGlowShadow, "ability_pod_glow_shadow" },
    { &g_strAirBlastGround, "air_blast_ground" },
    { &g_strAirPuff, "air_puff" },
    { &g_strAirPuffFreeze, "air_puff_freeze" },
    { &g_strAirPuffFreezeHit, "air_puff_freeze_hit" },
    { &g_strAirPuffMoving, "air_puff_moving" },
    { &g_strAirPuffMovingBig, "air_puff_moving_big" },
    { &g_strAirRing, "air_ring" },
    { &g_strAirTrail, "air_trail" },
    { &g_strAirVortex, "air_vortex" },
    { &g_strAmbientBubbles, "ambient_bubbles" },
    { &g_strAnim, "anim" },
    { &g_strAnimBounce, "anim_bounce" },
    { &g_strAnimClose, "anim_close" },
    { &g_strAnimDefault, "anim_default" },
    { &g_strAnimIdle, "anim_idle" },
    { &g_strAnimJump, "anim_jump" },
    { &g_strAnimLoop, "anim_loop" },
    { &g_strAnimMain, "anim_main" },
    { &g_strAnimMove, "anim_move" },
    { &g_strAnimOff, "anim_off" },
    { &g_strAnimOn, "anim_on" },
    { &g_strAnimOpen, "anim_open" },
    { &g_strAnimShake, "anim_shake" },
    { &g_strAnimStamp, "anim_stamp" },
    { &g_strAwaken, "awaken" },
    { &g_strBob, "bob" },
    { &g_strBobPaperplane, "bob_paperplane" },
    { &g_strBobcs, "bobcs" },
    { &g_strBubble, "bubble" },
    { &g_strBubbleBombCharged, "bubble_bomb_charged" },
    { &g_strBubbleBombExplosion, "bubble_bomb_explosion" },
    { &g_strBubbleTrail, "bubble_trail" },
    { &g_strBubbles, "bubbles" },
    { &g_strBubblesShield, "bubbles_shield" },
    { &pstr_GenCalamitous1, "calamitous_gen_calamitous1" },
    { &pstr_GenCalamitous2, "calamitous_gen_calamitous2" },
    { &pstr_GenCrocker1, "calamitous_gen_crocker1" },
    { &pstr_GenCrocker2, "calamitous_gen_crocker2" },
    { &pstr_GenPlankton1, "calamitous_gen_plankton1" },
    { &pstr_GenPlankton2, "calamitous_gen_plankton2" },
    { &g_strChained, "chained" },
    { &g_strChainedStruggle, "chained_struggle" },
    { &g_strCharge1, "charge1" },
    { &g_strCharge2, "charge2" },
    { &g_strCleftDecal, "cleft_decal" },
    { &g_strCleftguyFragments, "cleftguy_fragments" },
    { &g_strCrockerbazookatrail, "crockerbazookatrail" },
    { &g_strCrockerexplodeDustring, "crockerexplode_dustring" },
    { &g_strCrockerexplodeGround, "crockerexplode_ground" },
    { &g_strCrockerfootFire, "crockerfoot_fire" },
    { &g_strCrockerimplodeRing, "crockerimplode_ring" },
    { &g_strCrockerimplodeSphere, "crockerimplode_sphere" },
    { &g_strCrockerspawnFiringglow, "crockerspawn_firingglow" },
    { &g_strCrockerstarseeker, "crockerstarseeker" },
    { &g_strCrockerstarseekerExplosion, "crockerstarseeker_explosion" },
    { &g_strCrockerstarseekerFiringglow, "crockerstarseeker_firingglow" },
    { &g_strCrockerstarseekerPuff, "crockerstarseeker_puff" },
    { &g_strCrockerstarseekerTrail, "crockerstarseeker_trail" },
    { &g_strCrockertoyzapFiringglow, "crockertoyzap_firingglow" },
    { &g_strDanny, "danny" },
    { &g_strDannycs, "dannycs" },
    { &g_strDdtrooperExplodeDark, "ddtrooper_explode_dark" },
    { &g_strDdtrooperExplodeLight, "ddtrooper_explode_light" },
    { &g_strDdtrooperFiringglow, "ddtrooper_firingglow" },
    { &g_strDdtrooperTrail, "ddtrooper_trail" },
    { &g_strDeath, "death" },
    { &g_strDeathIdle, "death_idle" },
    { &g_strDeathStart, "death_start" },
    { &g_strDoor, "door" },
    { &g_strDoubleDuplicate, "double_duplicate" },
    { &g_strDoubledupe, "doubledupe" },
    { &g_strDripWater, "drip_water" },
    { &g_strDropglowMegahealth, "dropglow_megahealth" },
    { &g_strDustPuff, "dust_puff" },
    { &g_strDustRing, "dust_ring" },
    { &g_strDustRingVlad, "dust_ring_vlad" },
    { &g_strDustSkid, "dust_skid" },
    { &g_strEmpty, "empty" },
    { &g_strEnemySpawn, "enemy_spawn" },
    { &g_strExplosionBarrel, "explosion_barrel" },
    { &g_strExplosionFairy, "explosion_fairy" },
    { &g_strExplosionGlass, "explosion_glass" },
    { &g_strExplosionSparks, "explosion_sparks" },
    { &g_strExplosionSparksGreen, "explosion_sparks_green" },
    { &g_strExplosionSparksRed, "explosion_sparks_red" },
    { &g_strExplosionVlad, "explosion_vlad" },
    { &g_strExplosionWater, "explosion_water" },
    { &g_strFacing, "facing" },
    { &g_strFastMissile, "fast_missile" },
    { &g_strFentonpunch1, "fentonpunch1" },
    { &g_strFentonpunch2, "fentonpunch2" },
    { &g_strFentonpunch3, "fentonpunch3" },
    { &g_strFireTorch, "fire_torch" },
    { &g_strFlare, "flare" },
    { &g_strFlareExplosion, "flare_explosion" },
    { &g_strFlareFlash, "flare_flash" },
    { &g_strFlareSmoke, "flare_smoke" },
    { &g_strFlareTrail, "flare_trail" },
    { &g_strFlash, "flash" },
    { &g_strFlashPickupCommon, "flash_pickup_common" },
    { &g_strFlashPickupHealth, "flash_pickup_health" },
    { &g_strFlashPickupMisc, "flash_pickup_misc" },
    { &g_strFlashPickupPower, "flash_pickup_power" },
    { &g_strFlashPickupToken, "flash_pickup_token" },
    { &g_strFlashSparks, "flash_sparks" },
    { &g_strFleabotBall, "fleabot_ball" },
    { &g_strFleabotBallTrail, "fleabot_ball_trail" },
    { &g_strFleabotMissile, "fleabot_missile" },
    { &g_strFleabotboss, "fleabotboss" },
    { &g_strFleabotbossBall, "fleabotboss_ball" },
    { &g_strFleabotbossBallImpact, "fleabotboss_ball_impact" },
    { &g_strFleabotbossBallTrail, "fleabotboss_ball_trail" },
    { &g_strFleabotbossDustJumpdown, "fleabotboss_dust_jumpdown" },
    { &g_strFleabotbossDustJumpup, "fleabotboss_dust_jumpup" },
    { &g_strFleabotbossExplosionSparks, "fleabotboss_explosion_sparks" },
    { &g_strFleabotbossRecharge, "fleabotboss_recharge" },
    { &g_strFleeLp, "flee_lp" },
    { &g_strFormat, "format" },
    { &g_strFreezeDecal, "freeze_decal" },
    { &g_strFreezeDecalCentre, "freeze_decal_centre" },
    { &g_strFxCrockershield, "fx_crockershield" },
    { &g_strFxDdaytroopermissile, "fx_ddaytroopermissile" },
    { &g_strFxDpshield, "fx_dpshield" },
    { &g_strFxIcecube, "fx_icecube" },
    { &g_strFxInvulnerabilityshield, "fx_invulnerabilityshield" },
    { &g_strFxJnshield, "fx_jnshield" },
    { &g_strFxLaserpulseeye, "fx_laserpulseeye" },
    { &g_strFxPhasesoldiercharge, "fx_phasesoldiercharge" },
    { &g_strFxPlanktonshield, "fx_planktonshield" },
    { &g_strFxSbshield, "fx_sbshield" },
    { &g_strFxTtshield, "fx_ttshield" },
    { &g_strFxVladchargemissile, "fx_vladchargemissile" },
    { &g_strFxVladshield, "fx_vladshield" },
    { &g_strFxWalkershield, "fx_walkershield" },
    { &g_strFxWalkershockwave, "fx_walkershockwave" },
    { &g_strGeneratorSparks, "generator_sparks" },
    { &g_strGhostBlastFlash, "ghost_blast_flash" },
    { &g_strGhostDeath, "ghost_death" },
    { &g_strGhostFistChargeup, "ghost_fist_chargeup" },
    { &g_strGhostFistFire, "ghost_fist_fire" },
    { &g_strGhostfistStartrail, "ghostfist_startrail" },
    { &g_strGhostfistStartrailcharged, "ghostfist_startrailcharged" },
    { &g_strGiantclam, "giantclam" },
    { &g_strGiantclamRumble, "giantclam_rumble" },
    { &g_strGiantclamSnap, "giantclam_snap" },
    { &g_strGiantclamSpit, "giantclam_spit" },
    { &g_strGloveSnowflake, "glove_snowflake" },
    { &g_strGlow, "glow" },
    { &g_strGruntBall, "grunt_ball" },
    { &g_strGruntBallTrail, "grunt_ball_trail" },
    { &g_strHarvesterCannonExplosion, "harvester_cannon_explosion" },
    { &g_strHarvesterCraterBubbles, "harvester_crater_bubbles" },
    { &g_strHarvesterWaterCannon, "harvester_water_cannon" },
    { &g_strHeadStars, "head_stars" },
    { &g_strHeadStarsOrbit, "head_stars_orbit" },
    { &g_strHealthmegaorbits, "healthmegaorbits" },
    { &g_strIceRing, "ice_ring" },
    { &g_strIceShredsFreeze, "ice_shreds_freeze" },
    { &g_strId, "id" },
    { &g_strPooledIdle, "idle" },
    { &g_strIdle1, "idle1" },
    { &g_strIdle2, "idle2" },
    { &g_strIdleLp, "idle_lp" },
    { &g_strJackfenton, "jackfenton" },
    { &g_strJellyfish, "jellyfish" },
    { &g_strJellyfishharvester, "jellyfishharvester" },
    { &g_strJfharvestAttack, "jfharvest_attack" },
    { &g_strJfharvestChase, "jfharvest_chase" },
    { &g_strJimmy, "jimmy" },
    { &g_strJimmyWpncone, "jimmy_wpncone" },
    { &g_strJimmycs, "jimmycs" },
    { &g_strJumpDown, "jumpDown" },
    { &g_strJumpDownKarateSTATIC, "jumpDown_Karate_STATIC" },
    { &g_strJumpDownSTATIC, "jumpDown_STATIC" },
    { &g_strJumpEnd, "jumpEnd" },
    { &g_strJumpEndKarateSTATIC, "jumpEnd_Karate_STATIC" },
    { &g_strJumpEndSTATIC, "jumpEnd_STATIC" },
    { &g_strJumpStart, "jumpStart" },
    { &g_strJumpStartSTATIC, "jumpStart_STATIC" },
    { &g_strJumpUp, "jumpUp" },
    { &g_strJumpUpKarateSTATIC, "jumpUp_Karate_STATIC" },
    { &g_strJumpUpSTATIC, "jumpUp_STATIC" },
    { &g_strJumpSlam, "jump_slam" },
    { &g_strJumpSlamBob, "jump_slam_bob" },
    { &g_strJumpSlamCleft, "jump_slam_cleft" },
    { &g_strPooledKnockBack, "knockBack" },
    { &g_strKnockDown, "knockDown" },
    { &g_strKnockStand, "knockStand" },
    { &g_strLabels, "labels" },
    { &g_strLaser, "laser" },
    { &g_strLaserExplosion, "laser_explosion" },
    { &g_strLaserFlash, "laser_flash" },
    { &g_strLuper, "luper" },
    { &g_strLure, "lure" },
    { &g_strMat, "mat" },
    { &g_strMatlib, "matlib" },
    { &g_strMegahealthPickupGround, "megahealth_pickup_ground" },
    { &g_strMegapowerPickupGround, "megapower_pickup_ground" },
    { &g_strMinifleabot, "minifleabot" },
    { &g_strMouthSpray, "mouth_spray" },
    { &g_strNull, "null" },
    { &g_strOpen, "open" },
    { &g_strPhaseGlow, "phase_glow" },
    { &g_strPhaseSoldierExplodeDark, "phase_soldier_explode_dark" },
    { &g_strPhaseSoldierExplodeLight, "phase_soldier_explode_light" },
    { &g_strPhaseSoldierSummon, "phase_soldier_summon" },
    { &g_strPhaseSoldierSummonChargeup, "phase_soldier_summon_chargeup" },
    { &g_strPhasein, "phasein" },
    { &g_strPhaseout, "phaseout" },
    { &g_strPickupDamage, "pickup_damage" },
    { &g_strPickupInvul, "pickup_invul" },
    { &g_strPickupUnlimitedPower, "pickup_unlimited_power" },
    { &g_strPickupUnlimitedPowerDown, "pickup_unlimited_power_down" },
    { &g_strPlank, "plank" },
    { &g_strPlanktonBallImpact, "plankton_ball_impact" },
    { &g_strPlanktonBallTrail, "plankton_ball_trail" },
    { &g_strPlanktonExplosionSparks, "plankton_explosion_sparks" },
    { &g_strPlanktonLaserBubbles, "plankton_laser_bubbles" },
    { &g_strPlanktonLaserExplosion, "plankton_laser_explosion" },
    { &g_strPlanktonLaserFlash, "plankton_laser_flash" },
    { &g_strPlanktonLaserGround, "plankton_laser_ground" },
    { &g_strPlayerDoubleDamage, "player_double_damage" },
    { &g_strPlayerPickupDamageboost, "player_pickup_damageboost" },
    { &g_strPlayerPickupInvulnerability, "player_pickup_invulnerability" },
    { &g_strPlayerPickupMegahealth, "player_pickup_megahealth" },
    { &g_strPlayerPickupMegapower, "player_pickup_megapower" },
    { &g_strPlayerUnlimitedPower, "player_unlimited_power" },
    { &g_strPooferPuff, "poofer_puff" },
    { &g_strPooferStar, "poofer_star" },
    { &g_strPooferStarExplosion, "poofer_star_explosion" },
    { &g_strPopper, "popper" },
    { &g_strPopperMineExplodeDark, "popper_mine_explode_dark" },
    { &g_strPopperMineExplodeLight, "popper_mine_explode_light" },
    { &g_strPopperMineShockwave, "popper_mine_shockwave" },
    { &g_strPowerup, "powerup" },
    { &g_strPowerupmegaorbits, "powerupmegaorbits" },
    { &g_strPowerupunlimitedorbits, "powerupunlimitedorbits" },
    { &g_strQBackHair, "qBack_hair" },
    { &g_strRecoil, "recoil" },
    { &g_strRemedyProjectile, "remedy_projectile" },
    { &g_strRemedyRain, "remedy_rain" },
    { &g_strRemedySparks, "remedy_sparks" },
    { &g_strRemedyTrail, "remedy_trail" },
    { &g_strRunLp, "run_lp" },
    { &g_strSeesaw, "seesaw" },
    { &g_strSelection, "selection" },
    { &g_strPooledShadow, "shadow" },
    { &g_strShieldBreakBob, "shield_break_bob" },
    { &g_strShieldBreakDanny, "shield_break_danny" },
    { &g_strShieldBreakJimmy, "shield_break_jimmy" },
    { &g_strShieldBreakTimmy, "shield_break_timmy" },
    { &g_strShock, "shock" },
    { &g_strShockwave, "shockwave" },
    { &g_strShockwaveFleabot, "shockwave_fleabot" },
    { &g_strShockwavePhaseSholdier, "shockwave_phase_sholdier" },
    { &g_strShockwaveVlad, "shockwave_vlad" },
    { &g_strShoot, "shoot" },
    { &g_strShootLeft, "shoot_left" },
    { &g_strShootRight, "shoot_right" },
    { &g_strSlowMissile, "slow_missile" },
    { &g_strSmokeTorch, "smoke_torch" },
    { &g_strSoakSlamImpact, "soak_slam_impact" },
    { &g_strSoakSlamRipples, "soak_slam_ripples" },
    { &g_strSoundbanks, "soundbanks" },
    { &g_strSpark, "spark" },
    { &g_strSpawn, "spawn" },
    { &g_strPooledSpin, "spin" },
    { &g_strPooledSplashShieldImpact, "splash_shield_impact" },
    { &g_strSprinkler, "sprinkler" },
    { &g_strStarTrail, "star_trail" },
    { &g_strStarsShield, "stars_shield" },
    { &g_strStarsShieldImpact, "stars_shield_impact" },
    { &g_strStartRecharge, "start_recharge" },
    { &g_strStartTurn, "start_turn" },
    { &g_strStopRecharge, "stop_recharge" },
    { &g_strStunnedFlinch, "stunned_flinch" },
    { &g_strStunnedLp, "stunned_lp" },
    { &g_strStunnedWalk, "stunned_walk" },
    { &g_strPooledSummon, "summon" },
    { &g_strSwitch, "switch" },
    { &g_strTimmy, "timmy" },
    { &g_strTimmychin, "timmychin" },
    { &g_strTimmycs, "timmycs" },
    { &g_strTurnLeft, "turn_left" },
    { &g_strTurnRight, "turn_right" },
    { &g_strPooledType, "type" },
    { &g_strUnfold, "unfold" },
    { &g_strVlad, "vlad" },
    { &g_strVladCluster, "vlad_cluster" },
    { &g_strVladFastMissileTrail, "vlad_fast_missile_trail" },
    { &g_strVladFistChargeup, "vlad_fist_chargeup" },
    { &g_strVladFistFire, "vlad_fist_fire" },
    { &g_strVladMissile, "vlad_missile" },
    { &g_strVladMissileExplosionSparks, "vlad_missile_explosion_sparks" },
    { &g_strVladMissileImpact, "vlad_missile_impact" },
    { &g_strVladMissileTrail, "vlad_missile_trail" },
    { &g_strVladShield, "vlad_shield" },
    { &g_strWalkLp, "walk_lp" },
    { &g_strWalker, "walker" },
    { &g_strWalkerChainsExplosion, "walker_chains_explosion" },
    { &g_strWalkerChainsOrbit, "walker_chains_orbit" },
    { &g_strWalkerDash, "walker_dash" },
    { &g_strWalkerDashcharge, "walker_dashcharge" },
    { &g_strWalkerDustTrail, "walker_dust_trail" },
    { &g_strWalkerGhostblast, "walker_ghostblast" },
    { &g_strWalkerJumpslam, "walker_jumpslam" },
    { &g_strWalkerSlam, "walker_slam" },
    { &g_strWaterSpray, "water_spray" },
    { &g_strWaterSprayRipples, "water_spray_ripples" },
};

static TPString8Initialiser s_oNameInitialiser(s_aNameStrings, sizeof(s_aNameStrings) / sizeof(*s_aNameStrings), TTRUE);

// Twelve more bytes of .bss follow the initialiser in the original. Nothing
// refers to them (a static the linker dropped the code for), so only their
// size is known.
static TUINT8 s_aUnk800E8F64[0xC];
