#include "common.h"

typedef struct P {
    ulong* p0;
    ulong* p1;
} P;

typedef struct ItemEntry {
    short id;
    short rotation;
    short variant;
    short state;
    short unk8;
    short power1;
    short power2;
    short unkE;
    short unk10;
    short unk12;
    short unk14;
    short unk16;
    short unk18;
    short unk1A;
    short counter;
    short unk1E;
} ItemEntry;

#define IE_ID 1
#define IE_VARIANT 3
#define IE_STATE 4
#define IE_UNK8 8
#define IE_COUNTER 15
#define IE_UNK16 16

typedef struct EntityBlock {
    short tag;
    ItemEntry items[6];
    short pad[28];
    short x;
    short y;
    short z;
} EntityBlock;

extern int AddLightEffect(int x, int y, int z, int whichSide);
extern int GteTransformAndClipQuad(SVECTOR* v1, SVECTOR* v2, SVECTOR* v3, SVECTOR* v4, int out1, int out2, int out3, int out4, int* p1, int* p2, int* p3);
extern void LoadScaledGteMatrix(MATRIX* matrix);
extern void SetLightEffectColor(int param_1, int param_2);
extern void SetLightEffectToBeDisabled(int param_1);

extern int cameraIndex;
extern int twoPlayer1BallModel[];
extern int selectedBallIndex;
extern int curWorld;
extern int displayHeight;
extern int displayWidth;
extern int gameMode;
extern int* ggiPart0A;
extern int* ggiPart0B;
extern int isInCredits;
extern int itemsDispList[];
extern int itemsDispListIdx;
extern int numTimeTrialPlayers;
extern int playerEnemyDispListIdx;
extern int projectionDistance;
extern int specialLevelType;
extern int twoPlayerWhichPlayer;
extern int whichDrawDispEnv;
extern MATRIX perspMatrixes[2];
extern POLY_FT4 shadowPrims[2][1][2][16];
extern POLY_FT4 specularPrims[2][1][NUM_SPECULAR_PRIMS];
extern P shadowPrimPtrs[2][1][2][16];
extern P specularPrimPtrs[2][1][NUM_SPECULAR_PRIMS];
extern short* entityData;
extern short* tgiPart1;
extern short* tgiPart3;
extern TgiFile* tgi;
extern void* cubeStates[256 * 16];
extern OT_TYPE otag[2][1][1026];
extern void* playerEnemyDispList[];

int BUTTON_COLORS[] = {
    0x001919, 0xCC0000, 0x001900, 0x000019,
    0x001919, 0x800000, 0x001900, 0x000019,
    0x001919, 0x800000, 0x001900, 0x000019,
    0x001919, 0x200000, 0x001900, 0x000019,
    0x003319, 0x800000, 0x003300, 0x000019,
    0x001919, 0x590000, 0x001900, 0x000019,
    0x001940, 0x190000, 0x001900, 0x000040,
    0x001919, 0x2C0000, 0x001900, 0x000019,
    0x002619, 0xC00000, 0x002600, 0x000019,
    0x003919, 0x800000, 0x003900, 0x000019,
};

SVECTOR SHADOW_VERTEX1 = { 150, 0, 150, 0 };
SVECTOR SHADOW_VERTEX2 = { -150, 0, 150, 0 };
SVECTOR SHADOW_VERTEX3 = { 150, 0, -150, 0 };
SVECTOR SHADOW_VERTEX4 = { -150, 0, -150, 0 };

int EXIT_LIGHT_COLORS_PER_WORLD[10] = {
    0x00104010,
    0x00104010,
    0x00104010,
    0x00104010,
    0x00104010,
    0x00104010,
    0x00104010,
    0x00104010,
    0x00104010,
    0x00104010,
};

int TRANSPORTER_COLORS[12] = {
    6144, 6144, 5120,
    5120, 5120, 6144,
    5120, 6144, 5120,
    6144, 5120, 5120,
};

#ifndef SKIP_UNUSED_CODE
#if !VER_EU
void Unused_FUN_0002caec(MATRIX* m, int z, int modelId, int modelVariant, int modelBase, int unk1, int colorR, int colorG, int colorB, int unk2) {
#else
void Unused_FUN_0002caec(MATRIX* m, int z, int modelId, int unk1, int colorR, int colorG, int colorB, int unk2) {
#endif
    int i;
    int* p;

#if VER_EU
    if (z < 400) {
        return;
    }
    z >>= 6;
#endif

    itemsDispList[itemsDispListIdx++] = &otag[whichDrawDispEnv][cameraIndex][z + 1];
    itemsDispList[itemsDispListIdx++] = unk2;
    if (specialLevelType == 1) {
        itemsDispList[itemsDispListIdx++] = tgiPart3[z];
    } else {
        itemsDispList[itemsDispListIdx++] = tgiPart1[z];
    }

    itemsDispList[itemsDispListIdx++] = colorR;
    itemsDispList[itemsDispListIdx++] = colorG;
    itemsDispList[itemsDispListIdx++] = colorB;

#if !VER_EU
    modelId = (modelId << 4) + (modelVariant << 2) + modelBase;
    itemsDispList[itemsDispListIdx++] = &ggiPart0B[ggiPart0B[modelId] / 4];
#else
    modelId *= 4;
    if (z > tgi->lodDistance[5]) {
        modelId += 2;
    } else if (z > tgi->lodDistance[6]) {
        modelId += 1;
    }
    itemsDispList[itemsDispListIdx++] = &ggiPart0A[ggiPart0A[modelId] / 4];
#endif
    itemsDispList[itemsDispListIdx++] = unk1;

    p = (int*)m;
#if !VER_EU
    for (i = 0; i < 8; i++) {
#else
    for (z = 0; z < 8; z++) {
#endif
        itemsDispList[itemsDispListIdx++] = *p++;
    }
}
#endif

void CreateEnemyDispList(MATRIX *matrix, int z, int modelId, void* const0_arg4, void* colorR, void* colorG, void* colorB, void* const0_arg8,
                        int blockX, int blockY, int blockZ, int dir,
                        int otherBlockX, int otherBlockY, int otherBlockZ, int otherDir,
                        MATRIX *gteMatrix, int shadowColor, int shadowFlag) {
    int nextVertexId;
    POLY_FT4* shadowPrim;
    int screenCoords[3];
    int shadowDepth;
    int result2;
    int off;
    Quad* q;

    if (z < 400)
        return;
    z >>= 6;

    // HACK find way to match both compilers
#if VER_JP
    if (blockX >= 0 && blockX < 34 &&
            blockY >= 0 && blockY < 34 &&
            blockZ >= 0 && blockZ < 34 &&
            CUBE_INDEX_AT(blockX, blockY, blockZ) != -1) {
        q = (Quad*)cubeStates[CUBE_INDEX_AT(blockX, blockY, blockZ) * 16 + dir];
        if (q != (Quad*)-1) {
            shadowDepth = q->otagIndex;
        } else {
            shadowDepth = -1;
        }
    } else {
        shadowDepth = -1;
    }
#else
    if (blockX >= 0 && blockX < 34 &&
        blockY >= 0 && blockY < 34 &&
        blockZ >= 0 && blockZ < 34 &&
        (off = CUBE_INDEX_AT(blockX, blockY, blockZ)) != -1 &&
        (q = (Quad*)cubeStates[off * 16 + dir]) != (Quad*)-1) {
        shadowDepth = q->otagIndex;
    } else {
        shadowDepth = -1;
    }
#endif

    if (otherBlockX >= 0 && otherBlockX < 34 &&
        otherBlockY >= 0 && otherBlockY < 34 &&
        otherBlockZ >= 0 && otherBlockZ < 34) {
        if ((off = CUBE_INDEX_AT(otherBlockX, otherBlockY, otherBlockZ)) != -1) {
            if ((q = (Quad*)cubeStates[off * 16 + otherDir]) != (Quad*)-1) {
                result2 = q->otagIndex;
            } else {
                result2 = -1;
            }
        } else {
            result2 = -1;
        }
    } else {
        result2 = -1;
    }

    shadowDepth = (ushort)shadowDepth;
    result2 = (ushort)result2;
    if (result2 < shadowDepth) {
        shadowDepth = result2;
    }

    if (shadowDepth == 0xffff) {
        shadowDepth = z;
    } else {
        shadowDepth -= 2;
    }

    if (shadowDepth < 0)
        return;

    playerEnemyDispList[playerEnemyDispListIdx++] = &otag[whichDrawDispEnv][cameraIndex][shadowDepth + 1];
    playerEnemyDispList[playerEnemyDispListIdx++] = const0_arg8;

    if (specialLevelType == 1) {
        playerEnemyDispList[playerEnemyDispListIdx++] = (void*)(int)tgiPart3[shadowDepth];
    } else {
        playerEnemyDispList[playerEnemyDispListIdx++] = (void*)(int)tgiPart1[shadowDepth];
    }

    playerEnemyDispList[playerEnemyDispListIdx++] = colorR;
    playerEnemyDispList[playerEnemyDispListIdx++] = colorG;
    playerEnemyDispList[playerEnemyDispListIdx++] = colorB;

    modelId *= 4;
    if (z > tgi->lodDistance[5]) {
        modelId += 2;
    } else if (z > tgi->lodDistance[6]) {
        modelId += 1;
    }

    playerEnemyDispList[playerEnemyDispListIdx++] = &ggiPart0A[ggiPart0A[modelId] / 4];
    playerEnemyDispList[playerEnemyDispListIdx++] = const0_arg4;

    {
        int* mPtr = (int*)matrix;
        for (z = 0; z < 8; z++) {
            playerEnemyDispList[playerEnemyDispListIdx++] = (void*)*mPtr++;
        }
    }

    for (nextVertexId = 0; nextVertexId < 16; nextVertexId++) {
        if (shadowPrimPtrs[whichDrawDispEnv][cameraIndex][shadowFlag][nextVertexId].p0 == (ulong*)-1) {
            break;
        }
    }

    LoadScaledGteMatrix(gteMatrix);
    shadowPrim = &shadowPrims[whichDrawDispEnv][cameraIndex][shadowFlag][nextVertexId];

    if (GteTransformAndClipQuad(&SHADOW_VERTEX1, &SHADOW_VERTEX2, &SHADOW_VERTEX3, &SHADOW_VERTEX4,
                            (int)&shadowPrim->x0, (int)&shadowPrim->x1, (int)&shadowPrim->x2, (int)&shadowPrim->x3,
                            &screenCoords[0], &screenCoords[1], &screenCoords[2]) > 0) {
        shadowPrim->r0 = shadowColor;
        shadowPrim->g0 = shadowColor;
        shadowPrim->b0 = shadowColor;
        shadowPrimPtrs[whichDrawDispEnv][cameraIndex][shadowFlag][nextVertexId].p0 = (ulong*)&otag[whichDrawDispEnv][cameraIndex][shadowDepth + 1];
        shadowPrimPtrs[whichDrawDispEnv][cameraIndex][shadowFlag][nextVertexId].p1 = (ulong*)shadowPrim;
    }
}

void CreatePlayerDispList(MATRIX *matrix, int z, int modelId, int const0_arg4, int colorR, int colorG, int colorB, int const0_arg8,
                          int blockX, int blockY, int blockZ, int dir,
                          int otherBlockX, int otherBlockY, int otherBlockZ, int otherDir,
                          MATRIX *gteMatrix, int shadowColor, int shadowFlag, MATRIX *param_20, int *const0_2048,
                          uint const4000, int const0_arg23, int const0_arg24, int const178, SVECTOR *param_26) {
    int nextVertexId;
    POLY_FT4* shadowPrim;
    long scratch[4];
    int shadowDepth;
    int result2;
    int off;
    Quad* q;

#if VER_JP
    if (modelId < 10) {
        modelId = selectedBallIndex;
    }
    if (isInCredits == 1) {
        return;
    }
#endif

    if (z < 256) {
        return;
    }
    z >>= 6;

    // HACK find way to match both compilers
#if VER_JP
    if (blockX >= 0 && blockX < 34 &&
            blockY >= 0 && blockY < 34 &&
            blockZ >= 0 && blockZ < 34 &&
            CUBE_INDEX_AT(blockX, blockY, blockZ) != -1) {
        q = (Quad*)cubeStates[CUBE_INDEX_AT(blockX, blockY, blockZ) * 16 + dir];
        if (q != (Quad*)-1) {
            shadowDepth = q->otagIndex;
        } else {
            shadowDepth = -1;
        }
    } else {
        shadowDepth = -1;
    }
#else
    if (blockX >= 0 && blockX < 34 &&
        blockY >= 0 && blockY < 34 &&
        blockZ >= 0 && blockZ < 34 &&
        (off = CUBE_INDEX_AT(blockX, blockY, blockZ)) != -1 &&
        (q = (Quad*)cubeStates[off * 16 + dir]) != (Quad*)-1) {
        shadowDepth = q->otagIndex;
    } else {
        shadowDepth = -1;
    }
#endif

    if (otherBlockX >= 0 && otherBlockX < 34 &&
        otherBlockY >= 0 && otherBlockY < 34 &&
        otherBlockZ >= 0 && otherBlockZ < 34) {
        if ((off = CUBE_INDEX_AT(otherBlockX, otherBlockY, otherBlockZ)) != -1) {
            if ((q = (Quad*)cubeStates[off * 16 + otherDir]) != (Quad*)-1) {
                result2 = q->otagIndex;
            } else {
                result2 = -1;
            }
        } else {
            result2 = -1;
        }
    } else {
        result2 = -1;
    }

    shadowDepth = (ushort)shadowDepth;
    result2 = (ushort)result2;
    if (result2 < shadowDepth) {
        shadowDepth = result2;
    }

    if (shadowDepth == 0xffff) {
        shadowDepth = z;
    } else {
        shadowDepth -= 2;
    }

    if (shadowDepth < 0)
        return;

    playerEnemyDispList[playerEnemyDispListIdx++] = &otag[whichDrawDispEnv][cameraIndex][shadowDepth + 1];
    playerEnemyDispList[playerEnemyDispListIdx++] = const0_arg8;

    if (specialLevelType == 1) {
        playerEnemyDispList[playerEnemyDispListIdx++] = (void*)(int)tgiPart3[shadowDepth];
    } else {
        playerEnemyDispList[playerEnemyDispListIdx++] = (void*)(int)tgiPart1[shadowDepth];
    }

    playerEnemyDispList[playerEnemyDispListIdx++] = colorR;
    playerEnemyDispList[playerEnemyDispListIdx++] = colorG;
    playerEnemyDispList[playerEnemyDispListIdx++] = colorB;

    modelId *= 4;
    if (z > tgi->lodDistance[5]) {
        modelId += 2;
    } else if (z > tgi->lodDistance[6]) {
        modelId += 1;
    }

    playerEnemyDispList[playerEnemyDispListIdx++] = &ggiPart0A[ggiPart0A[modelId] / 4];
#if VER_JP
    if ((gameMode == 1 || (gameMode == 2 && numTimeTrialPlayers == 2)) && twoPlayerWhichPlayer == 0) {
        playerEnemyDispList[playerEnemyDispListIdx - 1] = twoPlayer1BallModel;
    }
#endif
    playerEnemyDispList[playerEnemyDispListIdx++] = const0_arg4;

    {
        int* mPtr = (int*)matrix;
        for (z = 0; z < 8; z++) {
            playerEnemyDispList[playerEnemyDispListIdx++] = (void*)*mPtr++;
        }
        mPtr = (int*)param_20;
        for (z = 0; z < 5; z++) {
            playerEnemyDispList[playerEnemyDispListIdx++] = (void*)*mPtr++;
        }
    }

    playerEnemyDispList[playerEnemyDispListIdx++] = const0_2048;
    playerEnemyDispList[playerEnemyDispListIdx++] = (const0_arg23 << 16) | const4000;
    playerEnemyDispList[playerEnemyDispListIdx++] = const0_arg24;
    playerEnemyDispList[playerEnemyDispListIdx++] = const178;
    playerEnemyDispListIdx += 7;

    for (nextVertexId = 0; nextVertexId < 16; nextVertexId++) {
        if (shadowPrimPtrs[whichDrawDispEnv][cameraIndex][shadowFlag][nextVertexId].p0 == (ulong*)-1) break;
    }

    LoadScaledGteMatrix(gteMatrix);
    shadowPrim = &shadowPrims[whichDrawDispEnv][cameraIndex][shadowFlag][nextVertexId];

    if (GteTransformAndClipQuad(&SHADOW_VERTEX1, &SHADOW_VERTEX2, &SHADOW_VERTEX3, &SHADOW_VERTEX4,
                            (int)&shadowPrim->x0, (int)&shadowPrim->x1, (int)&shadowPrim->x2, (int)&shadowPrim->x3,
                            (int*)&scratch[0], (int*)&scratch[1], (int*)&scratch[2]) > 0) {
        shadowPrim->r0 = shadowColor;
        shadowPrim->g0 = shadowColor;
        shadowPrim->b0 = shadowColor;
        shadowPrimPtrs[whichDrawDispEnv][cameraIndex][shadowFlag][nextVertexId].p0 = (ulong*)&otag[whichDrawDispEnv][cameraIndex][shadowDepth + 1];
        shadowPrimPtrs[whichDrawDispEnv][cameraIndex][shadowFlag][nextVertexId].p1 = (ulong*)shadowPrim;
    }

    for (nextVertexId = 0; nextVertexId < (VER_EU ? 4 : 10); nextVertexId++) {
        if (specularPrimPtrs[whichDrawDispEnv][cameraIndex][nextVertexId].p0 == (ulong*)-1)
            break;
    }

    LoadScaledGteMatrix(&perspMatrixes[cameraIndex]);
    scratch[1] = RotTransPers(param_26, &scratch[3], &scratch[0], &scratch[2]);
    if (scratch[1] >= 0) {
        int y = scratch[3] >> 16;
        scratch[3] &= 0xffff;
        if (y >= 0 && y <= displayHeight && scratch[3] >= 0 && scratch[3] < displayWidth) {
            int y01, y23, x02, x13;
            scratch[1] = (projectionDistance * 20) / (scratch[1] * 4);
            y01 = (y - scratch[1]) << 16;
            y23 = (y + scratch[1]) << 16;
            x02 = (scratch[3] - scratch[1]);
            x13 = (scratch[3] + scratch[1]);

            shadowPrim = &specularPrims[whichDrawDispEnv][cameraIndex][nextVertexId];

            *(int*)&shadowPrim->x0 = y01 | x02;
            *(int*)&shadowPrim->x1 = y01 | x13;
            *(int*)&shadowPrim->x2 = y23 | x02;
            *(int*)&shadowPrim->x3 = y23 | x13;

            specularPrimPtrs[whichDrawDispEnv][cameraIndex][nextVertexId].p0 = (ulong*)&otag[whichDrawDispEnv][cameraIndex][shadowDepth + 1];

            specularPrimPtrs[whichDrawDispEnv][cameraIndex][nextVertexId].p1 = (ulong*)shadowPrim;
        }
    }
}

void CreateItemDispList(MATRIX* m, int z, int entityIndex, int dirIndexInBlock) {
    int* colorPtr;
    EntityBlock* ent;
    int blinkState;
    int lightEffectId;
    int depth;
    int depthOffset;
    int colorR;
    int colorG;
    int colorB;
    Quad* quad;
    int* p;
    short* e;
    int two = 2;

    int cubeIndex;
    short* entBase = entityData + entityIndex * 128;
    e = entBase + 125;
    cubeIndex = CUBE_INDEX_AT(e[0], e[1], e[2]);
    e = entBase + dirIndexInBlock * 16;
    quad = cubeStates[cubeIndex * 16 + dirIndexInBlock];
    // HACK find way to match both compilers
#if VER_JP
    if (specialLevelType == 1) {
        colorPtr = (int*)((char*)tgi + (dirIndexInBlock[tgi->sideBrightness] * 12 + 156));
    } else {
        colorPtr = (int*)((char*)tgi + (dirIndexInBlock[tgi->sideBrightness] * 12 + 24));
    }
#else
    if (specialLevelType == 1) {
        colorPtr = (int*)((char*)tgi + (tgi->sideBrightness[dirIndexInBlock] * 12 + 156));
    } else {
        colorPtr = (int*)((char*)tgi + (tgi->sideBrightness[dirIndexInBlock] * 12 + 24));
    }
#endif
    colorR = colorPtr[0];
    colorG = colorPtr[1];
    colorB = colorPtr[2];
    depthOffset = 0;
    switch (e[IE_ID]) {
        case OBJ_TRANSPORTER:
            lightEffectId = e[IE_UNK16] & 0xff;
            blinkState = e[IE_UNK16] >> 8;
            depthOffset = 1;
            if (e[IE_STATE] == 1) {
                e[IE_COUNTER]--;
                if (e[IE_COUNTER] < 1) {
                    e[IE_COUNTER] = FRAMES(16);
                    if (blinkState == 0) {
                        short* entBase = entityData + entityIndex * 128;
                        short* pos = entBase + 125;
                        lightEffectId = AddLightEffect(pos[0], pos[1], pos[2], dirIndexInBlock);
                        blinkState = 1;
                        e[IE_UNK16] = lightEffectId | 0x100;
                    } else {
                        blinkState = 0;
                        SetLightEffectToBeDisabled(lightEffectId);
                        e[IE_UNK16] = 0xff;
                    }
                }
                if (blinkState == 1) {
                    colorR = colorR * TRANSPORTER_COLORS[e[IE_VARIANT] * 3 + 0] >> 12;
                    colorG = colorG * TRANSPORTER_COLORS[e[IE_VARIANT] * 3 + 1] >> 12;
                    colorB = colorB * TRANSPORTER_COLORS[e[IE_VARIANT] * 3 + 2] >> 12;
                    SetLightEffectColor(lightEffectId, BUTTON_COLORS[curWorld * 4 + e[IE_VARIANT]]);
                }
                break;
            }
            depthOffset = 1;
            goto disable_light;
        default:
            break;
        case OBJ_EXIT:
            depthOffset = 1;
            lightEffectId = e[IE_UNK16] & 0xff;
            blinkState = e[IE_UNK16] >> 8;
            if (e[IE_STATE] == 1) {
                e[IE_COUNTER]--;
                if (e[IE_COUNTER] < 1) {
                    e[IE_COUNTER] = FRAMES(16);
                    if (blinkState == 0) {
                        short* entBase = entityData + entityIndex * 128;
                        short* pos = entBase + 125;
                        lightEffectId = AddLightEffect(pos[0], pos[1], pos[2], dirIndexInBlock);
                        blinkState = 1;
                        e[IE_UNK16] = lightEffectId | 0x100;
                    } else {
                        blinkState = 0;
                        SetLightEffectToBeDisabled(lightEffectId);
                        e[IE_UNK16] = 0xff;
                    }
                }
                if (blinkState == 1) {
                    colorPtr = EXIT_LIGHT_COLORS_PER_WORLD[curWorld];
                    colorR = (colorR << 13) >> 12;
                    colorG = (colorG << 13) >> 12;
                    colorB = (colorB << 13) >> 12;
                    SetLightEffectColor(lightEffectId, colorPtr);
                }
                break;
            }
            depthOffset = 1;
            goto disable_light;
        case OBJ_BUTTON:
            depthOffset = 1;
            lightEffectId = e[IE_UNK16] & 0xff;
            blinkState = e[IE_UNK16] >> 8;
            if (e[IE_STATE] == 1) {
                e[IE_COUNTER]--;
                if (e[IE_COUNTER] < 1) {
                    e[IE_COUNTER] = FRAMES(16);
                    if (blinkState == 0) {
                        short* entBase = entityData + entityIndex * 128;
                        short* pos = entBase + 125;
                        lightEffectId = AddLightEffect(pos[0], pos[1], pos[2], dirIndexInBlock);
                        blinkState = 1;
                        e[IE_UNK16] = lightEffectId | 0x100;
                    } else {
                        blinkState = 0;
                        SetLightEffectToBeDisabled(lightEffectId);
                        e[IE_UNK16] = 0xff;
                    }
                }
                if (blinkState == 1) {
                    colorPtr = BUTTON_COLORS[curWorld * 4 + e[IE_VARIANT]];
                    colorR = (colorR << 13) >> 12;
                    colorG = (colorG << 13) >> 12;
                    colorB = (colorB << 13) >> 12;
                    SetLightEffectColor(lightEffectId, colorPtr);
                }
                break;
            }
            depthOffset = 1;
        disable_light:
            if (lightEffectId != 0xff) {
                SetLightEffectToBeDisabled(lightEffectId);
                e[IE_UNK16] = 0xff;
            }
            break;
        case OBJ_BOUNCEPAD:
        case OBJ_MOVING_SPIKE:
        case OBJ_SPIKE:
        case OBJ_HIDDEN_EXIT:
        case OBJ_ARROW:
            depthOffset = 1;
            break;
    }

    if (z < 400) {
        return;
    }

    z >>= 6;
    depth = quad->otagIndex;
    if (depth == -1) {
        depth = z;
    } else {
        depth += depthOffset - two;
    }
    if (depth < 0) {
        return;
    }
    // 0: otag pointer
    itemsDispList[itemsDispListIdx++] = &otag[whichDrawDispEnv][cameraIndex][depth + 1];
    // 1: always zero
    itemsDispList[itemsDispListIdx++] = 0;
    // 2: depth value
    if (specialLevelType == 1) {
        itemsDispList[itemsDispListIdx++] = tgiPart3[depth];
    } else {
        itemsDispList[itemsDispListIdx++] = tgiPart1[depth];
    }
    // 3: color R
    // 4: color G
    // 5: color B
    itemsDispList[itemsDispListIdx++] = colorR;
    itemsDispList[itemsDispListIdx++] = colorG;
    itemsDispList[itemsDispListIdx++] = colorB;
    z = e[IE_ID] * 16;
    if (depth > tgi->lodDistance[5]) {
        z += 8;
    } else if (depth > tgi->lodDistance[6]) {
        z += 4;
    }
    z += e[IE_VARIANT];
    // 6: model ptr
    itemsDispList[itemsDispListIdx++] = &ggiPart0B[ggiPart0B[z] / 4];
    // 7: variant?
    itemsDispList[itemsDispListIdx++] = e[IE_UNK8];
    // 8+: matrix
    p = m;
    for (z = 0; z < 8; z++) {
        itemsDispList[itemsDispListIdx++] = *p++;
    }
}
