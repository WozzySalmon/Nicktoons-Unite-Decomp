// Unit 0x7F045B60-0x7F045BDC: registers 476 pooled strings (property and
// class names, sorted) with the string pool at startup. Its data is split
// into the unit too: the table (.data 0x800B7098), its strings (.rodata
// 0x8004A46C) and the initialiser object (.bss 0x800E8F54).

#include <new>
#include "toshi/TPString8.h"

// The pooled strings. Other files use them as TPString8 (extern TPString8 g_str...),
// which has the same layout, one pointer. Here they are plain pointers: this file's
// start-up code sets none of them, as TPString8's constructor would.
TPooledString8 *g_strAABBDimensions;
TPooledString8 *g_strANickToonsIngameDebugState;
TPooledString8 *g_strANickToonsIngameState;
TPooledString8 *g_strAParticleSystemGeneric;
TPooledString8 *g_strAdditive;
TPooledString8 *g_strAffector;
TPooledString8 *g_strAffectsPrimary;
TPooledString8 *g_strAffectsSecondary;
TPooledString8 *g_strAll;
TPooledString8 *g_strAlpha;
TPooledString8 *g_strAnimObjTypes;
TPooledString8 *g_strAnimatableObjectType;
TPooledString8 *g_strAnimateUVs;
TPooledString8 *g_strAnimation;
TPooledString8 *g_strAxis;
TPooledString8 *g_strBackground;
TPooledString8 *g_strBillboard;
TPooledString8 *g_strBlasterAttach;
TPooledString8 *g_strBlasterDetach;
TPooledString8 *g_strBlendMode;
TPooledString8 *g_strPooledBone;
TPooledString8 *g_strBoneName;
TPooledString8 *g_strBreakPoint;
TPooledString8 *g_strBreakpoint;
TPooledString8 *g_strBubbleBomb;
TPooledString8 *g_strCanBeCulled;
TPooledString8 *g_strChargeShield;
TPooledString8 *g_strClass;
TPooledString8 *g_strClassName;
TPooledString8 *g_strColour;
TPooledString8 *g_strConeHalfAngle;
TPooledString8 *g_strCullWhenClipping;
TPooledString8 *g_strDeactivateShield;
TPooledString8 *g_strDefaultBlendInTime;
TPooledString8 *g_strDefaultBlendOutTime;
TPooledString8 *g_strDefaultFinishType;
TPooledString8 *g_strDefaultSpeed;
TPooledString8 *g_strDefaultWeight;
TPooledString8 *g_strDialogInputMap;
TPooledString8 *g_strDisableAmbientEffect;
TPooledString8 *g_strDoodleBob;
TPooledString8 *g_strPooledDoubleSided;
TPooledString8 *g_strEffect;
TPooledString8 *g_strEmitEndTime;
TPooledString8 *g_strEmitFromCenter;
TPooledString8 *g_strEmitRate;
TPooledString8 *g_strEmitStartTime;
TPooledString8 *g_strEmitStrategy;
TPooledString8 *g_strEmitterType;
TPooledString8 *g_strEndOfAnim;
TPooledString8 *g_strExportedName;
TPooledString8 *g_strField;
TPooledString8 *g_strFireBlaster;
TPooledString8 *g_strFireBubbles;
TPooledString8 *g_strFireFreezeRay;
TPooledString8 *g_strFirePoofer;
TPooledString8 *g_strFireShrinker;
TPooledString8 *g_strFlinch;
TPooledString8 *g_strForce;
TPooledString8 *g_strForceVariance;
TPooledString8 *g_strForceVector;
TPooledString8 *g_strGhostBlast;
TPooledString8 *g_strGravity;
TPooledString8 *g_strHalfAngle;
TPooledString8 *g_strHeight;
TPooledString8 *g_strHit;
TPooledString8 *g_strImpactEnd;
TPooledString8 *g_strImpactStart;
TPooledString8 *g_strInclude;
TPooledString8 *g_strInheritAngVel;
TPooledString8 *g_strInheritDir;
TPooledString8 *g_strInheritPosVel;
TPooledString8 *g_strInitAlpha;
TPooledString8 *g_strInstant;
TPooledString8 *g_strInteraction;
TPooledString8 *g_strInterpolateMode;
TPooledString8 *g_strInwardVelocity;
TPooledString8 *g_strLength;
TPooledString8 *g_strLevelUpDialogInputMap;
TPooledString8 *g_strLoop;
TPooledString8 *g_strLoopUVs;
TPooledString8 *g_strMagnitude;
TPooledString8 *g_strMaterialName;
TPooledString8 *g_strMaterialUVIndex;
TPooledString8 *g_strMaxAge;
TPooledString8 *g_strMaxAgeFrac;
TPooledString8 *g_strMaxEmitCount;
TPooledString8 *g_strMaxSpeed;
TPooledString8 *g_strMessage;
TPooledString8 *g_strMinAge;
TPooledString8 *g_strMinAgeFrac;
TPooledString8 *g_strMode;
TPooledString8 *g_strModel;
TPooledString8 *g_strModulate;
TPooledString8 *g_strName;
TPooledString8 *g_strPooledNamedAnimation;
TPooledString8 *g_strNamedAnimationSet;
TPooledString8 *g_strNumToPool;
TPooledString8 *g_strNumToPreEmit;
TPooledString8 *g_strOpaque;
TPooledString8 *g_strOvershadowIcon;
TPooledString8 *g_strParkManager;
TPooledString8 *g_strParticleInitAngle;
TPooledString8 *g_strParticleInitAngularSpeed;
TPooledString8 *g_strParticleInitColour;
TPooledString8 *g_strParticleInitSpeed;
TPooledString8 *g_strParticleLifeTime;
TPooledString8 *g_strParticleMaterial;
TPooledString8 *g_strParticleSize;
TPooledString8 *g_strPassFraction;
TPooledString8 *g_strPlayAnimation;
TPooledString8 *g_strPosition;
TPooledString8 *g_strPowerUpName;
TPooledString8 *g_strPowerUpTime;
TPooledString8 *g_strRadius;
TPooledString8 *g_strRate;
TPooledString8 *g_strReleaseGhostFist;
TPooledString8 *g_strRender;
TPooledString8 *g_strShadow;
TPooledString8 *g_strSlam;
TPooledString8 *g_strSlide;
TPooledString8 *g_strSlowTime;
TPooledString8 *g_strSound;
TPooledString8 *g_strSpawnType;
TPooledString8 *g_strSpeed;
TPooledString8 *g_strSpin;
TPooledString8 *g_strPooledSprite;
TPooledString8 *g_strStart;
TPooledString8 *g_strStartFiring;
TPooledString8 *g_strStatic;
TPooledString8 *g_strStop;
TPooledString8 *g_strStopFiring;
TPooledString8 *g_strStopSlowTime;
TPooledString8 *g_strSubtractive;
TPooledString8 *g_strSummon;
TPooledString8 *g_strSyncToEmitterPos;
TPooledString8 *g_strTarget;
TPooledString8 *g_strTargetDelay;
TPooledString8 *g_strTargetDuration;
TPooledString8 *g_strTargetRadius;
TPooledString8 *g_strTargetRelHeight;
TPooledString8 *g_strTargetSize;
TPooledString8 *g_strTargetXZDist;
TPooledString8 *g_strTest;
TPooledString8 *g_strTextureFileName;
TPooledString8 *g_strThis;
TPooledString8 *g_strTime;
TPooledString8 *g_strTimmyHealBox;
TPooledString8 *g_strTranslucent;
TPooledString8 *g_strType;
TPooledString8 *g_strUV;
TPooledString8 *g_strUVFramesPerSecond;
TPooledString8 *g_strVoice;
TPooledString8 *g_strWidth;
TPooledString8 *g_strAbilityPodChargeDp;
TPooledString8 *g_strAbilityPodChargeJn;
TPooledString8 *g_strAbilityPodChargeSb;
TPooledString8 *g_strAbilityPodChargeTt;
TPooledString8 *g_strAbilityPodGasCloseDp;
TPooledString8 *g_strAbilityPodGasCloseJn;
TPooledString8 *g_strAbilityPodGasCloseSb;
TPooledString8 *g_strAbilityPodGasCloseTt;
TPooledString8 *g_strAbilityPodGasCloudDp;
TPooledString8 *g_strAbilityPodGasCloudJn;
TPooledString8 *g_strAbilityPodGasCloudSb;
TPooledString8 *g_strAbilityPodGasCloudTt;
TPooledString8 *g_strAbilityPodGlowShadow;
TPooledString8 *g_strAirBlastGround;
TPooledString8 *g_strAirPuff;
TPooledString8 *g_strAirPuffFreeze;
TPooledString8 *g_strAirPuffFreezeHit;
TPooledString8 *g_strAirPuffMoving;
TPooledString8 *g_strAirPuffMovingBig;
TPooledString8 *g_strAirRing;
TPooledString8 *g_strAirTrail;
TPooledString8 *g_strAirVortex;
TPooledString8 *g_strAmbientBubbles;
TPooledString8 *g_strAnim;
TPooledString8 *g_strAnimBounce;
TPooledString8 *g_strAnimClose;
TPooledString8 *g_strAnimDefault;
TPooledString8 *g_strAnimIdle;
TPooledString8 *g_strAnimJump;
TPooledString8 *g_strAnimLoop;
TPooledString8 *g_strAnimMain;
TPooledString8 *g_strAnimMove;
TPooledString8 *g_strAnimOff;
TPooledString8 *g_strAnimOn;
TPooledString8 *g_strAnimOpen;
TPooledString8 *g_strAnimShake;
TPooledString8 *g_strAnimStamp;
TPooledString8 *g_strAwaken;
TPooledString8 *g_strBob;
TPooledString8 *g_strBobPaperplane;
TPooledString8 *g_strBobcs;
TPooledString8 *g_strBubble;
TPooledString8 *g_strBubbleBombCharged;
TPooledString8 *g_strBubbleBombExplosion;
TPooledString8 *g_strBubbleTrail;
TPooledString8 *g_strBubbles;
TPooledString8 *g_strBubblesShield;
TPooledString8 *g_strGenCalamitous1;
TPooledString8 *g_strGenCalamitous2;
TPooledString8 *g_strGenCrocker1;
TPooledString8 *g_strGenCrocker2;
TPooledString8 *g_strGenPlankton1;
TPooledString8 *g_strGenPlankton2;
TPooledString8 *g_strChained;
TPooledString8 *g_strChainedStruggle;
TPooledString8 *g_strCharge1;
TPooledString8 *g_strCharge2;
TPooledString8 *g_strCleftDecal;
TPooledString8 *g_strCleftguyFragments;
TPooledString8 *g_strCrockerbazookatrail;
TPooledString8 *g_strCrockerexplodeDustring;
TPooledString8 *g_strCrockerexplodeGround;
TPooledString8 *g_strCrockerfootFire;
TPooledString8 *g_strCrockerimplodeRing;
TPooledString8 *g_strCrockerimplodeSphere;
TPooledString8 *g_strCrockerspawnFiringglow;
TPooledString8 *g_strCrockerstarseeker;
TPooledString8 *g_strCrockerstarseekerExplosion;
TPooledString8 *g_strCrockerstarseekerFiringglow;
TPooledString8 *g_strCrockerstarseekerPuff;
TPooledString8 *g_strCrockerstarseekerTrail;
TPooledString8 *g_strCrockertoyzapFiringglow;
TPooledString8 *g_strDanny;
TPooledString8 *g_strDannycs;
TPooledString8 *g_strDdtrooperExplodeDark;
TPooledString8 *g_strDdtrooperExplodeLight;
TPooledString8 *g_strDdtrooperFiringglow;
TPooledString8 *g_strDdtrooperTrail;
TPooledString8 *g_strDeath;
TPooledString8 *g_strDeathIdle;
TPooledString8 *g_strDeathStart;
TPooledString8 *g_strDoor;
TPooledString8 *g_strDoubleDuplicate;
TPooledString8 *g_strDoubledupe;
TPooledString8 *g_strDripWater;
TPooledString8 *g_strDropglowMegahealth;
TPooledString8 *g_strDustPuff;
TPooledString8 *g_strDustRing;
TPooledString8 *g_strDustRingVlad;
TPooledString8 *g_strDustSkid;
TPooledString8 *g_strEmpty;
TPooledString8 *g_strEnemySpawn;
TPooledString8 *g_strExplosionBarrel;
TPooledString8 *g_strExplosionFairy;
TPooledString8 *g_strExplosionGlass;
TPooledString8 *g_strExplosionSparks;
TPooledString8 *g_strExplosionSparksGreen;
TPooledString8 *g_strExplosionSparksRed;
TPooledString8 *g_strExplosionVlad;
TPooledString8 *g_strExplosionWater;
TPooledString8 *g_strFacing;
TPooledString8 *g_strFastMissile;
TPooledString8 *g_strFentonpunch1;
TPooledString8 *g_strFentonpunch2;
TPooledString8 *g_strFentonpunch3;
TPooledString8 *g_strFireTorch;
TPooledString8 *g_strFlare;
TPooledString8 *g_strFlareExplosion;
TPooledString8 *g_strFlareFlash;
TPooledString8 *g_strFlareSmoke;
TPooledString8 *g_strFlareTrail;
TPooledString8 *g_strFlash;
TPooledString8 *g_strFlashPickupCommon;
TPooledString8 *g_strFlashPickupHealth;
TPooledString8 *g_strFlashPickupMisc;
TPooledString8 *g_strFlashPickupPower;
TPooledString8 *g_strFlashPickupToken;
TPooledString8 *g_strFlashSparks;
TPooledString8 *g_strFleabotBall;
TPooledString8 *g_strFleabotBallTrail;
TPooledString8 *g_strFleabotMissile;
TPooledString8 *g_strFleabotboss;
TPooledString8 *g_strFleabotbossBall;
TPooledString8 *g_strFleabotbossBallImpact;
TPooledString8 *g_strFleabotbossBallTrail;
TPooledString8 *g_strFleabotbossDustJumpdown;
TPooledString8 *g_strFleabotbossDustJumpup;
TPooledString8 *g_strFleabotbossExplosionSparks;
TPooledString8 *g_strFleabotbossRecharge;
TPooledString8 *g_strFleeLp;
TPooledString8 *g_strFormat;
TPooledString8 *g_strFreezeDecal;
TPooledString8 *g_strFreezeDecalCentre;
TPooledString8 *g_strFxCrockershield;
TPooledString8 *g_strFxDdaytroopermissile;
TPooledString8 *g_strFxDpshield;
TPooledString8 *g_strFxIcecube;
TPooledString8 *g_strFxInvulnerabilityshield;
TPooledString8 *g_strFxJnshield;
TPooledString8 *g_strFxLaserpulseeye;
TPooledString8 *g_strFxPhasesoldiercharge;
TPooledString8 *g_strFxPlanktonshield;
TPooledString8 *g_strFxSbshield;
TPooledString8 *g_strFxTtshield;
TPooledString8 *g_strFxVladchargemissile;
TPooledString8 *g_strFxVladshield;
TPooledString8 *g_strFxWalkershield;
TPooledString8 *g_strFxWalkershockwave;
TPooledString8 *g_strGeneratorSparks;
TPooledString8 *g_strGhostBlastFlash;
TPooledString8 *g_strGhostDeath;
TPooledString8 *g_strGhostFistChargeup;
TPooledString8 *g_strGhostFistFire;
TPooledString8 *g_strGhostfistStartrail;
TPooledString8 *g_strGhostfistStartrailcharged;
TPooledString8 *g_strGiantclam;
TPooledString8 *g_strGiantclamRumble;
TPooledString8 *g_strGiantclamSnap;
TPooledString8 *g_strGiantclamSpit;
TPooledString8 *g_strGloveSnowflake;
TPooledString8 *g_strGlow;
TPooledString8 *g_strGruntBall;
TPooledString8 *g_strGruntBallTrail;
TPooledString8 *g_strHarvesterCannonExplosion;
TPooledString8 *g_strHarvesterCraterBubbles;
TPooledString8 *g_strHarvesterWaterCannon;
TPooledString8 *g_strHeadStars;
TPooledString8 *g_strHeadStarsOrbit;
TPooledString8 *g_strHealthmegaorbits;
TPooledString8 *g_strIceRing;
TPooledString8 *g_strIceShredsFreeze;
TPooledString8 *g_strId;
TPooledString8 *g_strPooledIdle;
TPooledString8 *g_strIdle1;
TPooledString8 *g_strIdle2;
TPooledString8 *g_strIdleLp;
TPooledString8 *g_strJackfenton;
TPooledString8 *g_strJellyfish;
TPooledString8 *g_strJellyfishharvester;
TPooledString8 *g_strJfharvestAttack;
TPooledString8 *g_strJfharvestChase;
TPooledString8 *g_strJimmy;
TPooledString8 *g_strJimmyWpncone;
TPooledString8 *g_strJimmycs;
TPooledString8 *g_strJumpDown;
TPooledString8 *g_strJumpDownKarateSTATIC;
TPooledString8 *g_strJumpDownSTATIC;
TPooledString8 *g_strJumpEnd;
TPooledString8 *g_strJumpEndKarateSTATIC;
TPooledString8 *g_strJumpEndSTATIC;
TPooledString8 *g_strJumpStart;
TPooledString8 *g_strJumpStartSTATIC;
TPooledString8 *g_strJumpUp;
TPooledString8 *g_strJumpUpKarateSTATIC;
TPooledString8 *g_strJumpUpSTATIC;
TPooledString8 *g_strJumpSlam;
TPooledString8 *g_strJumpSlamBob;
TPooledString8 *g_strJumpSlamCleft;
TPooledString8 *g_strPooledKnockBack;
TPooledString8 *g_strKnockDown;
TPooledString8 *g_strKnockStand;
TPooledString8 *g_strLabels;
TPooledString8 *g_strLaser;
TPooledString8 *g_strLaserExplosion;
TPooledString8 *g_strLaserFlash;
TPooledString8 *g_strLuper;
TPooledString8 *g_strLure;
TPooledString8 *g_strMat;
TPooledString8 *g_strMatlib;
TPooledString8 *g_strMegahealthPickupGround;
TPooledString8 *g_strMegapowerPickupGround;
TPooledString8 *g_strMinifleabot;
TPooledString8 *g_strMouthSpray;
TPooledString8 *g_strNull;
TPooledString8 *g_strOpen;
TPooledString8 *g_strPhaseGlow;
TPooledString8 *g_strPhaseSoldierExplodeDark;
TPooledString8 *g_strPhaseSoldierExplodeLight;
TPooledString8 *g_strPhaseSoldierSummon;
TPooledString8 *g_strPhaseSoldierSummonChargeup;
TPooledString8 *g_strPhasein;
TPooledString8 *g_strPhaseout;
TPooledString8 *g_strPickupDamage;
TPooledString8 *g_strPickupInvul;
TPooledString8 *g_strPickupUnlimitedPower;
TPooledString8 *g_strPickupUnlimitedPowerDown;
TPooledString8 *g_strPlank;
TPooledString8 *g_strPlanktonBallImpact;
TPooledString8 *g_strPlanktonBallTrail;
TPooledString8 *g_strPlanktonExplosionSparks;
TPooledString8 *g_strPlanktonLaserBubbles;
TPooledString8 *g_strPlanktonLaserExplosion;
TPooledString8 *g_strPlanktonLaserFlash;
TPooledString8 *g_strPlanktonLaserGround;
TPooledString8 *g_strPlayerDoubleDamage;
TPooledString8 *g_strPlayerPickupDamageboost;
TPooledString8 *g_strPlayerPickupInvulnerability;
TPooledString8 *g_strPlayerPickupMegahealth;
TPooledString8 *g_strPlayerPickupMegapower;
TPooledString8 *g_strPlayerUnlimitedPower;
TPooledString8 *g_strPooferPuff;
TPooledString8 *g_strPooferStar;
TPooledString8 *g_strPooferStarExplosion;
TPooledString8 *g_strPopper;
TPooledString8 *g_strPopperMineExplodeDark;
TPooledString8 *g_strPopperMineExplodeLight;
TPooledString8 *g_strPopperMineShockwave;
TPooledString8 *g_strPowerup;
TPooledString8 *g_strPowerupmegaorbits;
TPooledString8 *g_strPowerupunlimitedorbits;
TPooledString8 *g_strQBackHair;
TPooledString8 *g_strRecoil;
TPooledString8 *g_strRemedyProjectile;
TPooledString8 *g_strRemedyRain;
TPooledString8 *g_strRemedySparks;
TPooledString8 *g_strRemedyTrail;
TPooledString8 *g_strRunLp;
TPooledString8 *g_strSeesaw;
TPooledString8 *g_strSelection;
TPooledString8 *g_strPooledShadow;
TPooledString8 *g_strShieldBreakBob;
TPooledString8 *g_strShieldBreakDanny;
TPooledString8 *g_strShieldBreakJimmy;
TPooledString8 *g_strShieldBreakTimmy;
TPooledString8 *g_strShock;
TPooledString8 *g_strShockwave;
TPooledString8 *g_strShockwaveFleabot;
TPooledString8 *g_strShockwavePhaseSholdier;
TPooledString8 *g_strShockwaveVlad;
TPooledString8 *g_strShoot;
TPooledString8 *g_strShootLeft;
TPooledString8 *g_strShootRight;
TPooledString8 *g_strSlowMissile;
TPooledString8 *g_strSmokeTorch;
TPooledString8 *g_strSoakSlamImpact;
TPooledString8 *g_strSoakSlamRipples;
TPooledString8 *g_strSoundbanks;
TPooledString8 *g_strSpark;
TPooledString8 *g_strSpawn;
TPooledString8 *g_strPooledSpin;
TPooledString8 *g_strPooledSplashShieldImpact;
TPooledString8 *g_strSprinkler;
TPooledString8 *g_strStarTrail;
TPooledString8 *g_strStarsShield;
TPooledString8 *g_strStarsShieldImpact;
TPooledString8 *g_strStartRecharge;
TPooledString8 *g_strStartTurn;
TPooledString8 *g_strStopRecharge;
TPooledString8 *g_strStunnedFlinch;
TPooledString8 *g_strStunnedLp;
TPooledString8 *g_strStunnedWalk;
TPooledString8 *g_strPooledSummon;
TPooledString8 *g_strSwitch;
TPooledString8 *g_strTimmy;
TPooledString8 *g_strTimmychin;
TPooledString8 *g_strTimmycs;
TPooledString8 *g_strTurnLeft;
TPooledString8 *g_strTurnRight;
TPooledString8 *g_strPooledType;
TPooledString8 *g_strUnfold;
TPooledString8 *g_strVlad;
TPooledString8 *g_strVladCluster;
TPooledString8 *g_strVladFastMissileTrail;
TPooledString8 *g_strVladFistChargeup;
TPooledString8 *g_strVladFistFire;
TPooledString8 *g_strVladMissile;
TPooledString8 *g_strVladMissileExplosionSparks;
TPooledString8 *g_strVladMissileImpact;
TPooledString8 *g_strVladMissileTrail;
TPooledString8 *g_strVladShield;
TPooledString8 *g_strWalkLp;
TPooledString8 *g_strWalker;
TPooledString8 *g_strWalkerChainsExplosion;
TPooledString8 *g_strWalkerChainsOrbit;
TPooledString8 *g_strWalkerDash;
TPooledString8 *g_strWalkerDashcharge;
TPooledString8 *g_strWalkerDustTrail;
TPooledString8 *g_strWalkerGhostblast;
TPooledString8 *g_strWalkerJumpslam;
TPooledString8 *g_strWalkerSlam;
TPooledString8 *g_strWaterSpray;
TPooledString8 *g_strWaterSprayRipples;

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
    { &g_strGenCalamitous1, "calamitous_gen_calamitous1" },
    { &g_strGenCalamitous2, "calamitous_gen_calamitous2" },
    { &g_strGenCrocker1, "calamitous_gen_crocker1" },
    { &g_strGenCrocker2, "calamitous_gen_crocker2" },
    { &g_strGenPlankton1, "calamitous_gen_plankton1" },
    { &g_strGenPlankton2, "calamitous_gen_plankton2" },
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
