#include "common.h"

typedef struct CheatState {
    int activated;
    int toggled;
    int preventActivation;
    int unused;
} CheatState;

extern int GetControllerButtons(int slot);
extern void EnableLethargy(int enable);
extern void SetInvulnerable(void);
extern void SetupDisplay(u_char isbg, u_char bgR, u_char bgG, u_char bgB, u_char useDithering, u_char use24Bit);
extern void SndPlaySfx(int sfx, int tag, SVECTOR* dir, int volume);
extern void TweakSkyboxColors(uint param_1);

extern int debugDisableTimer;
extern int finalUnlocked;
extern int gameMode;
extern int gameState;
extern int isPaused;
extern int levelEndReason;
extern int levelPlayTime[2];
extern int levelScore;
extern int numTimeTrialPlayers;
extern int specialLevelType;
extern uint controllerButtons;
extern uint prevControllerButtons;

static uint CHEAT_BUTTONS[][8] = {
    { PAD_L1, PAD_CIRCLE, PAD_L, PAD_R, PAD_L2, PAD_L, PAD_R2, PAD_R2, },
    { PAD_R, PAD_CIRCLE, PAD_SQUARE, PAD_L1, PAD_SQUARE, PAD_CIRCLE, PAD_CIRCLE, PAD_SQUARE, },
    { PAD_R, PAD_CIRCLE, PAD_L2, PAD_CIRCLE, PAD_R1, PAD_CIRCLE, PAD_SQUARE, PAD_CIRCLE, },
    { PAD_L, PAD_U, PAD_R, PAD_D, PAD_SQUARE, PAD_TRIANGLE, PAD_CIRCLE, PAD_CROSS, },
    { PAD_TRIANGLE, PAD_U, PAD_TRIANGLE, PAD_L2, PAD_L1, PAD_L2, PAD_SQUARE, PAD_CROSS, },
    { PAD_SQUARE, PAD_U, PAD_D, PAD_L2, PAD_R1, PAD_TRIANGLE, PAD_CROSS, PAD_TRIANGLE, },
    { PAD_CIRCLE, PAD_R2, PAD_CIRCLE, PAD_L1, PAD_U, PAD_L1, PAD_D, PAD_CROSS, },
    { PAD_CIRCLE, PAD_L1, PAD_TRIANGLE, PAD_TRIANGLE, PAD_CIRCLE, PAD_CROSS, PAD_TRIANGLE, PAD_D, },
    { PAD_R, PAD_D, PAD_L1, PAD_R2, PAD_R1, PAD_CIRCLE, PAD_TRIANGLE, PAD_SQUARE, },
};

// .sbss
static uint buttonBuf[8];
static uint* buttonsPtr;

// .comm
CheatState cheatState[9];
int cheatButtons;
int cheated;
int cheatPendingAction;
int cheatPrevButtons;

int sioCheatActivated = 0; // .sdata
SVECTOR ZERO_SVECTOR_a3334 = { 0, 0, 0, 0 }; // .sdata

void ResetCheats(void) {
    int i, j;

#if VER_JP
    cheatPrevButtons = 0;
    cheatButtons = 0;
#endif
    for (i = 0; i < 9; i++) {
        // FIXME find unified solution
#if VER_JP
        for (j = 0; j < 4; j++) {
            ((int*)&cheatState[i])[j] = 0;
        }
#else
        int* p = &cheatState[i];
        for (j = 0; j < 4; j++) {
            p[j] = 0;
        }
#endif
    }
    for (i = 0; i < 8; i++) {
        buttonBuf[i] = 0;
    }
    buttonsPtr = buttonBuf;
}

void HandleCheats(void) {
    uint* p;
    int i;
    int j;

#if VER_JP
    if (gameState != 1 || isPaused != 1 || levelEndReason != 0 || (gameMode != 0 && (gameMode != 2 || numTimeTrialPlayers != 1))) {
        cheatPrevButtons = 0;
        return;
    }
#endif

#if VER_JP
    cheatPrevButtons = cheatButtons;
    cheatButtons = GetControllerButtons(0);
    if ((cheatPrevButtons ^ cheatButtons) & cheatButtons) {
        *buttonsPtr = (cheatPrevButtons ^ cheatButtons) & cheatButtons;
#else
    i = controllerButtons & ~prevControllerButtons;
    if (controllerButtons & ~prevControllerButtons) {
        *buttonsPtr = controllerButtons & ~prevControllerButtons;
#endif
        buttonsPtr++;
        if (buttonsPtr >= buttonBuf + 8) {
            buttonsPtr -= 8;
        }
        for (i = 0; i < 9; i++) {
            p = buttonsPtr;
            for (j = 7; j >= 0; j--) {
                p--;
                if (p < buttonBuf) {
                    p += 8;
                }
                if (CHEAT_BUTTONS[i][j] != *p) {
                    break;
                }
            }
            if (j < 0) {
                if (VER_JP ? 1 : !isPaused && gameState != 0) {
                    cheatState[i].activated = 1;
                    cheatState[i].toggled ^= 1;
                    SndPlaySfx(SFX_MENU_SELECTION_2, 0, &ZERO_SVECTOR_a3334, 8000);
                }
                for (j = 0; j < 8; j++) {
                    buttonBuf[j] = 0;
                }
                buttonsPtr = buttonBuf;
                break;
            }
        }
    }

    if (cheatState[0].activated == 1) {
        cheatState[0].activated = 0;
#if VER_JP
        cheated = 1;
        finalUnlocked = 1;
#else
        if (cheatState[0].toggled == 1) {
            TweakSkyboxColors(0x787878);
        } else {
            TweakSkyboxColors(0x808080);
        }
#endif
    }
    if (cheatState[1].activated == 1) {
        cheatState[1].activated = 0;
#if VER_JP
        cheated = 1;
        SetInvulnerable();
#else
        if (specialLevelType == 2) {
            if (cheatState[1].toggled == 1) {
                SetupDisplay(0, 0, 0, 0, 0, 0);
            } else {
                SetupDisplay(1, 0, 0, 0, 0, 0);
            }
        }
#endif
    }
    if (cheatState[2].activated == 1) {
        cheatState[2].activated = 0;
#if VER_JP
        cheatPendingAction = 1;
#else
        if (cheatState[2].toggled == 1) {
            EnableLethargy(1);
        } else {
            EnableLethargy(0);
        }
#endif
    }
    if (cheatState[3].activated == 1) {
        cheatState[3].activated = 0;
#if VER_JP
        cheatPendingAction = 2;
#else
        if (sioCheatActivated == 0) {
            sioCheatActivated = 1;
            AddSIO(9600);
        }
#endif
    }
    if (cheatState[4].activated == 1) {
        cheatState[4].activated = 0;
#if VER_JP
        cheatPendingAction = 3;
#else
        cheated = 1;
        levelEndReason = LEVEL_END_HIDDEN_EXIT;
#endif
    }
    if (cheatState[5].activated == 1) {
        cheatState[5].activated = 0;
#if VER_JP
        cheatPendingAction = 4;
#else
        if (!cheatState[5].preventActivation) {
            cheatState[5].preventActivation = 1;
            cheated = 1;
            levelScore += 30000;
        }
#endif
    }
    if (cheatState[6].activated == 1) {
#if VER_JP
        cheated = 1;
        cheatState[6].activated = 0;
        cheatPendingAction = 5;
#else
        cheatState[6].activated = 0;
        cheated = 1;
        finalUnlocked = 1;
#endif
    }
    if (cheatState[7].activated == 1) {
#if VER_JP
        cheated = 1;
        cheatState[7].activated = 0;
        cheatPendingAction = 6;
#else
        cheatState[7].activated = 0;
        if (cheatState[7].preventActivation == 0) {
            cheatState[7].preventActivation = 1;
            cheated = 1;
            levelPlayTime[0] -= 30 * FPS;
        }
#endif
    }
    if (cheatState[8].activated == 1) {
#if VER_JP
        cheated = 1;
        cheatState[8].activated = 0;
        debugDisableTimer = 1;
#else
        cheatState[8].activated = 0;
        cheated = 1;
        SetInvulnerable();
#endif
    }
}
