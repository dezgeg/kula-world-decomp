#include "common.h"

typedef struct ItemState {
    int collisionDistance;
    int type;
    MATRIX matrix;
    SVECTOR pos;
} ItemState;

extern int GetButtonsFromReplay(void);
extern int GetRotationIndexFromVector(SVECTOR vec);
extern int IsCollidingWithEnemy(SVECTOR pos);
extern int IsVecWithinPlatformBounds(SVECTOR* pos, int entityOffset, int tolerance);
extern void CalcLevelBounds(Player* player);
extern void CalcPlayerMatrixesAndDrawPlayer(Player* player);
extern void CalcWhatPlayerIsStandingOn(Player* player);
extern void CheckPlayerJumpingStuff(Player* player);
extern void CreateAllItemDispLists(void);
extern void CreateItemsFromLevelData(void);
extern void HandleItemTouching(Player* player);
extern void HandlePauseModeRotationEffect(Player* player);
extern void HandlePlayerMovementStuff(Player* player);
extern void HandleSpecialCubeTypes(Player* player);
extern void HandleViewportRotationStart(Player* player);
extern void InitEnemies(void);
extern void MoveMovingPlatforms(SVECTOR pos);
extern void ProcessCameraAndMovement(Player* player);
extern void ProcessMovement(Player* player);
extern void RecordButtonsToDevkit(int buttons);
extern void RenderEnemies(void);
extern void ResetPlayerVars(Player* player);
extern void ResetVibration(void);
extern void SetPlayerRotation(int cubeSide, int rotation, Player* player);
extern void SetVec184ToVec54(Player* player);
extern void SndMuteAllTaggedVoices(void);
extern void SndPlaySfx(int sfx, int tag, SVECTOR* dir, int volume);
extern void StartMovementIfNeeded(Player* player);
extern void UpdateEnemies(SVECTOR pos);
extern void UpdatePlayerSurroundingBlocks(Player* player);
extern void UpdateSubpixelPositions(Player* player);
extern void WriteToDevkit(int param_1);

extern int buttonSaveReplayMode;
extern int cameraIndex;
extern int curWorld;
extern int inGetReadyScreen;
extern int isPaused;
extern int levelEndReason;
extern int levelTimeLeft;
extern int numCameras;
extern int numKeysRemaining;
extern int specialLevelType;
extern int twoPlayerWhichPlayer;
extern InvisBlockVisibility invisBlockVisibility;
extern Player thePlayer;
extern short copycatNewOrCopyMoves;
extern short* entityData;
extern short hasParticleType3Active;
extern short* levelData;
extern short numEntities;
extern uint fruitsCollectedBitmask;

SVECTOR ZERO_SVECTOR_a2df4 = { 0, 0, 0, 0 };
SVECTOR hourglassHudParticlePos = { 160, 26 + 2 * VID_NTSC, -1, 0 };
SVECTOR fruit1ScreenSpaceParticlesPos = { 208, SCREEN_HEIGHT - 23, -1, 0 };
SVECTOR fruit2ScreenSpaceParticlesPos = { 228, SCREEN_HEIGHT - 24, -1, 0 };
SVECTOR fruit3ScreenSpaceParticlesPos = { 253, SCREEN_HEIGHT - 24, -1, 0 };
SVECTOR fruit4ScreenSpaceParticlesPos = { 278, SCREEN_HEIGHT - 24, -1, 0 };
SVECTOR fruit5ScreenSpaceParticlesPos = { 299, SCREEN_HEIGHT - 22, -1, 0 };
SVECTOR transporterParticlesPos = { 160, 180 - 14 * VID_NTSC, -1, 0 };
SVECTOR unusedParticlesPos1 = { 160, 112, -1, 0 };
SVECTOR unusedParticlesPos2 = { 160, 240, -1, 0 };
int curController = 0;
int gameMode = 0;
short turnDelayEnabled = 1;
short padCross = 0;
short padUp = 0;

ItemState itemState[256];
short copycatMoves[1024];
int ballTextureIndex;
int shouldMarkCubesVisited;
short isPausedOrWaitingForRestart;
short pauseForStartPress;
#if !VER_EU
short isAirborneOverBounceBlock;
#endif
uint controllerButtons;
uint prevControllerButtons;

STATIC_FOR_GP_ACCESS int levelExitEntityOffset;
STATIC_FOR_GP_ACCESS int levelHiddenExitEntityOffset;
STATIC_FOR_GP_ACCESS int levelWon[2];
STATIC_FOR_GP_ACCESS int unusedLevelWon;
STATIC_FOR_GP_ACCESS short fireSoundTimer;
static int prevButtons;
static short copycatIdleTimer;
static short copycatStateVar;
static short numCopycatMoves;
static short specialLevelBallIndex;
static short timerBeforeJumpOrRoll;
static short unusedNumCopycatRounds;
static SVECTOR initPlayerFacingVec;
static SVECTOR initPlayerGravityVec;
static SVECTOR initPlayerRightVec;
static SVECTOR playerCombinedPos;

#define CUBE_TYPE_AT(x, y, z) levelData[(x) * 1156 + (y) * 34 + (z)]

void CreateItemsFromLevelData(void) {
    int i, j, k;
    int eoff;

    levelHiddenExitEntityOffset = -1;
    k = 0;

    for (i = 0; i < numEntities; i++) {
        if (entityData[i * 128] >= 5) {
            continue;
        }
        for (j = 0; j < 6; j++) {
            int shouldCreate = 1;
            eoff = i * 128 + j * 16;

            itemState[k].type = 0;

            switch (entityData[eoff + 1]) {
                case OBJ_APPLE:
                case OBJ_WATERMELON:
                case OBJ_PUMPKIN:
                case OBJ_BANANA:
                case OBJ_STRAWBERRY:
                    itemState[k].collisionDistance = 32400;
                    itemState[k].type = 1;
                    entityData[eoff + 9] = 386;
                    if (!(fruitsCollectedBitmask & 0x10))
                        entityData[eoff + 1] = OBJ_STRAWBERRY;
                    if (!(fruitsCollectedBitmask & 0x08))
                        entityData[eoff + 1] = OBJ_BANANA;
                    if (!(fruitsCollectedBitmask & 0x04))
                        entityData[eoff + 1] = OBJ_PUMPKIN;
                    if (!(fruitsCollectedBitmask & 0x02))
                        entityData[eoff + 1] = OBJ_WATERMELON;
                    if (!(fruitsCollectedBitmask & 0x01))
                        entityData[eoff + 1] = OBJ_APPLE;
                    break;
                case OBJ_LETHARGY_PILL:
                case OBJ_BOUNCY_PILL:
                case OBJ_INVINCIBILITY_PILL:
                case OBJ_SUNGLASSES:
                    itemState[k].collisionDistance = 25600;
                    itemState[k].type = 1;
                    entityData[eoff + 9] = 386;
                    break;
                case OBJ_COIN:
                    itemState[k].collisionDistance = 25600;
                    itemState[k].type = 1;
                    entityData[eoff + 9] = 406;
                    break;
                case OBJ_SPIKE_TRAP:
                    itemState[k].collisionDistance = 25600;
                    itemState[k].type = 1;
                    entityData[eoff + 9] = 416;
                    break;
                case OBJ_HOURGLASS:
                    itemState[k].collisionDistance = 25600;
                    itemState[k].type = 1;
                    entityData[eoff + 9] = 436;
                    break;
                case OBJ_GEM:
                    itemState[k].collisionDistance = 25600;
                    itemState[k].type = 1;
                    if (entityData[eoff + 3] == 0) {
                        entityData[eoff + 9] = 386;
                    } else {
                        entityData[eoff + 9] = 436;
                    }
                    break;
                case OBJ_EXIT:
                    levelExitEntityOffset = eoff;
                    entityData[eoff + 3] = 1;
                    entityData[eoff + 9] = 500;
                    break;
                case OBJ_HIDDEN_EXIT:
                    levelHiddenExitEntityOffset = eoff;
                    entityData[eoff + 4] = 0;
                    entityData[eoff + 9] = 500;
                    break;
                case OBJ_KEY:
                    itemState[k].collisionDistance = 22500;
                    numKeysRemaining++;
                    itemState[k].type = 1;
                    entityData[eoff + 9] = 386;
                    break;
                case OBJ_BOUNCEPAD:
                    entityData[eoff + 11] = 16;
                    entityData[eoff + 9] = 256;
                    break;
                case OBJ_TRANSPORTER:
                case OBJ_BUTTON:
                case OBJ_MOVING_SPIKE:
                case OBJ_SPIKE:
                case OBJ_ARROW:
                    entityData[eoff + 9] = 256;
                    break;
                default:
                    shouldCreate = 0;
                    break;
            }

            if (shouldCreate) {
                entityData[eoff + 11] = rand(4095);
                if (entityData[eoff + 1] == OBJ_BOUNCEPAD) {
                    entityData[eoff + 11] = 16;
                }
                entityData[eoff + 12] = rand(4095);
                entityData[eoff + 13] = rand(4095);
                entityData[eoff + 5] = k;

                itemState[k].matrix.t[0] = entityData[i * 128 + 125] << 9;
                itemState[k].matrix.t[1] = entityData[i * 128 + 126] << 9;
                itemState[k].matrix.t[2] = entityData[i * 128 + 127] << 9;

                SetEntityRotation(&itemState[k].matrix, entityData[eoff + 2], j, entityData[eoff + 9]);
                k++;
            }
        }
    }

    if (levelHiddenExitEntityOffset == -1) {
        levelHiddenExitEntityOffset = levelExitEntityOffset;
    }
}

void InitLasers(void) {
    int i;
    int x;
    int y;
    int z;

    for (i = 0; i < numEntities * 128; i += 128) {
        if (entityData[i + 0] != OBJ_LASER)
            continue;
        x = entityData[i + 4];
        y = entityData[i + 5];
        z = entityData[i + 6];
        switch (entityData[i + 2]) {
            case 1:
                levelData[x * 1156 + y * 34 + z] = 0;
                for (x = entityData[i + 4] + 1; x < entityData[i + 7]; x++) {
                    levelData[x * 1156 + y * 34 + z] = -2;
                }
                levelData[x * 1156 + y * 34 + z] = 0;
                break;
            case 2:
                levelData[x * 1156 + y * 34 + z] = 0;
                for (y = entityData[i + 5] + 1; y < entityData[i + 8]; y++) {
                    levelData[x * 1156 + y * 34 + z] = -2;
                }
                levelData[x * 1156 + y * 34 + z] = 0;
                break;
            case 5:
                levelData[x * 1156 + y * 34 + z] = 0;
                for (z = entityData[i + 6] + 1; z < entityData[i + 9]; z++) {
                    levelData[x * 1156 + y * 34 + z] = -2;
                }
                levelData[x * 1156 + y * 34 + z] = 0;
                break;
        }
    }
}

void ResetCopycatMode(int param_1) {
    int i;

    for (i = 0; i < 1024; i++) {
        copycatMoves[i] = -1;
    }

    numCopycatMoves = 1;
    curController = param_1;
    ballTextureIndex = param_1;
    unusedNumCopycatRounds = 0;
    copycatNewOrCopyMoves = 1;
}

void LevelInit(void) {
    int i, j;

#if VER_JP
    suppressPadUp = 0;
#endif

    if (gameMode == 1) {
        thePlayer.movementInhibitTimer = 10;
        copycatNewOrCopyMoves = 0;
        copycatStateVar = 0;
        timerBeforeJumpOrRoll = 0;
        copycatIdleTimer = 0;
        thePlayer.copycatMoveIndex = 0;
        numCopycatMoves += 2;
        unusedNumCopycatRounds++;
    }

#if VER_JP
    thePlayer.startTurningLeftNextFrame = 0;
    thePlayer.startTurningRightNextFrame = 0;
    anyButtonPressed = 0;
#endif
    fireSoundTimer = 0;
    numKeysRemaining = 0;
    levelEndReason = 0;
    levelWon[0] = 0;
    levelWon[1] = 0;

    ScanLevelDataForMovingBlocks2();
    MoveMovingPlatforms(thePlayer.finePos);
    InitEnemies();

    thePlayer.sunglassTimer = -1;
    thePlayer.lethargyTimer = -1;
    thePlayer.invulnerabilityTimer = -1;
    thePlayer.bounceTimer = -1;
#if !VER_EU
    isAirborneOverBounceBlock = 0;
#endif

    thePlayer.debugCameraMode = 0;
    thePlayer.turnDelayTimer = 0;
    thePlayer.ballBlinking = 0;
    thePlayer.isRotatingViewport = 0;
    thePlayer.dying = 0;
    thePlayer.field_2bc = 0;
    thePlayer.ballMorphShape = 0;
    thePlayer.flatteningTimer = 0;
    thePlayer.startedIceSfx = 0;
    thePlayer.delayedLevelEndReason = 0;
    thePlayer.jumpingOnMovingPlatform = 0;
    thePlayer.onMovingPlatform = 0;
    thePlayer.alreadyProcessedEntityAction = 0;
    thePlayer.movementInhibitTimer = 20;
    thePlayer.forcedRollForwardTimer = 0;
    thePlayer.turnDirection = 0;
    thePlayer.rollingForward = 0;
    thePlayer.jumpingInplaceOnTopOfMovingPlatform = 0;
    thePlayer.jumping = 0;
    thePlayer.longJump = 0;
    thePlayer.onGround = 0;
    thePlayer.fireTimer = 0;
    thePlayer.acidTimer = 0;
    thePlayer.iceColorChangeTimer = 0;

    thePlayer.cameraR1R2TurnDirection = ZERO_SVECTOR_a2df4;
    thePlayer.cameraR1TurnAmount = ZERO_SVECTOR_a2df4;
    thePlayer.svec54 = ZERO_SVECTOR_a2df4;

    pauseForStartPress = 0;
    if (entityData[numEntities * 128] == 666) {
        levelTimeLeft = entityData[numEntities * 128 + 6] * (VER_JP ? 60 : 50);
    } else {
        levelTimeLeft = VER_JP ? 119 * FPS : 99 * 50;
    }

    if (VER_JP && levelTimeLeft == 99 * FPS) {
        levelTimeLeft = 119 * FPS;
    }

    CreateItemsFromLevelData();

    if (numKeysRemaining == 0 && gameMode != 1) {
        shouldMarkCubesVisited = 1;
    } else {
        shouldMarkCubesVisited = 0;
    }

    ballTextureIndex = curWorld;
    if (shouldMarkCubesVisited != 0) {
        ballTextureIndex = specialLevelBallIndex + 10;
    }

    specialLevelBallIndex = (specialLevelBallIndex + 1) % 3;

    if (specialLevelType == 2) {
        ballTextureIndex = 13;
    }

    if (gameMode == 1) {
        ballTextureIndex = curController;
    }

    if (gameMode == 2) {
        ballTextureIndex = twoPlayerWhichPlayer;
    }

    for (i = 0; i < numEntities; i++) {
        if (entityData[i * 128] >= 5) {
            continue;
        }
        for (j = 0; j < 6; j++) {
            if (entityData[i * 128 + j * 16 + 1] == OBJ_PLAYER_SPAWN_PAUSED || entityData[i * 128 + j * 16 + 1] == OBJ_PLAYER_SPAWN) {
                SetPlayerRotation(j, entityData[i * 128 + j * 16 + 2], &thePlayer);

                thePlayer.perspVec1 = thePlayer.rightVec;
                thePlayer.perspVec3 = thePlayer.facingDir;
                thePlayer.perspVec2 = thePlayer.gravityDir;

                SetPlayerMatrix6(&thePlayer);

                thePlayer.jumpStartPos.vx = entityData[i * 128 + 125] * 512 + thePlayer.gravityDir.vx * 256;
                thePlayer.jumpStartPos.vy = entityData[i * 128 + 126] * 512 + thePlayer.gravityDir.vy * 256;
                thePlayer.jumpStartPos.vz = entityData[i * 128 + 127] * 512 + thePlayer.gravityDir.vz * 256;

                thePlayer.finePos = thePlayer.jumpStartPos;

                CalcWhatPlayerIsStandingOn(&thePlayer);
                ResetPlayerVars(&thePlayer);
                HandlePlayerMovementStuff(&thePlayer);

                if (entityData[i * 128 + j * 16 + 1] == OBJ_PLAYER_SPAWN_PAUSED) {
                    entityData[i * 128 + j * 16 + 1] = OBJ_TIMER_PAUSE;
                }
            }
        }
    }
    CalcLevelBounds(&thePlayer);
}

void ProcessPlayer(void) {
    int fireVibration;

    SubtractLevelTimer(1);
    if (VER_JP ? (gameMode == 1) : 1) {
        if (isPausedOrWaitingForRestart != 0) {
            isPausedOrWaitingForRestart++;
        }
        if (isPausedOrWaitingForRestart == 20) {
            isPausedOrWaitingForRestart = 0;
        }

        if (copycatStateVar == 1 && thePlayer.startTurningTo == 0 && thePlayer.howMoving198 == NOT_MOVING) {
            thePlayer.delayedLevelEndReason = LEVEL_END_EXIT;
            thePlayer.movementInhibitTimer = 25;
            copycatStateVar = 0;
#if !VER_JP
            curController = (curController + 1) % 2;
#endif
        }

        if (copycatStateVar == 2 && thePlayer.startTurningTo == 0 && thePlayer.howMoving198 == NOT_MOVING) {
            thePlayer.delayedLevelEndReason = LEVEL_END_WRONG_MOVE;
            thePlayer.movementInhibitTimer = 25;
#if VER_JP
            SndPlaySfx(0x7a, 0, &ZERO_SVECTOR_a2df4, 7000);
#endif
            copycatStateVar = 0;
#if VER_JP
            Vibrate99(1, 255, FRAMES(5));
#endif
        }
    }

    if (thePlayer.movementInhibitTimer != 0) {
        thePlayer.movementInhibitTimer--;
        thePlayer.rollingForward = 0;
        thePlayer.turnDirection = 0;
        thePlayer.jumping = 0;

        if (thePlayer.delayedLevelEndReason == LEVEL_END_BURNED) {
            thePlayer.flatteningTimer += 210;
        }
        if (thePlayer.delayedLevelEndReason == LEVEL_END_SPIKED && thePlayer.movementInhibitTimer == 1) {
            levelEndReason = LEVEL_END_SPIKED;
        }
        if (thePlayer.delayedLevelEndReason == LEVEL_END_MELTED) {
            thePlayer.acidTimer += 300;
        }
        if (thePlayer.movementInhibitTimer == 0) {
            levelWon[cameraIndex] = thePlayer.delayedLevelEndReason;
#if VER_JP
            if (gameMode == 1 && thePlayer.delayedLevelEndReason == LEVEL_END_EXIT) {
                curController = (curController + 1) % 2;
            }
#endif
        }
    }

    if (thePlayer.forcedRollForwardTimer != 0) {
        thePlayer.forcedRollForwardTimer--;
        thePlayer.rollingForward = 1;
        thePlayer.turnDirection = 0;
        thePlayer.jumping = 0;
    }

    if (thePlayer.movementInhibitTimer <= 0 && thePlayer.forcedRollForwardTimer <= 0 && thePlayer.faceTypePlayerStandingOn != OBJ_BOUNCEPAD) {
        HandlePlayerButtons(&thePlayer);
    }

    if (levelWon[cameraIndex] == LEVEL_END_EXIT) {
        thePlayer.rollingForward = 0;
        thePlayer.turnDirection = 0;
        thePlayer.jumping = 0;
    }

    if (thePlayer.bounceTimer > (VID_NTSC ? 838 : 698) && thePlayer.howMoving198 == ROLLING) {
        thePlayer.jumping = 0;
        thePlayer.rollingForward = 0;
        thePlayer.bounceTimer++;
    }

    if (levelWon[cameraIndex] == LEVEL_END_EXIT) {
        if (numCameras == 1 || (levelWon[0] == LEVEL_END_EXIT && levelWon[1] == LEVEL_END_EXIT)) {
            levelEndReason = levelWon[cameraIndex];
        }
    } else if (levelWon[cameraIndex] != 0) {
        levelEndReason = levelWon[cameraIndex];
    }

    if (thePlayer.movementInhibitTimer < 1000) {
        playerCombinedPos.vx = thePlayer.finePos.vx + thePlayer.svec54.vx;
        playerCombinedPos.vy = thePlayer.finePos.vy + thePlayer.svec54.vy;
        playerCombinedPos.vz = thePlayer.finePos.vz + thePlayer.svec54.vz;

        MoveMovingPlatforms(playerCombinedPos);
        if (thePlayer.delayedLevelEndReason != LEVEL_END_CAPTURED) {
            UpdateEnemies(playerCombinedPos);
        }
        if (isPausedOrWaitingForRestart == 0) {
            HandleSpecialCubeTypes(&thePlayer);
        }
    }

    if (thePlayer.fireTimer > 0) {
        fireVibration = thePlayer.fireTimer / 25 + 40;
        if (fireVibration > 125) {
            Vibrate99(1, fireVibration, 1);
        } else {
            Vibrate99(0, fireVibration, 1);
        }
    }

    if (thePlayer.invulnerabilityTimer == -1) {
        if (IsCollidingWithEnemy(thePlayer.finePos) && thePlayer.delayedLevelEndReason != LEVEL_END_CAPTURED) {
            SndPlaySfx(SFX_CAPTURED, 0, &ZERO_SVECTOR_a2df4, 7000);
            Vibrate99(1, 255, FRAMES(10));
            thePlayer.dying = 1;
            thePlayer.movementInhibitTimer = 10;
            thePlayer.movementVelocity = 0;
            thePlayer.rotX = 0;
            thePlayer.delayedLevelEndReason = LEVEL_END_CAPTURED;
            thePlayer.ballBlinking = 1;
        }
    }

    thePlayer.onGround = 0;
    StartMovementIfNeeded(&thePlayer);
    ProcessMovement(&thePlayer);
    CalcWhatPlayerIsStandingOn(&thePlayer);
    UpdateSubpixelPositions(&thePlayer);

    if ((u16)(thePlayer.subpixelPositionOnCube.vz - 156) > 200 ||
        thePlayer.subpixelPositionOnCube.vx >= 357 ||
        thePlayer.subpixelPositionOnCube.vx < 156) {
        thePlayer.alreadyProcessedEntityAction = 0;
    }

    HandleViewportRotationStart(&thePlayer);
    CheckPlayerJumpingStuff(&thePlayer);
    SetVec184ToVec54(&thePlayer);

    if (thePlayer.playerHasControl == 1 && isPausedOrWaitingForRestart == 0) {
        HandleItemTouching(&thePlayer);
    }

    ProcessCameraAndMovement(&thePlayer);
    SetPlayerMatrix6(&thePlayer);

    invisBlockVisibility.pos[0] = thePlayer.finePos.vx + thePlayer.svec54.vx;
    invisBlockVisibility.pos[1] = thePlayer.finePos.vy + thePlayer.svec54.vy;
    invisBlockVisibility.pos[2] = thePlayer.finePos.vz + thePlayer.svec54.vz;
}

static SVECTOR ProcessEnemiesRenderItemsAndCheckFellOff_playerBlockPos;
#define playerBlockPos ProcessEnemiesRenderItemsAndCheckFellOff_playerBlockPos
void ProcessEnemiesRenderItemsAndCheckFellOff(void) {
    RenderEnemies();
    if (!isPaused && levelEndReason == 0 && !inGetReadyScreen) {
        CalcPlayerMatrixesAndDrawPlayer(&thePlayer);
    }
    CreateAllItemDispLists();

    playerBlockPos.vx = (thePlayer.finePos.vx + (thePlayer.gravityDir.vx << 8) + 0x100) >> 9;
    playerBlockPos.vy = (thePlayer.finePos.vy + (thePlayer.gravityDir.vy << 8) + 0x100) >> 9;
    playerBlockPos.vz = (thePlayer.finePos.vz + (thePlayer.gravityDir.vz << 8) + 0x100) >> 9;

    if (playerBlockPos.vx < -1 || playerBlockPos.vx > 35 || playerBlockPos.vy < -1 || playerBlockPos.vy > 35 || playerBlockPos.vz < -1 || playerBlockPos.vz > 35) {
        levelEndReason = LEVEL_END_FELL_OFF;
    }

    if (pauseForStartPress == 1 && levelEndReason == 0) {
        pauseForStartPress = 0;
        isPaused = 1;
    }
}
#undef playerBlockPos

void SetPausedOrWaitingForRestart(void) {
    isPausedOrWaitingForRestart = 1;
    HandlePauseModeRotationEffect(&thePlayer);
}

void RenderItems_() {
    CreateAllItemDispLists();
}

static short HandlePlayerButtons_copycatMove;
#define copycatMove HandlePlayerButtons_copycatMove
static short HandlePlayerButtons_turnDelayFrames;
#define turnDelayFrames HandlePlayerButtons_turnDelayFrames
void HandlePlayerButtons(Player* player) {
    if (turnDelayEnabled) {
        turnDelayFrames = 6;
    } else {
        turnDelayFrames = 0;
    }

    switch (buttonSaveReplayMode) {
        case 1:
            if (controllerButtons & PAD_CIRCLE) {
                WriteToDevkit(0);
            } else {
                RecordButtonsToDevkit((short)controllerButtons);
            }
            break;
        case 2:
            controllerButtons |= GetButtonsFromReplay();
            break;
    }
    player->jumping = 0;

    player->rollingForward = 0;
    player->turnDirection = 0;
    player->cameraR1R2TurnDirection.vy = 0;
    player->cameraR1R2TurnDirection.vx = 0;

    if (thePlayer.bounceTimer >= 0) {
        player->jumping = 1;
    }

    if ((controllerButtons & PAD_CROSS) && isPausedOrWaitingForRestart) {
        return;
    }

    prevButtons = prevControllerButtons;
    isPausedOrWaitingForRestart = 0;

    switch (gameMode) {
        case 0:
        case 2:
            if (!player->playerHasControl) {
                break;
            }

            if (player->startTurningTo == 0) {
                if (++player->turnDelayTimer > turnDelayFrames) {
                    prevButtons = 0;
                }
                if (player->startTurningLeftNextFrame == 1) {
                    player->startTurningLeftNextFrame = 0;
                    player->turnDelayTimer = 0;
                    player->turnDirection = 1;
                }
                if (player->startTurningRightNextFrame == 1) {
                    player->startTurningRightNextFrame = 0;
                    player->turnDelayTimer = 0;
                    player->turnDirection = -1;
                }
                if ((controllerButtons & PAD_L) & ~prevButtons) {
                    player->startTurningLeftNextFrame = 0;
                    player->turnDelayTimer = 0;
                    player->turnDirection = 1;
                }
                if ((controllerButtons & PAD_R) & ~prevButtons) {
                    player->startTurningRightNextFrame = 0;
                    player->turnDelayTimer = 0;
                    player->turnDirection = -1;
                }
            } else {
                player->turnDelayTimer = 0;
                if ((controllerButtons & PAD_L) & ~prevButtons) {
                    player->startTurningLeftNextFrame = 1;
                }
                if ((controllerButtons & PAD_R) & ~prevButtons) {
                    player->startTurningRightNextFrame = 1;
                }
            }

            if (thePlayer.bounceTimer >= 0) {
                if (controllerButtons & PAD_U) {
                    padUp = 1;
                }
                if (controllerButtons & PAD_CROSS) {
                    padCross = 1;
                }
                if (padUp == 1 || padCross == 1) {
                    timerBeforeJumpOrRoll++;
                } else {
                    timerBeforeJumpOrRoll = 0;
                }
                if (timerBeforeJumpOrRoll > 3) {
                    player->rollingForward = padUp;
                    if (padCross == 1 && padUp == 1 && player->longJump == 0 && player->howMoving198 != JUMPING_FORWARD) {
                        player->longJump = 1;
                    }
                    padCross = 0;
                    padUp = 0;
                }
            } else {
                if (controllerButtons & PAD_U) {
                    player->rollingForward = 1;
                }
                if (controllerButtons & PAD_CROSS) {
                    player->jumping = 1;
                }
            }
            break;

        case 1:
            if (!player->playerHasControl)
                break;
            if (copycatStateVar == 1)
                break;
            if (copycatStateVar == 2)
                break;
            if (player->howMoving198 == NOT_MOVING && player->startTurningTo == 0) {
                copycatIdleTimer++;
            } else {
                copycatIdleTimer = 0;
            }

            if (controllerButtons & PAD_U) {
                padUp = 1;
            }
            if (controllerButtons & PAD_CROSS) {
                padCross = 1;
            }
            if (padUp == 1 || padCross == 1) {
                timerBeforeJumpOrRoll++;
            }

            if (timerBeforeJumpOrRoll > 4) {
                player->jumping = padCross;
                player->rollingForward = padUp;
                timerBeforeJumpOrRoll = 0;
                padCross = 0;
                padUp = 0;
            }

            if (copycatIdleTimer < 3) {
                timerBeforeJumpOrRoll = 0;
                padCross = 0;
                padUp = 0;
                if (player->howMoving198 == NOT_MOVING && player->startTurningTo == 0) {
                    if (copycatMoves[player->copycatMoveIndex] == -1) {
                        copycatNewOrCopyMoves = 1;
                    } else {
                        copycatNewOrCopyMoves = 0;
                    }
                }
            }

            if (copycatIdleTimer < 6) {
                player->jumping = 0;
                player->turnDirection = 0;
                player->rollingForward = 0;
            } else {
                if (controllerButtons & PAD_L) {
                    player->turnDirection = 1;
                    copycatIdleTimer = 0;
                }
                if (controllerButtons & PAD_R) {
                    player->turnDirection = -1;
                    copycatIdleTimer = 0;
                }
            }

            if (player->rollingForward == 1 && !player->jumping && player->surroundingBlocks[0][2][1] < 0 &&
                (player->surroundingBlocks[0][1][0] >= 0 || player->surroundingBlocks[0][1][2] >= 0)) {
                player->rollingForward = 0;
            }

            if (player->turnDirection != 0 || player->rollingForward || player->jumping) {
                copycatMove = 0;
                if (player->turnDirection == -1)
                    copycatMove = 1;
                if (player->turnDirection == 1)
                    copycatMove |= 2;
                if (player->rollingForward == 1)
                    copycatMove |= 4;
                if (player->jumping == 1)
                    copycatMove |= 8;

                if (copycatMoves[player->copycatMoveIndex] == -1) {
                    copycatMoves[player->copycatMoveIndex] = copycatMove;
                    if (player->copycatMoveIndex == numCopycatMoves) {
                        copycatStateVar = 1;
                    }
                } else {
                    if (copycatMoves[player->copycatMoveIndex] != copycatMove) {
                        copycatStateVar = 2;
                    }
                }
                player->copycatMoveIndex++;
            }
            break;
    }

    if (controllerButtons & PAD_R1) {
        player->cameraR1R2TurnDirection.vx = -1;
    }
    if (controllerButtons & PAD_R2) {
        player->cameraR1R2TurnDirection.vx = 1;
    }
    if (player->rollingForward == 1) {
        player->cameraR1R2TurnDirection.vy = 0;
    }

    if ((controllerButtons & PAD_START) & ~prevControllerButtons) {
        pauseForStartPress = 1;
        SndMuteAllTaggedVoices();
#if !VER_EU
        ResetVibration();
#endif
    }

    if (player->debugCameraMode) {
#if !VER_US
        if ((controllerButtons & PAD_CIRCLE) & ~prevControllerButtons) {
            player->debugCameraMode = (player->debugCameraMode + 1) % 2;
        }
#endif

        player->debugCamY = 0;
        player->debugCamX = 0;
        if (controllerButtons & PAD_D)
            player->debugCamY = -25;
        if (controllerButtons & PAD_U)
            player->debugCamY = 25;
        if (controllerButtons & PAD_L)
            player->debugCamX = 32;
        if (controllerButtons & PAD_R)
            player->debugCamX = -32;

        if ((controllerButtons & PAD_L1) & ~prevControllerButtons)
            player->debugCameraParam -= 4;
        if ((controllerButtons & PAD_L2) & ~prevControllerButtons)
            player->debugCameraParam += 4;

        if (player->debugCameraParam > 19)
            player->debugCameraParam = 20;
        if (player->debugCameraParam < 5)
            player->debugCameraParam = 4;

        player->debugCamY %= 4096;
        player->debugCamX %= 4096;

        player->jumping = 0;
        player->rollingForward = 0;
        player->turnDirection = 0;
    }

    if (player->surroundingBlocks[0][2][1] < 0 && player->surroundingBlocks[0][1][0] < 0 &&
            player->surroundingBlocks[0][1][2] < 0 && player->faceTypePlayerStandingOn == OBJ_CRUMBLING_BLOCK_FACE &&
            player->jumping == 0 && player->movementVelocity > 0 && player->subpixelPositionOnCube.vz > 300) {

        player->rollingForward = 0;
        if (player->subpixelPositionOnCube.vz > 400) {
            player->finePos.vx += player->facingDir.vx * -40;
            player->finePos.vy += player->facingDir.vy * -40;
            player->finePos.vz += player->facingDir.vz * -40;
        }
        player->movementVelocity = 0;
    }

#if VER_JP
    if (player->surroundingBlocks[0][2][1] < 0 &&
        player->surroundingBlocks[0][1][0] < 0 &&
        player->surroundingBlocks[0][1][2] < 0 &&
        player->startTurningTo != 0) {

        suppressPadUp = 1;
        savedUnk60 = player->rollingForward;
        savedPadUp = padUp;
        padUp = 0;
        player->rollingForward = 0;
    } else if (suppressPadUp == 1) {
        player->rollingForward |= savedUnk60;
        padUp = savedPadUp;
        suppressPadUp = 0;
    }

    if (player->surroundingBlocks[1][2][1] >= -1 && player->startTurningTo != 0) {
        suppressPadUp2 = 1;
        savedUnk60 = player->rollingForward;
        savedPadUp = padUp;
        padUp = 0;
        player->rollingForward = 0;
    } else if (suppressPadUp2 == 1) {
        player->rollingForward |= savedUnk60;
        padUp = savedPadUp;
        suppressPadUp2 = 0;
    }
#endif
}
#undef copycatMove
#undef turnDelayFrames

static short CalcWhatPlayerIsStandingOn_blockType;
#define blockType CalcWhatPlayerIsStandingOn_blockType
static short CalcWhatPlayerIsStandingOn_i;
#define i CalcWhatPlayerIsStandingOn_i
static short CalcWhatPlayerIsStandingOn_j;
#define j CalcWhatPlayerIsStandingOn_j
static short CalcWhatPlayerIsStandingOn_k;
#define k CalcWhatPlayerIsStandingOn_k
static short CalcWhatPlayerIsStandingOn_x2;
#define x2 CalcWhatPlayerIsStandingOn_x2
static short CalcWhatPlayerIsStandingOn_y2;
#define y2 CalcWhatPlayerIsStandingOn_y2
static short CalcWhatPlayerIsStandingOn_z2;
#define z2 CalcWhatPlayerIsStandingOn_z2
static short CalcWhatPlayerIsStandingOn_blockX;
#define blockX CalcWhatPlayerIsStandingOn_blockX
static short CalcWhatPlayerIsStandingOn_blockY;
#define blockY CalcWhatPlayerIsStandingOn_blockY
static short CalcWhatPlayerIsStandingOn_blockZ;
#define blockZ CalcWhatPlayerIsStandingOn_blockZ
static SVECTOR CalcWhatPlayerIsStandingOn_playerBlockPos;
#define playerBlockPos CalcWhatPlayerIsStandingOn_playerBlockPos
void CalcWhatPlayerIsStandingOn(Player* player) {
    if (player->onMovingPlatform) {
        UpdatePlayerSurroundingBlocks(player);
        return;
    }
    playerBlockPos.vx = (player->finePos.vx + 256) >> 9;
    playerBlockPos.vy = (player->finePos.vy + 256) >> 9;
    playerBlockPos.vz = (player->finePos.vz + 256) >> 9;

    x2 = player->rightVec.vx + (playerBlockPos.vx - player->gravityDir.vx) - player->facingDir.vx;
    y2 = player->rightVec.vy + (playerBlockPos.vy - player->gravityDir.vy) - player->facingDir.vy;
    z2 = player->rightVec.vz + (playerBlockPos.vz - player->gravityDir.vz) - player->facingDir.vz;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 3; k++) {
                blockX = x2 + i * player->gravityDir.vx + j * player->facingDir.vx - k * player->rightVec.vx;
                blockY = y2 + i * player->gravityDir.vy + j * player->facingDir.vy - k * player->rightVec.vy;
                blockZ = z2 + i * player->gravityDir.vz + j * player->facingDir.vz - k * player->rightVec.vz;

                if (!(blockX >= 1 && blockY >= 1 && blockZ >= 1 && blockX <= 32 && blockY <= 32 && blockZ <= 32)) {
                    player->surroundingBlocks[i][j][k] = -1;
                } else {
                    blockType = player->surroundingBlocks[i][j][k] = levelData[blockX * 1156 + blockY * 34 + blockZ];

                    if (blockType >= 5 && entityData[(blockType - 5) * 128] == 5) {
                        if (i == 2 || j == 2) {
                            if (IsVecWithinPlatformBounds(&player->finePos, (blockType - 5) * 128, 100) == 0) {
                                player->surroundingBlocks[i][j][k] = -1;
                            }
                        } else {
                            player->surroundingBlocks[i][j][k] = -1;
                        }
                    }
                }
            }
        }
    }

    player->specialBlockIndexPlayerIsStandingOn = player->surroundingBlocks[0][1][1];

    if (player->specialBlockIndexPlayerIsStandingOn >= 5) {
        player->specialBlockIndexPlayerIsStandingOn = (player->specialBlockIndexPlayerIsStandingOn - 5) * 128;
        player->specialBlockSideOffsetPlayerIsStandingOn = player->specialBlockIndexPlayerIsStandingOn + GetRotationIndexFromVector(player->gravityDir) * 16;

        if (entityData[player->specialBlockIndexPlayerIsStandingOn] == OBJ_TRANSPORTER)
            player->faceTypePlayerStandingOn = OBJ_TRANSPORTER_BLOCK;
        if (entityData[player->specialBlockIndexPlayerIsStandingOn] == OBJ_CRUMBLING_BLOCK)
            player->faceTypePlayerStandingOn = OBJ_CRUMBLING_BLOCK_FACE;
        if (entityData[player->specialBlockIndexPlayerIsStandingOn] == OBJ_EXIT)
            player->faceTypePlayerStandingOn = OBJ_EXIT_BLOCK;
        if (entityData[player->specialBlockIndexPlayerIsStandingOn] == OBJ_FIRE_PATCH)
            player->faceTypePlayerStandingOn = OBJ_FIRE_PATCH;
        if (entityData[player->specialBlockIndexPlayerIsStandingOn] == OBJ_ICE_PATCH)
            player->faceTypePlayerStandingOn = OBJ_ICE_PATCH;
        if (entityData[player->specialBlockIndexPlayerIsStandingOn] == OBJ_INVISIBLE_PATCH)
            player->faceTypePlayerStandingOn = OBJ_INVISIBLE_PATCH_BLOCK;
        if (entityData[player->specialBlockIndexPlayerIsStandingOn] == OBJ_ACID_PATCH)
            player->faceTypePlayerStandingOn = OBJ_ACID_PATCH;
        if (entityData[player->specialBlockIndexPlayerIsStandingOn] == 0) {
            player->faceTypePlayerStandingOn = entityData[player->specialBlockSideOffsetPlayerIsStandingOn + 1];
        }
    } else {
        if (player->specialBlockIndexPlayerIsStandingOn == OBJ_FIRE_PATCH)
            player->faceTypePlayerStandingOn = OBJ_FIRE_PATCH;
        if (player->specialBlockIndexPlayerIsStandingOn == OBJ_ICE_PATCH)
            player->faceTypePlayerStandingOn = OBJ_ICE_PATCH;
        if (player->specialBlockIndexPlayerIsStandingOn == OBJ_INVISIBLE_PATCH)
            player->faceTypePlayerStandingOn = OBJ_INVISIBLE_PATCH_BLOCK;
        if (player->specialBlockIndexPlayerIsStandingOn == OBJ_ACID_PATCH)
            player->faceTypePlayerStandingOn = OBJ_ACID_PATCH;
        if (player->specialBlockIndexPlayerIsStandingOn == 0) {
            player->faceTypePlayerStandingOn = -1;
        }
        if (player->specialBlockIndexPlayerIsStandingOn == -1) {
            player->faceTypePlayerStandingOn = -1;
        }
        player->specialBlockIndexPlayerIsStandingOn = -1;
        player->specialBlockSideOffsetPlayerIsStandingOn = -1;
    }
}
#undef blockType
#undef i
#undef j
#undef k
#undef x2
#undef y2
#undef z2
#undef blockX
#undef blockY
#undef blockZ
#undef playerBlockPos

static int GetBlockAt_result;
#define result GetBlockAt_result
static int GetBlockAt_x;
#define x GetBlockAt_x
static int GetBlockAt_y;
#define y GetBlockAt_y
static int GetBlockAt_z;
#define z GetBlockAt_z
int GetBlockAt(SVECTOR* coord) {
    x = (coord->vx + 0x100) >> 9;
    y = (coord->vy + 0x100) >> 9;
    z = (coord->vz + 0x100) >> 9;

    if (x < 1 || y < 1 || z < 1 || x > 32 || y > 32 || z > 32) {
        return -1;
    } else {
        result = CUBE_TYPE_AT(x, y, z);
        return result;
    }
}
#undef result
#undef x
#undef y
#undef z

static SVECTOR UpdateSubpixelPositions_finePosMod512;
#define finePosMod512 UpdateSubpixelPositions_finePosMod512
void UpdateSubpixelPositions(Player* player) {
    finePosMod512.vx = (player->finePos.vx + 0x100) & 0x1FF;
    finePosMod512.vy = (player->finePos.vy + 0x100) & 0x1FF;
    finePosMod512.vz = (player->finePos.vz + 0x100) & 0x1FF;

    player->svec_154 = player->subpixelPositionOnCube;

    if (player->facingDir.vx == 1) {
        player->subpixelPositionOnCube.vz = finePosMod512.vx;
    }
    if (player->facingDir.vx == -1) {
        player->subpixelPositionOnCube.vz = 0x200 - finePosMod512.vx;
    }

    if (player->facingDir.vy == 1) {
        player->subpixelPositionOnCube.vz = finePosMod512.vy;
    }
    if (player->facingDir.vy == -1) {
        player->subpixelPositionOnCube.vz = 0x200 - finePosMod512.vy;
    }

    if (player->facingDir.vz == 1) {
        player->subpixelPositionOnCube.vz = finePosMod512.vz;
    }
    if (player->facingDir.vz == -1) {
        player->subpixelPositionOnCube.vz = 0x200 - finePosMod512.vz;
    }

    if (player->gravityDir.vx == 1) {
        player->subpixelPositionOnCube.vy = finePosMod512.vx;
    }
    if (player->gravityDir.vx == -1) {
        player->subpixelPositionOnCube.vy = 0x200 - finePosMod512.vx;
    }

    if (player->gravityDir.vy == 1) {
        player->subpixelPositionOnCube.vy = finePosMod512.vy;
    }
    if (player->gravityDir.vy == -1) {
        player->subpixelPositionOnCube.vy = 0x200 - finePosMod512.vy;
    }

    if (player->gravityDir.vz == 1) {
        player->subpixelPositionOnCube.vy = finePosMod512.vz;
    }
    if (player->gravityDir.vz == -1) {
        player->subpixelPositionOnCube.vy = 0x200 - finePosMod512.vz;
    }

    if (player->rightVec.vx == 1) {
        player->subpixelPositionOnCube.vx = finePosMod512.vx;
    }
    if (player->rightVec.vx == -1) {
        player->subpixelPositionOnCube.vx = 0x200 - finePosMod512.vx;
    }

    if (player->rightVec.vy == 1) {
        player->subpixelPositionOnCube.vx = finePosMod512.vy;
    }
    if (player->rightVec.vy == -1) {
        player->subpixelPositionOnCube.vx = 0x200 - finePosMod512.vy;
    }

    if (player->rightVec.vz == 1) {
        player->subpixelPositionOnCube.vx = finePosMod512.vz;
    }
    if (player->rightVec.vz == -1) {
        player->subpixelPositionOnCube.vx = 0x200 - finePosMod512.vz;
    }

    player->svec_144.vx = player->subpixelPositionOnCube.vx - player->svec_154.vx;
    player->svec_144.vy = player->subpixelPositionOnCube.vy - player->svec_154.vy;
    player->svec_144.vz = player->subpixelPositionOnCube.vz - player->svec_154.vz;
#if VER_JP
    if (player->svec_144.vy == 492) {
        player->svec_144.vy = 0;
    }
#endif
}
#undef finePosMod512

void MovePlayerForward(Player* player, short delta) {
    if (player->facingDir.vx == 1) {
        player->finePos.vx = ((player->finePos.vx + 256) >> 9 << 9);
        player->finePos.vx += delta;
        player->finePos.vx -= 256;
    }
    if (player->facingDir.vx == -1) {
        player->finePos.vx = ((player->finePos.vx + 256) >> 9 << 9);
        player->finePos.vx -= delta;
        player->finePos.vx += 256;
    }
    if (player->facingDir.vy == 1) {
        player->finePos.vy = ((player->finePos.vy + 256) >> 9 << 9);
        player->finePos.vy += delta;
        player->finePos.vy -= 256;
    }
    if (player->facingDir.vy == -1) {
        player->finePos.vy = ((player->finePos.vy + 256) >> 9 << 9);
        player->finePos.vy -= delta;
        player->finePos.vy += 256;
    }
    if (player->facingDir.vz == 1) {
        player->finePos.vz = ((player->finePos.vz + 256) >> 9 << 9);
        player->finePos.vz += delta;
        player->finePos.vz -= 256;
    }
    if (player->facingDir.vz == -1) {
        player->finePos.vz = ((player->finePos.vz + 256) >> 9 << 9);
        player->finePos.vz -= delta;
        player->finePos.vz += 256;
    }
}

void MovePlayerDownwards(Player* player, short delta) {
    if (player->gravityDir.vx == 1) {
        player->finePos.vx = player->finePos.vx >> 9 << 9;
        player->finePos.vx += delta;
        player->finePos.vx += 256;
    }
    if (player->gravityDir.vx == -1) {
        player->finePos.vx = player->finePos.vx >> 9 << 9;
        player->finePos.vx -= delta;
        player->finePos.vx += 256;
    }
    if (player->gravityDir.vy == 1) {
        player->finePos.vy = player->finePos.vy >> 9 << 9;
        player->finePos.vy += delta;
        player->finePos.vy += 256;
    }
    if (player->gravityDir.vy == -1) {
        player->finePos.vy = player->finePos.vy >> 9 << 9;
        player->finePos.vy -= delta;
        player->finePos.vy += 256;
    }
    if (player->gravityDir.vz == 1) {
        player->finePos.vz = player->finePos.vz >> 9 << 9;
        player->finePos.vz += delta;
        player->finePos.vz += 256;
    }
    if (player->gravityDir.vz == -1) {
        player->finePos.vz = player->finePos.vz >> 9 << 9;
        player->finePos.vz -= delta;
        player->finePos.vz += 256;
    }
}

int GetRotationIndexFromVector(SVECTOR v) {
    if (v.vx == 1)
        return 1;
    if (v.vx == -1)
        return 4;
    if (v.vy == 1)
        return 2;
    if (v.vy == -1)
        return 3;
    if (v.vz == 1)
        return 5;
    if (v.vz == -1)
        return 0;
    return -1;
}

static SVECTOR GetVectorBasedOnTwoDirs_vec1;
#define vec1 GetVectorBasedOnTwoDirs_vec1
static SVECTOR GetVectorBasedOnTwoDirs_vec2;
#define vec2 GetVectorBasedOnTwoDirs_vec2
void GetVectorBasedOnTwoDirs(int dir1, int dir2, SVECTOR* res) {
    vec1.vx = vec1.vy = vec1.vz = 0;
    vec2.vx = vec2.vy = vec2.vz = 0;

    if (dir1 == 5) {
        vec1.vx = 1;
        vec2.vy = 1;
    }
    if (dir1 == 0) {
        vec1.vx = -1;
        vec2.vy = 1;
    }
    if (dir1 == 4) {
        vec1.vz = 1;
        vec2.vy = 1;
    }
    if (dir1 == 1) {
        vec1.vz = -1;
        vec2.vy = 1;
    }
    if (dir1 == 2) {
        vec1.vx = 1;
        vec2.vz = -1;
    }
    if (dir1 == 3) {
        vec1.vx = 1;
        vec2.vz = 1;
    }

    *res = vec2;
    if (dir2 == 2) {
        *res = vec1;
    }
    if (dir2 == 3) {
        res->vx = -vec2.vx;
        res->vy = -vec2.vy;
        res->vz = -vec2.vz;
    }
    if (dir2 == 4) {
        res->vx = -vec1.vx;
        res->vy = -vec1.vy;
        res->vz = -vec1.vz;
    }
}
#undef vec1
#undef vec2

void SetPlayerRotation(int cubeSide, int rotation, Player* player) {
    initPlayerRightVec.vx = initPlayerRightVec.vy = initPlayerRightVec.vz = 0;
    initPlayerFacingVec.vx = initPlayerFacingVec.vy = initPlayerFacingVec.vz = 0;
    initPlayerGravityVec.vx = initPlayerGravityVec.vy = initPlayerGravityVec.vz = 0;

    if (cubeSide == 5) {
        initPlayerRightVec.vx = 1;
        initPlayerFacingVec.vy = 1;
        initPlayerGravityVec.vz = 1;
    }
    if (cubeSide == 0) {
        initPlayerRightVec.vx = -1;
        initPlayerFacingVec.vy = 1;
        initPlayerGravityVec.vz = -1;
    }
    if (cubeSide == 4) {
        initPlayerRightVec.vz = 1;
        initPlayerFacingVec.vy = 1;
        initPlayerGravityVec.vx = -1;
    }
    if (cubeSide == 1) {
        initPlayerRightVec.vz = -1;
        initPlayerFacingVec.vy = 1;
        initPlayerGravityVec.vx = 1;
    }
    if (cubeSide == 2) {
        initPlayerRightVec.vx = 1;
        initPlayerFacingVec.vz = -1;
        initPlayerGravityVec.vy = 1;
    }
    if (cubeSide == 3) {
        initPlayerRightVec.vx = 1;
        initPlayerFacingVec.vz = 1;
        initPlayerGravityVec.vy = -1;
    }

    player->rightVec = initPlayerRightVec;
    player->facingDir = initPlayerFacingVec;
    player->gravityDir = initPlayerGravityVec;

    if (rotation == 2) {
        player->rightVec.vx = -initPlayerFacingVec.vx;
        player->rightVec.vy = -initPlayerFacingVec.vy;
        player->rightVec.vz = -initPlayerFacingVec.vz;
        player->facingDir = initPlayerRightVec;
    }
    if (rotation == 3) {
        player->rightVec.vx = -initPlayerRightVec.vx;
        player->rightVec.vy = -initPlayerRightVec.vy;
        player->rightVec.vz = -initPlayerRightVec.vz;
        player->facingDir.vx = -initPlayerFacingVec.vx;
        player->facingDir.vy = -initPlayerFacingVec.vy;
        player->facingDir.vz = -initPlayerFacingVec.vz;
    }
    if (rotation == 4) {
        player->rightVec = initPlayerFacingVec;
        player->facingDir.vx = -initPlayerRightVec.vx;
        player->facingDir.vy = -initPlayerRightVec.vy;
        player->facingDir.vz = -initPlayerRightVec.vz;
    }
}

void SetPlayerMatrix6(Player* player) {
    player->matrix_d4.m[0][0] = player->rightVec.vx << 12;
    player->matrix_d4.m[1][0] = player->rightVec.vy << 12;
    player->matrix_d4.m[2][0] = player->rightVec.vz << 12;
    player->matrix_d4.m[0][2] = player->gravityDir.vx << 12;
    player->matrix_d4.m[1][2] = player->gravityDir.vy << 12;
    player->matrix_d4.m[2][2] = player->gravityDir.vz << 12;
    player->matrix_d4.m[0][1] = -player->facingDir.vx << 12;
    player->matrix_d4.m[1][1] = -player->facingDir.vy << 12;
    player->matrix_d4.m[2][1] = -player->facingDir.vz << 12;
}
