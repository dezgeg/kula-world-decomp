#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>
#include <libgte.h>
#include <libgpu.h>

#define FPS (VID_NTSC ? 60 : 50)
#define SCREEN_HEIGHT (VID_NTSC ? 240 : 256)

/* Scale PAL per-frame velocities/rates to current FPS */
#define VELOCITY(x) (((x) * 50) / FPS)

/* Scale PAL frame durations/timer thresholds to current FPS */
#define FRAMES(x) (((x) * FPS) / 50)

#define NUM_TEXT_SPRITES (!VER_EU ? 42 : 40)
#define NUM_TEXTURES (VER_JP ? 181 : !VER_EU ? 180 : 150)
#define NUM_SPECULAR_PRIMS (!VER_EU ? 10 : 16)
#define NUM_DEMOS (VER_JP ? 4 : 3)

typedef char undefined;

typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef unsigned char byte;
typedef signed char sbyte;

typedef void* OT_TYPE;
#define STATIC_FOR_GP_ACCESS static

enum PadButton {
    PAD_SELECT = 0x0001,
    PAD_L3 = 0x0002,
    PAD_R3 = 0x0004,
    PAD_START = 0x0008,
    PAD_U = 0x0010,
    PAD_R = 0x0020,
    PAD_D = 0x0040,
    PAD_L = 0x0080,
    PAD_L2 = 0x0100,
    PAD_R2 = 0x0200,
    PAD_L1 = 0x0400,
    PAD_R1 = 0x0800,
    PAD_TRIANGLE = 0x1000,
    PAD_CIRCLE = 0x2000,
    PAD_CROSS = 0x4000,
    PAD_SQUARE = 0x8000,
};
#if VER_JP
#define PAD_CONFIRM PAD_CIRCLE
#define PAD_CANCEL PAD_CROSS
#else
#define PAD_CONFIRM PAD_CROSS
#define PAD_CANCEL PAD_TRIANGLE
#endif

typedef enum SoundEffect {
    SFX_NONE = -1,
    SFX_FIRE_PATCH = 1,
    SFX_ICE_PATCH = 2,
    SFX_TRANSPORTER = 5,
    SFX_BUTTON_PRESS = 9,
    SFX_BOUNCE_PAD = 10,
    SFX_SPIKED = 11,
    SFX_UNKNOWN_28 = 21,
    SFX_FAST_MOVING_STAR = 22,
    SFX_CAPTURE_POD = 23,
    SFX_CAPTIVATOR = 24,
    SFX_LEVEL_LOAD = 30,
    SFX_KEY_COLLECTION = 31,
    SFX_LETHARGY_PILL = 32,
    SFX_LETHARGY_PILL_2 = 33,
    SFX_BOUNCE_PILL = 34,
    SFX_HOURGLASS = 35,
    SFX_GEM_COLLECTION = 36,
    SFX_COIN_COLLECTION = 37,
    SFX_SUNGLASSES_COLLECTION = 38,
    SFX_FRUIT_1 = 43,
    SFX_FRUIT_2 = 44,
    SFX_FRUIT_3 = 45,
    SFX_FRUIT_4 = 46,
    SFX_FRUIT_5 = 47,
    SFX_CAPTURE_POD_2 = 53,
    SFX_BUTTON_DEPRESS = 100,
    SFX_CRUMBLE_BLOCK = 101,
    SFX_BALL_BOUNCE = 102,
    SFX_LETHARGY_PILL_3 = 104,
    SFX_MOVING_SPIKE_EXTEND = 105,
    SFX_MOVING_SPIKE_RETRACT = 106,
    SFX_MOVING_PLATFORM = 107,
    SFX_MENU_SELECTION = 108,
    SFX_MENU_SELECTION_2 = 109,
    SFX_GAME_OVER = 110,
    SFX_LOADING = 111,
    SFX_HOURGLASS_TICK = 112,
    SFX_CAPTURED = 113,
    SFX_LAST_KEY_COLLECTION = 114,
    SFX_UNKNOWN_29 = 115,
    SFX_BONUS_TILE = 116,
} SoundEffect;

typedef enum ObjectType {
    OBJ_FIRE_PATCH = 0x01,
    OBJ_ICE_PATCH = 0x02,
    OBJ_INVISIBLE_PATCH = 0x03,
    OBJ_ACID_PATCH = 0x04,
    OBJ_TRANSPORTER = 0x05,
    OBJ_CRUMBLING_BLOCK = 0x06,
    // Collision danger!
    OBJ_FLASHING_BLOCK = 0x07,
    OBJ_EXIT = 0x07,
    // Collision danger!
    OBJ_LASER = 0x08,
    OBJ_TIMER_PAUSE = 0x08,
    OBJ_BUTTON = 0x09,
    OBJ_BOUNCEPAD = 0x0A,
    OBJ_MOVING_SPIKE = 0x0B,
    OBJ_SPIKE = 0x0C,
    OBJ_HIDDEN_EXIT = 0x1A,
    OBJ_FRUIT_BOWL = 0x1B,
    OBJ_ARROW = 0x1C,
    OBJ_PLAYER_SPAWN_PAUSED = 0x1D,
    OBJ_PLAYER_SPAWN = 0x1E,
    OBJ_KEY = 0x1F,
    OBJ_LETHARGY_PILL = 0x20,
    OBJ_BOUNCY_PILL = 0x21,
    OBJ_INVINCIBILITY_PILL = 0x22,
    OBJ_HOURGLASS = 0x23,
    OBJ_GEM = 0x24,
    OBJ_COIN = 0x25,
    OBJ_SUNGLASSES = 0x26,
    OBJ_PURPLE_PRESENT = 0x27,
    OBJ_RED_PRESENT = 0x28,
    OBJ_YELLOW_PRESENT = 0x29,
    OBJ_SPIKE_TRAP = 0x2A,
    OBJ_APPLE = 0x2B,
    OBJ_WATERMELON = 0x2C,
    OBJ_PUMPKIN = 0x2D,
    OBJ_BANANA = 0x2E,
    OBJ_STRAWBERRY = 0x2F,
    OBJ_BLUE_PRESENT = 0x30,
    OBJ_GREEN_PRESENT = 0x31,
    OBJ_SLOW_STAR = 0x32,
    OBJ_TIRE = 0x33,
    OBJ_FAST_STAR = 0x34,
    OBJ_CAPTURE_POD = 0x35,
    OBJ_CAPTIVATOR = 0x38,

    OBJ_INVISIBLE_PATCH_BLOCK = 93,
    OBJ_TRANSPORTER_BLOCK = 95,
    OBJ_CRUMBLING_BLOCK_FACE = 96,
    OBJ_EXIT_BLOCK = 97,
} ObjectType;

typedef enum HowMoving {
    JUMPING_INPLACE = 0,
    JUMPING_FORWARD = 1,
    ROLLING = 2,
    FALLING = 6,
    ROTATING = 7,
    NOT_MOVING = -1,
} HowMoving;

typedef enum MenuSprite {
    MENU_SPRITE_MAIN_MENU = 0,
    MENU_SPRITE_PAUSE_MENU = 1,
    MENU_SPRITE_OPTIONS_MENU = 2,
    MENU_SPRITE_OPTIONS_MENU_UNUSED = 3,
    MENU_SPRITE_SINGLE_PLAYER_MENU = 4,
    MENU_SPRITE_TWO_PLAYER_MENU = 5,
    MENU_SPRITE_SINGLE_PLAYER_MENU_FINAL_UNLOCKED = 6,
    MENU_SPRITE_DIFFICULTY_SELECT_MENU = 7,
    MENU_SPRITE_SELECT_ENVIRONMENT = 8,
    MENU_SPRITE_SAVE_POINT_MENU = 9,
    MENU_SPRITE_SCREEN_ADJUST_MENU = 10,
    MENU_SPRITE_SCORES = 11,
    MENU_SPRITE_MEMCARD_NOT_INSERTED = 12,
    MENU_SPRITE_MEMCARD_BAD_CARD = 13,
    MENU_SPRITE_MEMCARD_FORMAT_MENU = 14,
    MENU_SPRITE_MEMCARD_NO_SAVE_DATA = 15,
    MENU_SPRITE_MEMCARD_FULL = 16,
    MENU_SPRITE_MEMCARD_OVERWRITE_MENU = 17,
    MENU_SPRITE_QUIT_MENU = 18,
    MENU_SPRITE_GET_READY = 19,
} MenuSprite;

typedef enum JpMemCardMenuGfx {
    JP_MEMCARD_GFX_CHECKING = 2,
    JP_MEMCARD_GFX_SAVING = 4,
    JP_MEMCARD_GFX_LOADING = 5,
    JP_MEMCARD_GFX_FORMATTING = 6,
    JP_MEMCARD_GFX_CARD_REMOVED = 8,
    JP_MEMCARD_GFX_CARD_FULL = 9,
    JP_MEMCARD_GFX_NOT_INSERTED = 10,
    JP_MEMCARD_GFX_DATA_SAVED = 11,
    JP_MEMCARD_GFX_FORMAT_CONFIRM = 12,
    JP_MEMCARD_GFX_OVERWRITE_CONFIRM = 13,
    JP_MEMCARD_GFX_SAVE_CONFIRM = 14,
    JP_MEMCARD_GFX_DATA_CORRUPTED = 15,
    JP_MEMCARD_GFX_NO_SAVE_DATA = 16,
    JP_MEMCARD_GFX_BAD_CARD = 19,
    JP_MEMCARD_GFX_NOT_FORMATTED = 20,
} JpMemCardMenuGfx;

#define MENU_SPRITE_OFFSET 50

typedef enum LevelEndGfx {
    LEVEL_END_GFX_LOADING = 0,
    LEVEL_END_GFX_SPIKED = 2,
    LEVEL_END_GFX_TIME_OUT = 4,
    LEVEL_END_GFX_FELL_OFF = 6,
    LEVEL_END_GFX_FIRE = 8,
    LEVEL_END_GFX_CAPTURED = 10,
    LEVEL_END_GFX_MELTED = 12, // US / EU: Acid death
    LEVEL_END_GFX_FINAL_COMPLETE = 12, // JP: Final Clear
    LEVEL_END_GFX_LASER = 14,
    LEVEL_END_GFX_WRONG_MOVE = 16,
    LEVEL_END_GFX_GAME_OVER = 18,
    LEVEL_END_GFX_WELL_DONE = 20,
    LEVEL_END_GFX_FAILED_TO_QUALIFY = 22,
    LEVEL_END_GFX_QUALIFIED = 24,
    LEVEL_END_GFX_MEMCARD_MENU = 26,
    LEVEL_END_GFX_PLAYER_1_WON = 28,
    LEVEL_END_GFX_PLAYER_2_WON = 30,
    LEVEL_END_GFX_DRAW = 32,
    LEVEL_END_GFX_VERY_WELL_DONE = 34,
    LEVEL_END_GFX_LEVEL_CLEARED = 36,
    LEVEL_END_GFX_PERFECT = 38, // JP only
    LEVEL_END_GFX_NONE = 48,
    LEVEL_END_GFX_MEMCARD_LOADED = 200,
} LevelEndGfx;

typedef enum LevelEndReason {
    LEVEL_END_TIME_TRIAL_QUIT = -10,
    LEVEL_END_GAME_OVER = -9,
    LEVEL_END_WRONG_MOVE = -8,
    LEVEL_END_LASER = -7,
    LEVEL_END_MELTED = -6,
    LEVEL_END_CAPTURED = -5,
    LEVEL_END_BURNED = -4,
    LEVEL_END_FELL_OFF = -3,
    LEVEL_END_TIME_OUT = -2,
    LEVEL_END_SPIKED = -1,
    LEVEL_END_NONE = 0,
    LEVEL_END_EXIT = 1,
    LEVEL_END_ALL_CUBES = 2,
    LEVEL_END_HIDDEN_EXIT = 3,
} LevelEndReason;

typedef struct PrimList {
    OT_TYPE main;
    OT_TYPE gui1;
    OT_TYPE gui2;
    OT_TYPE gui3;
} PrimList;

typedef struct TSprite {
    DR_TPAGE tpage;
    SPRT sprt;
} TSprite;

typedef struct TPolyF4 {
    DR_TPAGE tpage;
    POLY_F4 poly;
} TPolyF4;

typedef struct Texture {
    u_char bitsPerPixel;
    u_char semitrans;
    short clut;
    short tpage;
    u_char u;
    u_char v;
    short w;
    short h;
} Texture;

typedef struct DrawDisp {
    DRAWENV draw;
    DISPENV disp;
} DrawDisp;

typedef struct Highscore {
    int score;
    short level;
    short fruits;
    int time;
    char name[8];
} Highscore;

typedef struct PsxSaveHeader {
    char magic[2]; /* SC */
    byte iconFlags;
    byte blockNumber;
    ushort title[32]; /* SJIS */
    byte unused[28];
    short iconClut[16];
    byte iconBitmap[128];
} PsxSaveHeader;

typedef struct SaveSlot {
    int levelScores[150];
    int score;
    int playtime;
    short fruits;
    short curLevel;
    short curWorld;
    short fruitBitmask;
    short valid;
    short gameMode;
    short timeTrialDifficulty;
    short isFinal;
#if VER_JP
    short finalUnlocked;
    short highestLevelReached;
    int selectedBallIndex;
    int unlockedBallCount;
    u32 customBallColors[10][8];
#endif
} SaveSlot;

typedef struct MemcardData {
    PsxSaveHeader header;
#if !VER_JP
    short arcadeModeDone;
    short highestLevelReached;
    short musicVolume;
    short sfxVolume;
    short screenX;
    short screenY;
#endif
    Highscore highscore0;
    int highscore0LevelScores[150];
    SaveSlot saveslots[4];
    int turnDelayEnabled;
    int vibrationEnabled;
#if VER_JP
    int checksum;
#endif
    byte pad[VER_JP ? 3484 : 4804];
} MemcardData;

typedef struct Music {
    char* filename;
    ushort chan;
    short sectors;
} Music;

typedef struct Quad {
    // QF_ACTIVE = bit 0 - enables/disables drawing the quad
    // QF_SEMITRANSPARENT = bit 1 - enables semitransparency flag on the primitive
    // QF_BACKFACE_CULL = bit 2 - enable backface culling?
    // QF_GOURAUD = bit 3 - enable depth-cued gouraud?
    // QF_LIGHT_EFFECT = bit 4 - light effect is active on this quad (enable per-vertex colors)
    // QF_INVISIBLE = bit 8 - apply alpha modulation
    // QF_BONUS_ITEM_SHADOW = bit 16 - item shadow rendered in bonus levels?
    // QF_VISITED_TYPE = bits 17-18 - visit counter
    // bits 24-31 choose texture variant, which can mean:
    //  - laser color (0-3)
    //  - level exit color (0 = red, 1 = green)
    //  - item shadow present
    union {
        uint i32;
        ushort u16;
        byte u8;
        byte b[4];
    } flags;
    short otagIndex;
    byte textureRotation;
    byte pad;
    void* metadata;
    uint color;
    int unk;
    int rgb1;
    int rgb2;
    int rgb3;
    int xy0;
    int xy1;
    int xy2;
    int xy3;
    int z01;
    int z23;
    POLY_GT4 quads[2]; // used in case of no subdivision during rendering
} Quad;

typedef struct RecentlyVisitedCubeData {
    Quad* quad;
    int counter;
} RecentlyVisitedCubeData;

typedef struct RecentlyVisitedCube {
    void** link;
    RecentlyVisitedCubeData data;
    int pad;
} RecentlyVisitedCube;

typedef struct CubeState {
    Quad* quadPtrs[6];
    RecentlyVisitedCube* visitList[6];
    char sideVisited[6];
    short pad;
    int visitType;
    int style;
} CubeState;

typedef struct TextureChainEntry {
    Quad** quadPtr;
    void* anim;
} TextureChainEntry;

typedef struct AnimatedTextureChain {
    void* endPtr;
    TextureChainEntry* entries;
    int numFlagAnimFrames;
    int numColorAnimFrames;
    char* flagAnimData0;
    char* flagAnimData1;
    uint* colorAnimData0;
    uint* colorAnimData1;
    uint* colorAnimData2;
    uint* colorAnimData3;
} AnimatedTextureChain;

typedef struct FireBlockTextureChain {
    AnimatedTextureChain chain;
    TextureChainEntry entries[128];
} FireBlockTextureChain;

typedef struct InvisibleBlockTextureChain {
    AnimatedTextureChain chain;
    TextureChainEntry entries[512];
} InvisibleBlockTextureChain;

typedef struct CrumblingSpecialBlockTextureChain {
    AnimatedTextureChain chain;
    TextureChainEntry entries[768];
} CrumblingSpecialBlockTextureChain;

typedef struct BonusBlockTextureChain {
    AnimatedTextureChain chain;
    TextureChainEntry entries[768];
} BonusBlockTextureChain;

typedef struct Enemy {
    SVECTOR dir;
    SVECTOR rightVec;
    SVECTOR normalVec;
    SVECTOR pos;
    SVECTOR initPos;
    int enemyType;
    byte pad_2c[12];
    SVECTOR rotationVec;
    byte pad_40[44];
    MATRIX matrix;
    MATRIX matrix2;
    short state;
    short timer;
    short counter;
    byte pad_b2[2];
} Enemy;

typedef struct InvisBlockVisibility {
    int pos[3];
    int transparencyFactor;
    int distanceFactor;
    int flip;
} InvisBlockVisibility;

typedef struct MovingPlatformEntity {
    short tag;
    short movementDirection;
    short dir;
    short unk6;
    short startX, startY, startZ;
    short endX, endY, endZ;
    byte pad_14[12];
    ushort flags;
    short length;
    short velocity;
    short counter;
    short cubeStyle;
    short velX, velY, velZ;
    byte pad_30[190];
    short posX, posY, posZ;
    byte pad_f4[12];
} MovingPlatformEntity;

typedef struct Player {
    int howMoving0;
    SVECTOR facingDirBeforeStartingTurning;
    SVECTOR facingDir;
    SVECTOR rightVec;
    SVECTOR gravityDir;
    SVECTOR perspVec3;
    SVECTOR perspVec1;
    SVECTOR perspVec2;
    SVECTOR finePos;
    SVECTOR jumpStartPos;
    SVECTOR jumpVec;
    SVECTOR svec54;
    int turnDirection;
    int rollingForward;
    int jumping;
    int surroundingBlocks[3][3][3];
    MATRIX matrix_d4;
    undefined field17_0xf4;
    undefined field18_0xf5;
    undefined field19_0xf6;
    undefined field20_0xf7;
    undefined field21_0xf8;
    undefined field22_0xf9;
    undefined field23_0xfa;
    undefined field24_0xfb;
    undefined field25_0xfc;
    undefined field26_0xfd;
    undefined field27_0xfe;
    undefined field28_0xff;
    undefined field29_0x100;
    undefined field30_0x101;
    undefined field31_0x102;
    undefined field32_0x103;
    undefined field33_0x104;
    undefined field34_0x105;
    undefined field35_0x106;
    undefined field36_0x107;
    undefined field37_0x108;
    undefined field38_0x109;
    undefined field39_0x10a;
    undefined field40_0x10b;
    undefined field41_0x10c;
    undefined field42_0x10d;
    undefined field43_0x10e;
    undefined field44_0x10f;
    undefined field45_0x110;
    undefined field46_0x111;
    undefined field47_0x112;
    undefined field48_0x113;
    MATRIX perspMatrix;
    short field_134;
    short gravityVelocity;
    short movementVelocity;
    undefined field53_0x13a;
    undefined field54_0x13b;
    undefined field55_0x13c;
    undefined field56_0x13d;
    undefined field57_0x13e;
    undefined field58_0x13f;
    short rotX;
    undefined field60_0x142;
    undefined field61_0x143;
    SVECTOR svec_144;
    SVECTOR subpixelPositionOnCube;
    SVECTOR svec_154;
    int specialBlockSideOffsetPlayerIsStandingOn;
    int specialBlockIndexPlayerIsStandingOn;
    int faceTypePlayerStandingOn;
    short startTurningLeftNextFrame;
    short startTurningRightNextFrame;
    short turnDelayTimer;
    short turningRightRelated;
    short turningLeftRelated;
    short movementInhibitTimer;
    short forcedRollForwardTimer;
    short debugCamY;
    short debugCamX;
    short debugCameraParam;
    undefined field78_0x17c;
    undefined field79_0x17d;
    undefined field80_0x17e;
    undefined field81_0x17f;
    undefined field82_0x180;
    undefined field83_0x181;
    short debugCameraMode;
    SVECTOR svec_184;
    undefined field86_0x18c;
    undefined field87_0x18d;
    undefined field88_0x18e;
    undefined field89_0x18f;
    undefined field90_0x190;
    undefined field91_0x191;
    undefined field92_0x192;
    undefined field93_0x193;
    int jumpingOrViewportRotationTimer;
    int howMoving198;
    int longJump;
    short* jumpdataPtr;
    int startTurningTo;
    int unusedTurningWhere;
    int field100_0x1ac;
    undefined field101_0x1b0;
    undefined field102_0x1b1;
    short turningTimer;
    short viewpointRotationTimer;
    undefined field105_0x1b6;
    undefined field106_0x1b7;
    undefined field107_0x1b8;
    undefined field108_0x1b9;
    short turningDelta;
    short viewpointRotationAngleIncrement;
    undefined field111_0x1be;
    undefined field112_0x1bf;
    undefined field113_0x1c0;
    undefined field114_0x1c1;
    short turningPhase;
    short viewportRotationAngle;
    undefined field117_0x1c6;
    undefined field118_0x1c7;
    int field119_0x1c8;
    short playerHasControl;
    undefined field121_0x1ce;
    undefined field122_0x1cf;
    undefined field123_0x1d0;
    undefined field124_0x1d1;
    short field_1d2;
    undefined field126_0x1d4;
    undefined field127_0x1d5;
    undefined field128_0x1d6;
    undefined field129_0x1d7;
    undefined field130_0x1d8;
    undefined field131_0x1d9;
    undefined field132_0x1da;
    undefined field133_0x1db;
    undefined field134_0x1dc;
    undefined field135_0x1dd;
    undefined field136_0x1de;
    undefined field137_0x1df;
    undefined field138_0x1e0;
    undefined field139_0x1e1;
    short field_1e2;
    undefined field141_0x1e4;
    undefined field142_0x1e5;
    short onMovingPlatform;
    short jumpingOnMovingPlatform;
    short copycatMoveIndex;
    short alreadyProcessedEntityAction;
    short onGround;
    SVECTOR cameraR1R2TurnDirection;
    SVECTOR cameraR1TurnAmount;
    int ballBlinking;
    int fireTimer;
    int iceColorChangeTimer;
    int acidTimer;
    int movingPlatformEntityIdStandingOn;
    int jumpingInplaceOnTopOfMovingPlatform;
    int turningWhere;
    int delayedLevelEndReason;
    int sunglassTimer;
    int lethargyTimer;
    int bounceTimer;
    int invulnerabilityTimer;
    int startedIceSfx;
    MATRIX matrix_234;
    MATRIX matrix_254;
    MATRIX matrix_274;
    MATRIX matrix_294;
    int turningWhereNextFrame;
    undefined field168_0x2b8;
    undefined field169_0x2b9;
    undefined field170_0x2ba;
    undefined field171_0x2bb;
    short field_2bc;
    short ballMorphShape;
    short flatteningTimer;
    short dying;
    short isRotatingViewport;
    short pad_2c6;
} Player;

typedef int RGB[3];
typedef union BlockColors {
    struct {
        RGB left;
        RGB right;
        RGB forward;
        RGB backward;
        RGB up;
        RGB down;
    } colors;
    int arr[3 * 6];
} BlockColors;

typedef struct TgiFile {
    RGB normalLevelBgColor;
    RGB normalLevelFarColor2Mul;
    RGB normalLevelModelDarkColor;
    RGB normalLevelModelMediumColor;
    RGB normalLevelModelLightColor;
    BlockColors normalBlockColors;
    RGB specialLevelBgColor;
    RGB specialLevelFarColor2Mul;
    RGB specialLevelModelDarkColor;
    RGB specialLevelModelMediumColor;
    RGB specialLevelModelLightColor;
    BlockColors specialBlockColors;
    int numDepthClueCluts; // always 99
    int skyboxFlag; // always 1025
    int lodDistance[7]; // always [90, 70, 40, 20, 80, 60, 40]
    int sideBrightness[6];
    int randomTileRotation;
    int unused148;
    int unused14c;
    int numFixedTextures; // always 7
    int numPlainTileTextureVariationsNormalLevel; // always 4
    int numObjTexturesNormalLevel; // always 50
    int numPlainTileTextureVariationsSpecialLevel; // always 1
    int numObjTexturesSpecialLevel; // always 50
    int part0Words;
    int part1Words;
    int part2Words;
    int part3Words;
    int part4Words;
    int part5Words;
    int part6Words;
    int part7Words;
    int part8Words;
    int part9Words;
    int part10Words;
} TgiFile;

// Part 0: cube texture distance-based fog CLUT lookup table
// Part 1: Model depth cueing table for normal level (short[2048])
// Part 2: Cube texture depth cueing table for normal level (short[2048])
// Part 3: Model fog table for special level (short[2048])
// Part 4: Cube texture depth cueing table for special level (short[2048])
// Part 5: Cube texture variant index table. Table of struct {
//     short part6Index; // Index into part 6 table
//     short numVariants; // Number of variants / animation frames for this logical texture
// };
// Part 6: Cube texture metadata. Table of struct {
//     short baseClut[3];   // Full 64x64 CLUT IDs for 3 brightness levels
//     short baseVramX;     // VRAM X
//     short baseVramY;     // VRAM Y
//     struct {
//         short paletteIdx[3]; // Part 0 palette indexes for 3 brightness levels
//         short vramX; // VRAM X for this mipmap level
//         short vramY; // VRAM Y for this mipmap level
//     } mipmaps[3];
// };
// Part 7: Special level background animation data
// Part 8: Special level background vertex data
// Part 9: Skybox texture metadata & textures
// Part 10: Cube texture data

// Texture indexing into part 5:
// 0-3: Moving block sides
// 4: Crumbling block
// 5: Laser emitter
// 6: Invisible block
// 7-10: Plain tile variations
// 11-: based on object type

// For documentation only. Game accesses using int arrays instead
// and doesn't match otherwise (aliasing issues).
typedef struct GgiFile {
    int numFruitTextures;
    int numParticleTextures;
    int numUnk1Textures;
    int numGuiTextTextures;
    int numUnk2Textures;
    int numBonusWidgetTextures;
    int part0Len;
    int part1Len;
    int part2Len;
    int part3Len;
    int part4Len;
    int part5Len;
    int part6Len;
    int part0Aoff;
    int part0Boff;
    int pad[5];
} GgiFile;

typedef enum GgiField {
    GGI_NUM_FRUIT_TEXTURES,
    GGI_NUM_PARTICLE_TEXTURES,
    GGI_NUM_UNK1_TEXTURES,
    GGI_NUM_GUI_TEXT_TEXTURES,
    GGI_NUM_UNK2_TEXTURES,
    GGI_NUM_BONUS_WIDGET_TEXTURES,
    GGI_PART0_LEN,
    GGI_PART1_LEN,
    GGI_PART2_LEN,
    GGI_PART3_LEN,
    GGI_PART4_LEN,
    GGI_PART5_LEN,
    GGI_PART6_LEN,
    GGI_PART0A_OFF,
    GGI_PART0B_OFF,
} GgiField;

/* Fixed Memory Buffer Addresses */
#define FIXED_BUF(addr)          ((void*)(addr))

#if !VER_EU
#define FILE_BUF                 FIXED_BUF(0x00106000)
#else
#define FILE_BUF                 FIXED_BUF(0x000FD000)
#endif
#if !VER_EU
#define DEVKIT_REPLAY_BUF        FIXED_BUF(0x00200000)
#else
#define DEVKIT_REPLAY_BUF        FIXED_BUF(0x00131000)
#endif
#if !VER_EU
#define TGI_FILE_BUF             FIXED_BUF(0x0013A000)
#else
#define TGI_FILE_BUF             FIXED_BUF(0x00132000)
#endif
#define FMV_RING_BUF             FIXED_BUF(0x00140000)
#define FMV_VLC_BUF_0            FIXED_BUF(0x00150000)
#define LEVEL_PAK_BUF            FIXED_BUF(0x00156000)
#define SIO_DATA_BUF             FIXED_BUF(0x0015D800)
#define LEVEL_DATA_BUF           FIXED_BUF(0x0015E000)
#define ENTITY_COUNT_ADDR        ((void*)((char*)LEVEL_DATA_BUF + 0x13314))
#define ENTITY_DATA_BUF          ((void*)((char*)LEVEL_DATA_BUF + 0x13316))
#define RENDERED_PRIMS_BUF       FIXED_BUF(0x00179000)
#define QUAD_BUF                 FIXED_BUF(0x00191000)
#define FMV_IMG_BUF_0            FIXED_BUF(0x001A0000)
#define FMV_IMG_BUF_1            FIXED_BUF(0x001A6000)
#define CUBE_GRID_BUF            FIXED_BUF(0x001AF000)
#define FMV_VRAM_BACKUP_BUF      FIXED_BUF(0x001B6000)
#define SKYBOX_BUF               FIXED_BUF(0x001C3000)
#if !VER_EU
#define PSX_BUTTON_BG_BUF        FIXED_BUF(0x001E7120)
#else
#define PSX_BUTTON_BG_BUF        FIXED_BUF(0x001EF120)
#endif
#define FMV_VLC_BUF_1            FIXED_BUF(0x001F0000)
#if !VER_EU
#define FACE_DATA_BUF            FIXED_BUF(0x001EA000)
#define TIM_DECOMP_BUF           FIXED_BUF(0x001F6000)
#define KULA_ZALLOCATOR_HEAP     FIXED_BUF(0x001EA000)
#define KULA_ZALLOCATOR_HEAP_END FIXED_BUF(0x001FC000)
#define HIGHSCORE_CUBES_BUF      FIXED_BUF(0x001F98F0)
#else
#define FACE_DATA_BUF            FIXED_BUF(0x001F2000)
#define TIM_DECOMP_BUF           FIXED_BUF(0x001EA000)
#define KULA_ZALLOCATOR_HEAP     FIXED_BUF(0x001F2000)
#define KULA_ZALLOCATOR_HEAP_END FIXED_BUF(0x001FE000)
#define HIGHSCORE_CUBES_BUF      FIXED_BUF(0x001FB8F0)
#endif

#define CUBE_INDEX_AT(x, y, z) (*(short*)((char*)CUBE_GRID_BUF + (x) * 34 * 34 * 2 + (y) * 34 * 2 + (z) * 2))

#define INCLUDE_ASM(FOLDER, NAME) \
    void __maspsx_include_asm_hack_##NAME() { \
        __asm__( \
            ".text # maspsx-keep \n" \
            "\t.align\t2 # maspsx-keep\n" \
            "\t.set noreorder # maspsx-keep\n" \
            "\t.set noat # maspsx-keep\n" \
            ".include \""FOLDER"/"#NAME".s\" # maspsx-keep\n" \
            "\t.set reorder # maspsx-keep\n" \
            "\t.set at # maspsx-keep\n" \
        ); \
    }
#define INCLUDE_RODATA(FOLDER, NAME) \
__asm__( \
    ".section .rodata\n" \
    "\t.include \""FOLDER"/"#NAME".s\"\n" \
    ".section .text" \
)

#endif
