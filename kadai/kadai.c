
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "mml_lib.h"

// アニメーション設定
#define FRAMES 2
#define SPEED 230769
#define LOOPS 176

// 色の設定
#define _ 195
#define K 236
#define W 231
#define Y 220
#define D 240
#define G 250

// 16×16のドット絵
unsigned char dot[FRAMES][16][16] = {
    {
        {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
        {_,_,_,_,_,_,Y,Y,Y,Y,_,_,_,_,_,_},
        {_,_,_,_,K,K,K,K,K,K,K,K,_,_,_,_},
        {_,_,_,K,W,W,W,W,W,W,W,W,K,_,_,_},
        {_,_,_,K,W,W,W,W,W,W,W,W,K,_,_,_},
        {_,Y,Y,K,W,W,K,W,W,K,W,W,K,_,_,_},
        {_,Y,Y,K,W,W,K,W,W,K,W,W,K,_,_,_},
        {_,Y,Y,K,W,W,W,W,W,W,W,W,K,_,_,_},
        {_,Y,Y,K,W,W,W,K,K,W,W,W,K,Y,Y,_},
        {_,_,_,K,W,W,W,W,W,W,W,W,K,Y,Y,_},
        {_,_,_,K,W,D,G,D,G,D,G,W,K,Y,Y,_},
        {_,_,_,K,W,D,G,D,G,D,G,W,K,Y,Y,_},
        {_,_,_,K,W,W,W,W,W,W,W,W,K,_,_,_},
        {_,_,_,K,K,K,K,K,K,K,K,K,K,_,_,_},
        {_,_,_,_,K,K,K,_,_,K,K,K,_,_,_,_},
        {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_}
    },
    {
        {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
        {_,_,_,_,_,_,Y,Y,Y,Y,_,_,_,_,_,_},
        {_,_,_,_,K,K,K,K,K,K,K,K,_,_,_,_},
        {_,_,_,K,W,W,W,W,W,W,W,W,K,_,_,_},
        {_,_,_,K,W,W,W,W,W,W,W,W,K,_,_,_},
        {_,_,_,K,W,W,K,W,W,K,W,W,K,Y,Y,_},
        {_,_,_,K,W,W,K,W,W,K,W,W,K,Y,Y,_},
        {_,_,_,K,W,W,W,W,W,W,W,W,K,Y,Y,_},
        {_,Y,Y,K,W,W,W,K,K,W,W,W,K,Y,Y,_},
        {_,Y,Y,K,W,W,W,W,W,W,W,W,K,_,_,_},
        {_,Y,Y,K,W,D,G,D,G,D,G,W,K,_,_,_},
        {_,Y,Y,K,W,D,G,D,G,D,G,W,K,_,_,_},
        {_,_,_,K,W,W,W,W,W,W,W,W,K,_,_,_},
        {_,_,_,K,K,K,K,K,K,K,K,K,K,_,_,_},
        {_,_,_,_,K,K,K,_,_,K,K,K,_,_,_,_},
        {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_}
    }
};

// フルート：主旋律
char melody[8192] =
    "T130 @0 Q7 V8 O5 L8 "

    // ===== 1〜6小節 =====

    // 1
    "O5 D4 E4 F+4 G4 "

    // 2
    "O5 A8 G8 F+4 E8 D8 E4 "

    // 3
    "O5 F+8 G8 A2 R4 "

    // 4
    "O5 D4 F+4 A4 O6 D4 "

    // 5
    "O6 C+8 D8 E2 R4 "

    // 6
    "O5 B8 O6 C+8 D2 R4 "

    // ===== 7〜12小節 =====

    // 7
    "O6 D8 C+8 O5 B8 A8 G8 F+8 E4 "

    // 8
    "O6 D4 O5 A8 G8 F+8 E8 D4 "

    // 9
    "O6 F+8 E8 D8 C+8 O5 B8 A8 G8 F+8 "

    // 10
    "O6 E8 D8 C+8 O5 B8 A8 G8 F+8 E8 "

    // 11
    "O5 A8 G8 F+8 E8 D4 O4 B8 O5 C+8 "

    // 12：装飾音を含む
    "O6 D16 C+16 O5 D4 R2 R8 "

    // ===== 13〜18小節 =====

    // 13
    "O5 A8 G8 F+8 G8 A4 R4 "

    // 14
    "O5 A8 G8 F+8 A4 R4 R8 "

    // 15
    "O5 A8 G8 F+8 G8 A4 R4 "

    // 16
    "O5 B8 A8 G8 F+8 R2 "

    // 17
    "O5 A8 B8 A8 G8 F+8 G8 R4 "

    // 18
    "O5 B8 A8 G8 A8 B8 A8 G8 O6 D8 "

    // ===== 19〜23小節 =====
    // 音符データがないため一旦省略

    // ===== 24〜27小節 =====

    // 24
    "O5 D4 A4 F+4 D8 C+8 "

    // 25
    "O4 B8 A8 G4 F+8 E8 D4 "

    // 26
    "O4 E8 D8 C+4 D8 E8 F+4 "

    // 27
    "O4 D1 ";

// エレキベース
char bass[8192] =
    "T130 @4 Q7 V5 O2 L4 ";

// アコーディオン：高音
char chord1[8192] =
    "T130 @2 Q5 V3 O5 L8 ";

// アコーディオン：中音
char chord2[8192] =
    "T130 @2 Q5 V3 O4 L8 ";

// アコーディオン：低音
char chord3[8192] =
    "T130 @2 Q5 V3 O4 L8 ";

// ドラム
char drums[8192] =
    "T130 @6 Q1 V3 O3 L8 ";

// 音符データの確認
int has_notes(const char *mml)
{
    return strpbrk(mml, "ABCDEFGabcdefg") != NULL;
}

// 音楽の生成と再生
int play_music(void)
{
    if (!has_notes(melody)) {
        return 0;
    }

    // 主旋律をWAVファイルに変換
    mml_to_wav(melody, "theme.wav");

    // macOSでバックグラウンド再生
    system("afplay theme.wav &");

    return 1;
}

// ドット絵を描画
void draw_character(int frame)
{
    printf("\033[H\033[J");

    printf("\n");
    printf("     WELCOME TO THE MARKET!\n\n");

    for (int y = 0; y < 16; y++) {
        for (int x = 0; x < 16; x++) {

            int color = dot[frame][y][x];

            printf("\033[48;5;%dm  \033[0m", color);
        }

        printf("\n");
    }

    printf("\n");
    printf("         SPECIAL SALE!\n");
    printf("      HAPPY SHOPPING!\n");

    fflush(stdout);
}

int main(void)
{
    int playing = play_music();

    if (!playing) {
        printf("アニメーションのみ再生します。\n");
        sleep(2);
    }

    // カーソルを非表示
    printf("\033[?25l");

    // アニメーション
    for (int k = 0; k < LOOPS; k++) {

        draw_character(k % FRAMES);

        usleep(SPEED);
    }

    // ターミナルを元に戻す
    printf("\033[0m\033[?25h");
    fflush(stdout);

    return 0;
}
