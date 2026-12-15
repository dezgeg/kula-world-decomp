#include "common.h"

extern void ClearScreen(void);
extern void CustomBallMenu(void);
extern void CustomBallReset(void);
extern void DrawStaticUiSprite(short id, short x, short y, short count);
extern void DrawTextFancyFont(char* str, short x, short y);
extern void DrawTitleAndCopyrightSprites(void);
extern void EnableLethargy(int enable);
extern void HandleMenus0To6(void);
extern void HighScoreUi(int unk);
extern void InitCopycatMatch(void);
extern void MainMenu(void);
extern void OptionsMenu(void);
extern void PauseMenu(void);
extern void QuitAreYouSureMenu(void);
extern void ResetLethargyEffect(void);
extern void ResetVibration(void);
extern void ScreenAdjustMenu(void);
extern void SetBigGuiSpriteVisible(void);
extern void SinglePlayerMenu(void);
extern void SinglePlayerMenuWhenFinalUnlocked(void);
extern void SndMuteAllVoices(void);
extern void SndPlaySfx(int sfx, int tag, SVECTOR* dir, int volume);
extern void TimeTrialDifficultySelectionMenu(void);
extern void TwoPlayerLevelSelectMenu(void);
extern void TwoPlayerMenu(void);
extern void UnpauseGame(void);

extern char scoreText[128];
extern int TIME_TRIAL_PAR_TIMES[150];
extern int byteCountToReceiveFromSio;
extern int cheated;
extern int copycatPlayerScores[2];
extern int curLevel;
extern int curWorld2;
extern int curWorld;
extern int debugBonusLevels;
extern int debugDisableTimer;
extern int dispenvScreenX;
extern int dispenvScreenY;
extern int displayHeight;
extern int displayWidth;
extern int drawCopyright;
extern int finalUnlocked;
extern int gameMode;
extern int gameState;
extern int gotSioData;
extern int highestLevelReached;
extern int inGetReadyScreen;
extern int isFinal;
extern int levelEndReason;
extern int levelHasBeenCompletedByPlayer[2];
extern int levelPlayTime[2];
extern int levelPlaytimesInThisWorld[15];
extern int levelScore;
extern int levelScores[150];
extern int loadNewWorld;
extern int lethargyMode;
extern int musicVolume;
extern int numCameras;
extern int numTimeTrialPlayers;
extern int isLessonMode;
extern int screenOffsetY;
extern int screenOffsetY;
extern int sfxVolume;
extern int skipNextLoad;
extern int specialLevelType;
extern int startingPlayerForThisLevel;
extern int timeTrialDifficulty;
extern int totalPlayTime[2];
extern int totalScore;
extern int twoPlayerWhichPlayer;
extern int vibrationEnabled;
extern int whichDrawDispEnv;
extern short MENU_CURSOR_START_Y_MAIN_MENU[20];
extern short MENU_CURSOR_START_Y_PAUSE_MENU[20];
extern short copycatNewOrCopyMoves;
extern short numCopycatMoves;
extern short numFruits;
extern short turnDelayEnabled;
extern uint curController;
extern uint controllerButtons;
extern uint prevControllerButtons;
extern DrawDisp drawdisp[2];
extern PrimList primLists[2];
short qualifyScreenCursorX;
short qualifyScreenCursorY;

LINE_F3 screenAdjustLine1[2];
LINE_F3 screenAdjustLine2[2];
int cursorPosInMenu[8];
int levelScoreSummaryConfirmed;
int menuUnkAlwaysZero;
int repeatRateTimer;
int savePointMenuConfirmed;
int twoPlayerLevelSelectionCursorPos;

int idleTimer = 0;
SVECTOR ZERO_SVECTOR_a3340 = {0, 0, 0, 0};
int copycatModeStartingPlayer = 0;
int isPaused = 0;
int wasPausedPreviousFrame = 0;
int curMenu = 0;
char S_FMTd_3[8] = "%d \n";
char S_FMTd_4[4] = "%d\n";
int timeTrialAtEndOfWorld = 0;
char S_FMTd_5[12] = "%d";

static inline int TestButton(int button) {
    return (controllerButtons & (~prevControllerButtons & button)) != 0;
}

static inline void SetDispScreen(ushort x, ushort y) {
    drawdisp[0].disp.screen.x = drawdisp[1].disp.screen.x = x;
    drawdisp[0].disp.screen.y = drawdisp[1].disp.screen.y = y;
}

void PauseOrMainMenu(void) {
    char buf[64];

    if (gameState == 0) {
        DrawTitleAndCopyrightSprites();
        HandleMenus0To6();
        return;
    }

    SetBigGuiSpriteVisible();
    if (specialLevelType == 0) {
        short levelTextX = 112;
        int fullLevel = 0;
        if (gameMode == 0 || (gameMode == 2 && numTimeTrialPlayers == 1)) {
            DrawStaticUiSprite(3, 20, 20, 0);
            if (isFinal == 0) {
                fullLevel = curLevel + curWorld2 * 15 + 1;
            } else {
                fullLevel = curLevel + curWorld2 * 2 + +151;
            }
        }
        if (gameMode == 1) {
            DrawStaticUiSprite(15, 20, 20, 0);
            levelTextX += 8;
            fullLevel = curLevel * 2 + 1 + copycatModeStartingPlayer;
        }
        if (gameMode == 2 && numTimeTrialPlayers == 2) {
            DrawStaticUiSprite(15, 20, 20, 0);
            levelTextX += 8;
            fullLevel = curLevel + 1;
        }
        if (fullLevel < 100) {
            levelTextX -= 12;
        }
        if (fullLevel < 10) {
            levelTextX -= 12;
        }
        sprintf(buf, S_FMTd_3, fullLevel);
        DrawTextFancyFont(buf, levelTextX, 20);
    }
    if (controllerButtons == prevControllerButtons) {
        repeatRateTimer = repeatRateTimer + 1;
    } else {
        repeatRateTimer = 0;
    }
#if !VER_JP
    if (repeatRateTimer > 20) {
        repeatRateTimer -= 5;
        prevControllerButtons = 0;
    }
#endif
    switch (curMenu) {
        case 3:
            QuitAreYouSureMenu();
            break;
        case 2:
            ScreenAdjustMenu();
            break;
        case 1:
            OptionsMenu();
            break;
        case 0:
            PauseMenu();
            break;
    }

    if ((TestButton(PAD_START) && wasPausedPreviousFrame == 1) || !isPaused) {
        repeatRateTimer = 0;
        curMenu = 0;
        cursorPosInMenu[0] = 0;
        isPaused = 0;
        wasPausedPreviousFrame = 0;
        SndPlaySfx(SFX_MENU_SELECTION_2, 37000, &ZERO_SVECTOR_a3340, 8000);
    } else {
        wasPausedPreviousFrame = isPaused;
    }
}

void PauseMenu(void) {
    if (TestButton(PAD_U)) {
        if (cursorPosInMenu[curMenu] <= 0) {
            cursorPosInMenu[curMenu] = 3;
        } else {
            cursorPosInMenu[curMenu]--;
        }
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    if (TestButton(PAD_D)) {
        cursorPosInMenu[curMenu] = (cursorPosInMenu[curMenu] + 1) % 4;
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }

    DrawWidgets(MENU_SPRITE_PAUSE_MENU, cursorPosInMenu[curMenu]);

    if (TestButton(PAD_CROSS)) {
        switch (cursorPosInMenu[curMenu]) {
            case 1:
                levelEndReason = -10;
                /* fall thru */
            case 0:
                isPaused = 0;
                break;
            case 2:
                curMenu = 1;
                cursorPosInMenu[1] = 0;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
                break;
            case 3:
                curMenu = 3;
                break;
        }
    }
}

void OptionsMenu(void) {
    int x;
    int y;
    int onOffSprite;

    int decrement;
    int increment;
    int accept;

    if (TestButton(PAD_U)) {
        if (cursorPosInMenu[curMenu] <= 0) {
            cursorPosInMenu[curMenu] = 5;
        } else {
            cursorPosInMenu[curMenu]--;
        }
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    if (TestButton(PAD_D)) {
        cursorPosInMenu[curMenu] = (cursorPosInMenu[curMenu] + 1) % 6;
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    DrawWidgets(MENU_SPRITE_OPTIONS_MENU, cursorPosInMenu[curMenu]);
    SetBigGuiSpriteVisible();
    if (gameState == 0) {
        y = MENU_CURSOR_START_Y_MAIN_MENU[MENU_SPRITE_OPTIONS_MENU];
    } else {
        y = MENU_CURSOR_START_Y_PAUSE_MENU[MENU_SPRITE_OPTIONS_MENU];
    }
    onOffSprite = 18;
    if (turnDelayEnabled == 1) {
        onOffSprite = 17;
        x = 192;
    } else {
        x = 189;
    }

    DrawStaticUiSprite(onOffSprite, x, y + 59, 0);
    onOffSprite = 18;
    if (vibrationEnabled == 1) {
        onOffSprite = 17;
        x = 187;
    } else {
        x = 184;
    }
    DrawStaticUiSprite(onOffSprite, x, y + 79, 0);

    accept = TestButton(PAD_CROSS);
    decrement = TestButton(PAD_L);
    increment = TestButton(PAD_R);

    if (TestButton(PAD_TRIANGLE)) {
        curMenu--;
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    switch (cursorPosInMenu[curMenu]) {
        case 0:
            if (decrement && sfxVolume > 0) {
                sfxVolume--;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
            }
            if (increment && sfxVolume < 12) {
                sfxVolume++;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
            }
            break;
        case 1:
            if (decrement && musicVolume > 0) {
                musicVolume--;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
            }
            if (increment && musicVolume < 12) {
                musicVolume++;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
            }
            SndSetMusicVolume();
            break;
        case 2:
            if (accept) {
                /* adjust screen */
                curMenu = 2;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
            }

            break;
        case 3:
            if (increment && turnDelayEnabled == 0) {
                turnDelayEnabled = 1;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
            }
            if (decrement && turnDelayEnabled == 1) {
                turnDelayEnabled = 0;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
            }
            if (accept) {
                turnDelayEnabled ^= 1;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
            }
            break;
        case 4:
            if (increment && vibrationEnabled == 0) {
                vibrationEnabled = 1;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
            }
            if (decrement && vibrationEnabled == 1) {
                vibrationEnabled = 0;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
            }
            if (accept) {
                vibrationEnabled ^= 1;
#if VER_JP
                if (!vibrationEnabled) {
                    ResetVibration();
                }
#endif
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
            }
            break;
        case 5:
            if (accept) {
                curMenu--;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
            }
            break;
    }
}

void QuitAreYouSureMenu(void) {
    DrawWidgets(MENU_SPRITE_QUIT_MENU, 0);
    if (TestButton(PAD_TRIANGLE)) {
        curMenu = 0;
    }
    if (TestButton(PAD_CIRCLE)) {
        QuitToMainMenu();
    }
}

void QuitToMainMenu(void) {
#if VER_JP
    loadNewWorld = 0;
    curWorld = 0;
    ResetLethargyEffect();
    ResetVibration();
    SndMuteAllVoices();
#endif
    gameState = 4;
    curMenu = 0;
    cursorPosInMenu[0] = 0;
    isPaused = 1;
    debugDisableTimer = 0;
    debugBonusLevels = 0;
    totalScore = -1;
    levelScore = 0;
    wasPausedPreviousFrame = 0;
    curController = 0;
    twoPlayerWhichPlayer = 0;
    curWorld = 0;
    timeTrialAtEndOfWorld = 0;
    byteCountToReceiveFromSio = 0;
    gotSioData = 0;
#if VER_JP
    CustomBallReset();
#endif
    if (gameMode == 1 || isFinal == 1) {
        loadNewWorld = 1;
    }
}

#if !VER_JP
void ScreenAdjustMenu(void) {
    DrawWidgets(MENU_SPRITE_SCREEN_ADJUST_MENU, 0);

    SetLineF3(&screenAdjustLine1[whichDrawDispEnv]);
    SetLineF3(&screenAdjustLine2[whichDrawDispEnv]);

    setRGB0(&screenAdjustLine1[whichDrawDispEnv], 255, 0, 0);
    setXY3(&screenAdjustLine1[whichDrawDispEnv],
            0, 0,
            displayWidth - 1, 0,
            displayWidth - 1, displayHeight - 1);

    setRGB0(&screenAdjustLine2[whichDrawDispEnv], 255, 0, 0);
    setXY3(&screenAdjustLine2[whichDrawDispEnv],
            displayWidth - 1, displayHeight - 1,
            0, displayHeight - 1,
            0, 0);

    addPrim(&primLists[whichDrawDispEnv].main, &screenAdjustLine1[whichDrawDispEnv]);
    addPrim(&primLists[whichDrawDispEnv].main, &screenAdjustLine2[whichDrawDispEnv]);

    if (controllerButtons & PAD_U && dispenvScreenY > 0) {
        dispenvScreenY--;
    }
    if (controllerButtons & PAD_D && dispenvScreenY < 60) {
        dispenvScreenY++;
    }
    if (controllerButtons & PAD_L && dispenvScreenX > 0) {
        dispenvScreenX--;
    }
    if (controllerButtons & PAD_R && dispenvScreenX < 60) {
        dispenvScreenX++;
    }

    if (TestButton(PAD_TRIANGLE)) {
        dispenvScreenX = 0;
        dispenvScreenY = VID_NTSC ? 0 : 18;
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }

    SetDispScreen(dispenvScreenX, dispenvScreenY);

    if (TestButton(PAD_CROSS)) {
        curMenu--;
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
}
#endif

#if VER_JP
void DrawCopycatMoveCounter(void) {
    short textX = 108;
    int moves = (numCopycatMoves - 1) / 2 + copycatNewOrCopyMoves;

    SetBigGuiSpriteVisible();
    DrawStaticUiSprite(15, 20, 20, 0);
    if (moves < 100) {
        textX -= 12;
    }
    if (moves < 10) {
        textX -= 12;
    }
    sprintf(scoreText, S_FMTd_3, moves);
    if (!isLessonMode) {
        DrawTextFancyFont(scoreText, textX, 19);
    }
}
#endif

void HandleMenus0To6(void) {
    if (isPaused == -1) {
        repeatRateTimer = 0;
        menuUnkAlwaysZero = 0;
    }
    if (controllerButtons == prevControllerButtons) {
        repeatRateTimer++;
    } else {
        repeatRateTimer = 0;
    }

    if (repeatRateTimer > 20) {
        repeatRateTimer -= 5;
        prevControllerButtons = 0;
    }
    switch (curMenu) {
        case 0:
            MainMenu();
            break;
        case 1:
            OptionsMenu();
            break;
        case 2:
            ScreenAdjustMenu();
            break;
        case 3:
            SinglePlayerMenu();
            break;
        case 4:
            TwoPlayerMenu();
            break;
        case 5:
            TimeTrialDifficultySelectionMenu();
            break;
        case 6:
            TwoPlayerLevelSelectMenu();
            break;
    }
}

void MainMenu(void) {
    if (TestButton(PAD_U)) {
        if (cursorPosInMenu[curMenu] <= 0) {
            cursorPosInMenu[curMenu] = 3;
        } else {
            cursorPosInMenu[curMenu]--;
        }
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    if (TestButton(PAD_D)) {
        cursorPosInMenu[curMenu] = (cursorPosInMenu[curMenu] + 1) % 4;
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    DrawWidgets(MENU_SPRITE_MAIN_MENU, cursorPosInMenu[curMenu]);
    if (TestButton(PAD_CROSS)) {
        drawCopyright = 0;
        switch (cursorPosInMenu[curMenu]) {
            case 0:
                curMenu = 3;
                cursorPosInMenu[3] = 0;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
                break;
            case 1:
                curMenu = 4;
                cursorPosInMenu[4] = 0;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
                break;
            case 2:
                HighScoreUi(0);
                break;
            case 3:
                curMenu = 1;
                cursorPosInMenu[1] = 0;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
                break;
        }
    }
}

void SinglePlayerMenu(void) {
    int fullLevel;
    int i;

    if (finalUnlocked == 1) {
        SinglePlayerMenuWhenFinalUnlocked();
    } else {
        if (TestButton(PAD_U)) {
            if (cursorPosInMenu[curMenu] <= 0) {
                cursorPosInMenu[curMenu] = 3;
            } else {
                cursorPosInMenu[curMenu]--;
            }
            SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
        }
        if (TestButton(PAD_D)) {
            cursorPosInMenu[curMenu] = (cursorPosInMenu[curMenu] + 1) % 4;
            SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
        }
        DrawWidgets(MENU_SPRITE_SINGLE_PLAYER_MENU, cursorPosInMenu[curMenu]);
        if (TestButton(PAD_TRIANGLE)) {
            cursorPosInMenu[curMenu] = 0;
            curMenu = 0;
            SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
        }
        if (TestButton(PAD_CROSS)) {
            switch (cursorPosInMenu[curMenu]) {
                case 0:
                    numFruits = 0;
                    wasPausedPreviousFrame = 0;
                    gameMode = 0;
                    totalPlayTime[0] = 0;
                    numCameras = 1;
                    isPaused = 0;
                    cursorPosInMenu[curMenu] = 0;
                    curMenu = 0;
                    cheated = 0;
                    screenOffsetY = displayHeight;
                    gameState++;
                    InitAllDigitSprites();
                    SndPlaySfx(SFX_LEVEL_LOAD, 0, &ZERO_SVECTOR_a3340, 7000);
                    break;
                case 1:
                    curMenu = 5;
                    SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
                    break;
                case 2:
                    drawCopyright = 0;
                    if (LoadSaveMenu() != 1) {
                        return;
                    }
                    if (gameMode == 0) {
                        wasPausedPreviousFrame = 0;
                        gameMode = 0;
                        screenOffsetY = displayHeight;
                        numCameras = 1;
                        isPaused = 0;
                        cursorPosInMenu[curMenu] = 0;
                        curMenu = 0;
                        cheated = 0;
                        gameState++;
                        InitAllDigitSprites();
                        loadNewWorld = 1;
                        if (curWorld == curWorld2) {
                            skipNextLoad = 1;
                        }
                        return;
                    }

                    numTimeTrialPlayers = 1;
                    twoPlayerWhichPlayer = 0;
                    for (i = 0; i < 15; i++) {
                        levelPlaytimesInThisWorld[i] = 0;
                    }

                    for (i = 0; i < numTimeTrialPlayers; i++) {
                        levelPlayTime[i] = (-TIME_TRIAL_PAR_TIMES[curWorld * 15 + curLevel] - timeTrialDifficulty) * FPS;
                        levelHasBeenCompletedByPlayer[i] = 0;
                    }
                    gameMode = 2;
                    screenOffsetY = displayHeight;
                    wasPausedPreviousFrame = 0;
                    numCameras = 1;
                    isPaused = 0;
                    cursorPosInMenu[curMenu] = 0;
                    curMenu = 0;
                    cheated = 0;
                    startingPlayerForThisLevel = 0;
                    gameState++;
                    InitAllDigitSprites();
                    loadNewWorld = 1;
                    if (curWorld == 0 && !isFinal) {
                        skipNextLoad = 1;
                    }
                    break;
                case 3:
                    cursorPosInMenu[curMenu] = 0;
                    curMenu = 0;
                    SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
                    break;
            }
        }
    }
}

void SinglePlayerMenuWhenFinalUnlocked(void) {
    int fullLevel;
    int i;

    if (TestButton(PAD_U)) {
        if (cursorPosInMenu[curMenu] > 0) {
            cursorPosInMenu[curMenu]--;
        } else {
            cursorPosInMenu[curMenu] = 4;
        }
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    if (TestButton(PAD_D)) {
        cursorPosInMenu[curMenu] = (cursorPosInMenu[curMenu] + 1) % 5;
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    DrawWidgets(MENU_SPRITE_SINGLE_PLAYER_MENU_FINAL_UNLOCKED, cursorPosInMenu[curMenu]);
    if (TestButton(PAD_TRIANGLE)) {
        cursorPosInMenu[curMenu] = 0;
        curMenu = 0;
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    if (TestButton(PAD_CROSS)) {
        switch (cursorPosInMenu[curMenu]) {
            case 0:
                isFinal = 1;
                numFruits = 0;
                wasPausedPreviousFrame = 0;
                gameMode = 0;
                totalPlayTime[0] = 0;
                screenOffsetY = displayHeight;
                numCameras = 1;
                isPaused = 0;
                cursorPosInMenu[curMenu] = 0;
                curMenu = 0;
                cheated = 0;
                gameState++;
                InitAllDigitSprites();
                loadNewWorld = 1;
                break;
            case 1:
                numFruits = 0;
                wasPausedPreviousFrame = 0;
                gameMode = 0;
                totalPlayTime[0] = 0;
                screenOffsetY = displayHeight;
                numCameras = 1;
                isPaused = 0;
                cursorPosInMenu[curMenu] = 0;
                curMenu = 0;
                cheated = 0;
                gameState++;
                InitAllDigitSprites();
                SndPlaySfx(SFX_LEVEL_LOAD, 0, &ZERO_SVECTOR_a3340, 7000);
                break;
            case 2:
                curMenu = 5;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
                break;
            case 3:
                if (LoadSaveMenu() != 1) {
                    return;
                }
                if (gameMode == 0) {
                    wasPausedPreviousFrame = 0;
                    gameMode = 0;
                    screenOffsetY = displayHeight;
                    numCameras = 1;
                    isPaused = 0;
                    cursorPosInMenu[curMenu] = 0;
                    curMenu = 0;
                    cheated = 0;
                    gameState++;
                    InitAllDigitSprites();
                    loadNewWorld = 1;
                    if (curWorld == curWorld2) {
                        skipNextLoad = 1;
                    }
                    return;
                }

                numTimeTrialPlayers = 1;
                twoPlayerWhichPlayer = 0;
                for (i = 0; i < 15; i++) {
                    levelPlaytimesInThisWorld[i] = 0;
                }

                for (i = 0; i < numTimeTrialPlayers; i++) {
                    levelPlayTime[i] = (-TIME_TRIAL_PAR_TIMES[curWorld * 15 + curLevel] - timeTrialDifficulty) * FPS;
                    levelHasBeenCompletedByPlayer[i] = 0;
                }
                gameMode = 2;
                screenOffsetY = displayHeight;
                wasPausedPreviousFrame = 0;
                numCameras = 1;
                isPaused = 0;
                cursorPosInMenu[curMenu] = 0;
                curMenu = 0;
                cheated = 0;
                startingPlayerForThisLevel = 0;
                gameState++;
                InitAllDigitSprites();
                loadNewWorld = 1;
                if (curWorld == 0 && !isFinal) {
                    skipNextLoad = 1;
                }
                break;
            case 4:
                cursorPosInMenu[curMenu] = 0;
                curMenu = 0;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
                break;
        }
    }
}

void TwoPlayerMenu(void) {
    int i;

    if (TestButton(PAD_U)) {
        if (cursorPosInMenu[curMenu] > 0) {
            cursorPosInMenu[curMenu]--;
        } else {
            cursorPosInMenu[curMenu] = 2;
        }
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    if (TestButton(PAD_D)) {
        cursorPosInMenu[curMenu] = (cursorPosInMenu[curMenu] + 1) % 3;
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    DrawWidgets(MENU_SPRITE_TWO_PLAYER_MENU, cursorPosInMenu[curMenu]);
    if (TestButton(PAD_CANCEL)) {
        cursorPosInMenu[curMenu] = 0;
        curMenu = 0;
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    if (TestButton(PAD_CONFIRM)) {
        switch (cursorPosInMenu[curMenu]) {
            case 0:
                for (i = 0; i < 2; i++) {
                    copycatPlayerScores[i] = 0;
                }
                wasPausedPreviousFrame = 0;
                gameMode = 1;
                screenOffsetY = displayHeight;
                numCameras = 1;
#if VER_JP
                isLessonMode = 0;
#endif
                copycatModeStartingPlayer = 1;
                isPaused = 0;
                gameState++;
                cursorPosInMenu[curMenu] = 0;
                cursorPosInMenu[0] = 0;
                curMenu = 0;
#if VER_JP
                CustomBallMenu();
                InitCopycatMatch();
#endif
                InitAllDigitSprites();
                loadNewWorld = 1;
                break;
            case 1:
                twoPlayerLevelSelectionCursorPos = 0;
#if VER_JP
                isLessonMode = 0;
#endif
                curMenu = 6;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
                break;
            case 2:
                curMenu = 0;
                SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
                break;
        }
    }
}

void TimeTrialDifficultySelectionMenu(void) {
    int i;

    if (TestButton(PAD_U)) {
        if (cursorPosInMenu[curMenu] > 0) {
            cursorPosInMenu[curMenu]--;
        } else {
            cursorPosInMenu[curMenu] = 3;
        }
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    if (TestButton(PAD_D)) {
        cursorPosInMenu[curMenu] = (cursorPosInMenu[curMenu] + 1) % 4;
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    DrawWidgets(MENU_SPRITE_DIFFICULTY_SELECT_MENU, cursorPosInMenu[curMenu]);
    if (TestButton(PAD_CANCEL)) {
        cursorPosInMenu[curMenu] = 0;
        curMenu = 3;
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    if (TestButton(PAD_CONFIRM)) {
        if (cursorPosInMenu[curMenu] < 3) {
            timeTrialDifficulty = 20 - cursorPosInMenu[curMenu] * 10;
            numTimeTrialPlayers = 1;
            twoPlayerWhichPlayer = 0;
            for (i = 0; i < numTimeTrialPlayers; i++) {
                levelPlayTime[i] = (-TIME_TRIAL_PAR_TIMES[curLevel + curWorld * 15] - timeTrialDifficulty) * FPS;
                totalPlayTime[i] = 0;
                levelHasBeenCompletedByPlayer[i] = 0;
            }
            screenOffsetY = displayHeight;
            gameMode = 2;
            numCameras = 1;
            numFruits = 0;
            wasPausedPreviousFrame = 0;
            isPaused = 0;
            cursorPosInMenu[curMenu] = 0;
            curMenu = 0;
            cheated = 0;
            startingPlayerForThisLevel = 0;
            gameState++;
            for (i = 0; i < 15; i++) {
                levelPlaytimesInThisWorld[i] = 0;
            }
            InitAllDigitSprites();
            SndPlaySfx(SFX_LEVEL_LOAD, 0, &ZERO_SVECTOR_a3340, 7000);
        } else {
            cursorPosInMenu[curMenu] = 0;
            curMenu = 3;
            SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
        }
    }
}

void TwoPlayerLevelSelectMenu(void) {
    int i;

    SetBigGuiSpriteVisible();
    if (TestButton(PAD_L)) {
        if (twoPlayerLevelSelectionCursorPos > 0) {
            twoPlayerLevelSelectionCursorPos--;
        } else {
            twoPlayerLevelSelectionCursorPos = highestLevelReached / 15;
        }
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    if (TestButton(PAD_R)) {
        twoPlayerLevelSelectionCursorPos = (twoPlayerLevelSelectionCursorPos + 1) % (highestLevelReached / 15 + 1);
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    DrawWidgets(MENU_SPRITE_SELECT_ENVIRONMENT, cursorPosInMenu[curMenu]);
    sprintf(scoreText, S_FMTd_4, twoPlayerLevelSelectionCursorPos * 15 + 1);
    Update2PlayerLevelSelectionSprites(49 + (twoPlayerLevelSelectionCursorPos + 1) * 20 + (twoPlayerLevelSelectionCursorPos / 9) * 8, 187 - 14 * VID_NTSC);
    for (i = 1; i < 11; i++) {
        if (highestLevelReached / 15 + 1 < i) {
            SetFancyTextColor(0, 0x80, 0x80);
        }
        sprintf(scoreText, S_FMTd_4, i);
        DrawTextFancyFont(scoreText, 54 + i * 20 + (i / 10) * 12, 178 - 14 * VID_NTSC);
    }

    if (TestButton(PAD_CANCEL)) {
        cursorPosInMenu[curMenu] = 0;
        curMenu = 4;
        SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
    }
    if (TestButton(PAD_CONFIRM)) {
        numTimeTrialPlayers = 2;
        twoPlayerWhichPlayer = 0;
        for (i = 0; i < numTimeTrialPlayers; i++) {
            totalPlayTime[i] = 0;
            levelPlayTime[i] = 0;
            levelHasBeenCompletedByPlayer[i] = 0;
        }
        gameMode = 2;
        wasPausedPreviousFrame = 0;
        numCameras = 1;
        isPaused = 0;
        screenOffsetY = displayHeight;
        cursorPosInMenu[curMenu] = 0;
        cursorPosInMenu[0] = 0;
        curMenu = 0;
        gameState++;
        startingPlayerForThisLevel = 0;
#if VER_JP
        CustomBallMenu();
#endif
        InitAllDigitSprites();
        curWorld = twoPlayerLevelSelectionCursorPos;
        levelPlayTime[twoPlayerWhichPlayer] = -TIME_TRIAL_PAR_TIMES[twoPlayerLevelSelectionCursorPos * 15 + curLevel] * FPS;
        if (twoPlayerLevelSelectionCursorPos != curWorld2) {
            loadNewWorld = 1;
        } else {
            SndPlaySfx(SFX_LEVEL_LOAD, 0, &ZERO_SVECTOR_a3340, 7000);
        }
    }
}

void SavePointMenu(void) {
    DrawWidgets(MENU_SPRITE_SAVE_POINT_MENU, cursorPosInMenu[curMenu]);
    if (TestButton(PAD_CONFIRM) && MemCardUi() > 0) {
        savePointMenuConfirmed = 1;
        prevControllerButtons = 0;
        controllerButtons |= PAD_CONFIRM;
    } else {
        if (TestButton(PAD_CANCEL)) {
            SndPlaySfx(SFX_MENU_SELECTION_2, 37000, &ZERO_SVECTOR_a3340, 8000);
            savePointMenuConfirmed = 1;
        }
    }
}

int GetReadyScreen(void) {
    SetBigGuiSpriteVisible();
    DrawStaticUiSprite(7, 90, 150, 0);
    DrawStaticUiSprite(twoPlayerWhichPlayer + 8, 144, 151, 0);
    DrawStaticUiSprite(6, 162, 150, 0);
    DrawWidgets(MENU_SPRITE_GET_READY, 0);
    if (TestButton(PAD_CONFIRM)) {
        SndPlaySfx(SFX_LEVEL_LOAD, 0, &ZERO_SVECTOR_a3340, 7000);
        return 0;
    }
    return 1;
}

#if VER_JP
void UnpauseGame(void) {
    repeatRateTimer = 0;
    curMenu = 0;
    cursorPosInMenu[0] = 0;
    isPaused = 0;
    wasPausedPreviousFrame = 0;
    SndPlaySfx(SFX_MENU_SELECTION_2, 37000, &ZERO_SVECTOR_a3340, 8000);
}
#endif

#ifndef SKIP_UNUSED_CODE
void UnusedInitFailedToQualifyScreen(void) {
    qualifyScreenCursorX = 0;
    qualifyScreenCursorY = 0;
    timeTrialAtEndOfWorld = 1;
}
#endif

void TimeTrialFailedToQualifyScreen(void) {
    int i;
    int j;
    char buf[16];
    int time;
    int k;

    curLevel = 0;
    time = 0;
    for (k = 0; k < 15; k++) {
        time += levelPlaytimesInThisWorld[k];
    }
    if (VER_JP && time >= 3600) {
        time = 3599;
    }
    totalPlayTime[0] = time;

    if (totalPlayTime[0] < 1) {
        if (TestButton(PAD_CONFIRM)) {
            totalPlayTime[0] = 0;
            time = 0;
            for (k = 0; k < 15; k++) {
                levelPlaytimesInThisWorld[k] = 0;
            }
            loadNewWorld = 1;
            timeTrialAtEndOfWorld = 0;
            levelScoreSummaryConfirmed = 1;
        }
    } else {
        if (TestButton(PAD_U)) {
            if (qualifyScreenCursorY >= 1) {
                qualifyScreenCursorY = qualifyScreenCursorY - 1;
            } else {
                if (qualifyScreenCursorX == 0) {
                    qualifyScreenCursorY = 7;
                } else {
                    qualifyScreenCursorY = 6;
                }
            }
            SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
        }
        if (TestButton(PAD_D)) {
            qualifyScreenCursorY = (qualifyScreenCursorY + 1) % 8;
            if (qualifyScreenCursorX == 1 && qualifyScreenCursorY == 7) {
                qualifyScreenCursorY = 0;
            }
            SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
        }
        if (TestButton(PAD_L) && qualifyScreenCursorY != 7) {
            qualifyScreenCursorX = qualifyScreenCursorX ^ 1;
            SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
        }
        if ((TestButton(PAD_R) != 0) && (qualifyScreenCursorY != 7)) {
            qualifyScreenCursorX = qualifyScreenCursorX ^ 1;
            SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3340, 8000);
        }
        if (TestButton(PAD_CONFIRM)) {
            levelScoreSummaryConfirmed = 1;
            loadNewWorld = 0;
            curLevel = qualifyScreenCursorX * 8 + qualifyScreenCursorY;
        }
        DrawMenuCursorSprite(116 + qualifyScreenCursorX * 150, 85 - 2 * VID_NTSC + qualifyScreenCursorY * 18);
    }

    for (i = 0; i < 2; i++) {
        DrawStaticUiSprite(3, 25 + 150 * i, 67 - 2 * VID_NTSC, 0);
        DrawStaticUiSprite(1, 92 + 150 * i, 67 - 2 * VID_NTSC, 0);
        for (j = 0; j < 8 && i * j < 7; j++) {
            sprintf(buf, S_FMTd_5, j + i * 8 + curWorld2 * 15 + 1);
            DrawTextFancyFont(buf, 57 + 150 * i, 85 - 2 * VID_NTSC + 18 * j);
            FormatTime(levelPlaytimesInThisWorld[i * 8 + j], buf, 1);
            DrawTextFancyFont(buf, 140 + 150 * i, 85 - 2 * VID_NTSC + 18 * j);
        }
    }

    FormatTime(time, buf, 1);
    DrawStaticUiSprite(0, 170, VER_JP ? 189 : VER_US ?  208 : 210, 7);
    DrawStaticUiSprite(16, 175, VER_JP ? 198 : VER_US ? 218 : 220, 0);
    DrawTextFancyFont(buf, 290, VER_JP ? 198 : VER_US ? 218 : 220);
}
