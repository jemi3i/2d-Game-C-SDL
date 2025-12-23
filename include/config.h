#ifndef CONFIG_H
#define CONFIG_H

/* ===== Écran ===== */
#define SCREEN_WIDTH    1200
#define SCREEN_HEIGHT   600
#define GROUND_Y        480

/* ===== Scale global ===== */
#define SPRITE_SCALE    0.5f

/* ===== Sprites du joueur ===== */
#define SPRITE_S1_PATH      "assets/s1.png"
#define SPRITE_S1_WIDTH     624
#define SPRITE_S1_HEIGHT    340
#define SPRITE_S1_FRAMES    3

#define SPRITE_S2_PATH      "assets/s2.png"
#define SPRITE_S2_WIDTH     1814
#define SPRITE_S2_HEIGHT    312
#define SPRITE_S2_FRAMES    8

#define SPRITE_S3_PATH      "assets/s3.png"
#define SPRITE_S3_WIDTH     1645
#define SPRITE_S3_HEIGHT    752

#define SPRITE_S4_PATH      "assets/s4.png"
#define SPRITE_S4_WIDTH     1360
#define SPRITE_S4_HEIGHT    312
#define SPRITE_S4_FRAMES    5

#define SPRITE_S5_PATH      "assets/s5.png"
#define SPRITE_S5_WIDTH     1224
#define SPRITE_S5_HEIGHT    496

/* ===== Sprite du monstre ===== */
#define MONSTER_PATH        "assets/monster.png"
#define MONSTER_WIDTH       2268
#define MONSTER_HEIGHT      284
#define MONSTER_FRAMES      10

/* ===== Vies ===== */
#define MONSTER_VIE_MAX     3

/* ===== Physique ===== */
#define PLAYER_GRAVITY      0.8f
#define PLAYER_JUMP_FORCE   15.0f
#define PLAYER_MAX_SPEED    7.0f
#define PLAYER_ACCEL        0.5f
#define PLAYER_FRICTION     0.3f

#define MONSTER_SPEED       2.0f

/* ===== Animation ===== */
#define PLAYER_ANIM_SPEED   8
#define MONSTER_ANIM_SPEED  6
#define EFFECT_DURATION     5

#endif /* CONFIG_H */
