
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "mml_lib.h"

// ==============================
// アニメーション設定
// ==============================

#define FRAMES 4
#define BPM 180
#define BEATS 64

#define SPEED (60000000 / BPM / 4)
#define LOOPS (BEATS * 4)

// ==============================
// 色の設定
// ==============================

#define _ 153  // 空
#define K 236  // 髪・靴
#define W 231  // 体操服
#define R 196  // 赤いハチマキ
#define H 223  // 肌
#define N 24   // 紺色の短パン
#define G 114  // 芝生
#define T 173  // 運動場
#define L 255  // 白線

// ==============================
// 16×16のドット絵
// ==============================

unsigned char dot[FRAMES][16][16] = {

    // フレーム1：大きく足を開く
    {
        {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
        {_,_,_,_,_,_,K,K,K,K,_,_,_,_,_,_},
        {_,_,_,_,_,K,K,K,K,K,K,_,_,_,_,_},
        {_,_,_,R,R,R,R,R,R,R,R,_,_,_,_,_},
        {_,_,R,R,_,_,H,H,H,H,K,_,_,_,_,_},
        {_,_,_,_,_,_,H,H,H,H,H,_,_,_,_,_},
        {_,_,_,_,_,_,_,H,H,_,_,_,_,_,_,_},
        {_,_,_,_,H,H,W,W,W,W,_,_,H,_,_,_},
        {_,_,_,H,H,_,W,W,W,W,H,H,H,_,_,_},
        {_,_,_,_,_,_,W,W,W,W,_,_,_,_,_,_},
        {_,_,_,_,_,_,N,N,N,N,_,_,_,_,_,_},
        {_,_,_,_,_,N,N,_,_,N,N,_,_,_,_,_},
        {_,_,_,_,H,H,_,_,_,_,H,H,_,_,_,_},
        {_,_,_,H,H,_,_,_,_,_,_,H,H,_,_,_},
        {_,_,K,K,K,_,_,_,_,_,_,K,K,K,_,_},
        {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_}
    },

    // フレーム2：右足を曲げる
    {
        {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
        {_,_,_,_,_,_,K,K,K,K,_,_,_,_,_,_},
        {_,_,_,_,_,K,K,K,K,K,K,_,_,_,_,_},
        {_,_,R,R,R,R,R,R,R,R,R,_,_,_,_,_},
        {_,_,_,_,_,_,H,H,H,H,K,_,_,_,_,_},
        {_,_,_,_,_,_,H,H,H,H,H,_,_,_,_,_},
        {_,_,_,_,_,_,_,H,H,_,_,_,_,_,_,_},
        {_,_,_,_,H,H,W,W,W,W,H,H,_,_,_,_},
        {_,_,_,_,_,H,W,W,W,W,_,H,H,_,_,_},
        {_,_,_,_,_,_,W,W,W,W,_,_,_,_,_,_},
        {_,_,_,_,_,_,N,N,N,N,_,_,_,_,_,_},
        {_,_,_,_,_,_,N,N,_,N,N,_,_,_,_,_},
        {_,_,_,_,_,H,H,_,_,_,H,H,_,_,_,_},
        {_,_,_,_,_,H,_,_,_,H,H,_,_,_,_,_},
        {_,_,_,_,K,K,K,_,_,K,K,_,_,_,_,_},
        {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_}
    },

    // フレーム3：反対側の足を前に出す
    {
        {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
        {_,_,_,_,_,_,K,K,K,K,_,_,_,_,_,_},
        {_,_,_,_,_,K,K,K,K,K,K,_,_,_,_,_},
        {_,_,_,R,R,R,R,R,R,R,R,_,_,_,_,_},
        {_,_,R,R,_,_,H,H,H,H,K,_,_,_,_,_},
        {_,_,_,_,_,_,H,H,H,H,H,_,_,_,_,_},
        {_,_,_,_,_,_,_,H,H,_,_,_,_,_,_,_},
        {_,_,_,H,H,H,W,W,W,W,H,H,_,_,_,_},
        {_,_,_,H,_,_,W,W,W,W,_,H,H,_,_,_},
        {_,_,_,_,_,_,W,W,W,W,_,_,_,_,_,_},
        {_,_,_,_,_,_,N,N,N,N,_,_,_,_,_,_},
        {_,_,_,_,_,N,N,_,_,N,N,_,_,_,_,_},
        {_,_,_,_,H,H,_,_,_,_,H,H,_,_,_,_},
        {_,_,_,H,H,_,_,_,_,_,_,H,H,_,_,_},
        {_,_,K,K,K,_,_,_,_,_,_,K,K,K,_,_},
        {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_}
    },

    // フレーム4：左足を曲げる
    {
        {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
        {_,_,_,_,_,_,K,K,K,K,_,_,_,_,_,_},
        {_,_,_,_,_,K,K,K,K,K,K,_,_,_,_,_},
        {_,_,R,R,R,R,R,R,R,R,R,_,_,_,_,_},
        {_,_,_,_,_,_,H,H,H,H,K,_,_,_,_,_},
        {_,_,_,_,_,_,H,H,H,H,H,_,_,_,_,_},
        {_,_,_,_,_,_,_,H,H,_,_,_,_,_,_,_},
        {_,_,_,_,H,H,W,W,W,W,_,_,H,_,_,_},
        {_,_,_,H,H,_,W,W,W,W,H,H,H,_,_,_},
        {_,_,_,_,_,_,W,W,W,W,_,_,_,_,_,_},
        {_,_,_,_,_,_,N,N,N,N,_,_,_,_,_,_},
        {_,_,_,_,_,_,N,N,_,N,N,_,_,_,_,_},
        {_,_,_,_,_,H,H,_,_,_,H,H,_,_,_,_},
        {_,_,_,_,_,_,H,H,_,_,_,H,_,_,_,_},
        {_,_,_,_,_,_,K,K,_,_,K,K,K,_,_,_},
        {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_}
    }
};

// ==============================
// 天国と地獄
// ==============================

char melody[] =

    "T180 @0 Q7 V8 O5 L8 "

    // 第1フレーズ
    "G2 A8 O6 C8 O5 B8 A8 "
    "O6 D4 D4 D8 E8 O5 B8 O6 C8 "
    "O5 A4 A4 A8 O6 C8 O5 B8 A8 "
    "G8 O6 G8 F+8 E8 D8 C8 O5 B8 A8 "

    // 第2フレーズ
    "G2 A8 O6 C8 O5 B8 A8 "
    "O6 D4 D4 D8 E8 O5 B8 O6 C8 "
    "O5 A4 A4 A8 O6 C8 O5 B8 A8 "
    "G8 O6 D8 O5 A8 B8 G4 D4 "

    // 第3フレーズ
    "G2 A8 O6 C8 O5 B8 A8 "
    "O6 D4 D4 D8 E8 O5 B8 O6 C8 "
    "O5 A4 A4 A8 O6 C8 O5 B8 A8 "
    "G8 O6 G8 F+8 E8 D8 C8 O5 B8 A8 "

    // 第4フレーズ
    "G2 A8 O6 C8 O5 B8 A8 "
    "O6 D4 D4 D8 E8 O5 B8 O6 C8 "
    "O5 A4 A4 A8 O6 C8 O5 B8 A8 "
    "G8 O6 D8 O5 A8 B8 G2 ";

// 音楽の生成と再生

int play_music(void)
{
    mml_to_wav(melody, "cancan.wav");

    return system("afplay cancan.wav &") == 0;
}

// 色付きピクセルの描画

void pixel(int color)
{
    printf("\033[48;5;%dm  \033[0m", color);
}


// 運動会アニメーション

void draw_character(int frame, int step)
{
    // カーソルを画面左上に移動
    printf("\033[H");

    printf("\n");
    printf("        SPORTS FESTIVAL!\n");
    printf("         RUN! RUN! RUN!\n\n");

    // 万国旗
    for (int x = 0; x < 16; x++) {

        int colors[] = {196, 220, 33, 231};

        if (x % 2 == 0) {
            pixel(colors[((x + step / 2) / 2) % 4]);
        } else {
            pixel(_);
        }
    }

    printf("\n");

    // キャラクターと背景
    for (int y = 0; y < 16; y++) {

        for (int x = 0; x < 16; x++) {

            int color = dot[frame][y][x];

            // 背景部分のみ変更
            if (color == _) {

                if (y >= 13) {
                    color = T;
                } else if (y >= 10) {
                    color = G;
                }
            }

            pixel(color);
        }

        printf("\n");
    }

    // 移動するトラックの白線
    for (int x = 0; x < 16; x++) {

        if ((x + step) % 8 < 4) {
            pixel(L);
        } else {
            pixel(T);
        }
    }

    printf("\n");

    // トラック
    for (int x = 0; x < 16; x++) {
        pixel(T);
    }

    printf("\n\n");

    // 進行状況
    int progress = (step + 1) * 20 / LOOPS;

    printf("     [");

    for (int i = 0; i < 20; i++) {
        printf("%s", i < progress ? "#" : "-");
    }

    printf("]\n");

    printf("           %3d%%\n",
           (step + 1) * 100 / LOOPS);

    fflush(stdout);
}

// ゴール後演出

void draw_goal(void)
{
    printf("\033[H\033[J");

    printf("\n");
    printf("================================\n");
    printf("\n");
    printf("            GOAL!!\n");
    printf("\n");
    printf("================================\n\n");

    for (int y = 0; y < 16; y++) {

        for (int x = 0; x < 16; x++) {

            int color = dot[0][y][x];

            if (color == _) {
                color = y >= 13 ? T : _;
            }

            // ゴールテープ
            if (y == 9 && color == _) {
                color = R;
            }

            pixel(color);
        }

        printf("\n");
    }

    printf("\n");
    printf("          FINISH!!\n");
    printf("         GREAT JOB!\n\n");

    fflush(stdout);
}

// メイン処理

int main(void)
{
    // 画面をクリア
    printf("\033[2J\033[H");

    // スタート演出
    printf("\n\n");
    printf("          READY...\n");
    fflush(stdout);

    sleep(1);

    printf("\033[2J\033[H");
    printf("\n\n");
    printf("            GO!!\n");
    fflush(stdout);

    usleep(300000);

    // 音楽再生
    int playing = play_music();

    if (!playing) {
        printf("音楽の再生に失敗しました。\n");
        sleep(1);
    }

    // カーソル非表示
    printf("\033[?25l");
    printf("\033[2J\033[H");

    // アニメーション開始
    for (int k = 0; k < LOOPS; k++) {

        draw_character(k % FRAMES, k);

        usleep(SPEED);
    }

    // ゴール演出
    draw_goal();

    sleep(3);

    // ターミナルの設定を元に戻す
    printf("\033[0m\033[?25h");

    fflush(stdout);

    return 0;
}
