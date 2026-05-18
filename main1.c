#include <stdio.h>
#include <windows.h> // GetAsyncKeyState, Sleep 사용

#define SCR_W 40
#define SCR_H 20
#define WORLD_W 200
#define WORLD_H 100 

void draw_pixel(int x, int y, int r, int g, int b) {
    if (x < 0 || x >= SCR_W || y < 0 || y >= SCR_H) return;
    printf("\033[%d;%dH\033[48;2;%d;%d;%dm  \033[0m", y + 1, (x * 2) + 1, r, g, b);
}

int main() {
    int playerX = 10;
    int playerY = 10;
    int cameraX = 0;
    int cameraY = 0;

    printf("\033[2J\033[?25l");

    while (1) {
        // 1. 카메라 위치 계산
        cameraX = playerX - (SCR_W / 2);
        if (cameraX < 0) cameraX = 0;
        if (cameraX > WORLD_W - SCR_W) cameraX = WORLD_W - SCR_W;

        cameraY = playerY - (SCR_H / 2);
        if (cameraY < 0) cameraY = 0;
        if (cameraY > WORLD_H - SCR_H) cameraY = WORLD_H - SCR_H;

        printf("\033[1;1H");

        // 2. 렌더링 (배경 그리기)
        for (int y = 0; y < SCR_H; y++) {
            for (int x = 0; x < SCR_W; x++) {
                draw_pixel(x, y, 10, 10, 40);
            }
        }

        // [바둑판 1] 세로줄 그리기 (10칸 간격)
        for (int wx = 0; wx < WORLD_W; wx += 10) {
            int sx = wx - cameraX;
            if (sx >= 0 && sx < SCR_W) {
                for (int wy = 0; wy < WORLD_H; wy++) { // 월드 처음부터 끝까지 배치
                    int sy = wy - cameraY;
                    if (sy >= 0 && sy < SCR_H) {
                        draw_pixel(sx, sy, 70, 70, 70); // 바둑판 선 색상 (회색)
                    }
                }
            }
        }

        // [바둑판 2] 가로줄 그리기 (10칸 간격)
        for (int wy = 0; wy < WORLD_H; wy += 10) {
            int sy = wy - cameraY;
            if (sy >= 0 && sy < SCR_H) {
                for (int wx = 0; wx < WORLD_W; wx++) {
                    int sx = wx - cameraX;
                    if (sx >= 0 && sx < SCR_W) {
                        draw_pixel(sx, sy, 70, 70, 70); // 세로줄과 같은 색상으로 통일
                    }
                }
            }
        }

        // 플레이어 캐릭터 (노란색)
        draw_pixel(playerX - cameraX, playerY - cameraY, 255, 255, 0);

        // UI 출력
        printf("\033[%d;1H", SCR_H + 2);
        printf(" [World X: %3d, Y: %3d] (w,a,s,d: 이동, q:종료) ", playerX, playerY);
        fflush(stdout);

        // 3. 입력 및 로직
        if ((GetAsyncKeyState('A') & 0x8000) && playerX > 0) playerX--;
        if ((GetAsyncKeyState('D') & 0x8000) && playerX < WORLD_W - 1) playerX++;
        if ((GetAsyncKeyState('W') & 0x8000) && playerY > 0) playerY--;
        if ((GetAsyncKeyState('S') & 0x8000) && playerY < WORLD_H - 1) playerY++;
        if (GetAsyncKeyState('Q') & 0x8000) break;

        Sleep(30);
    }

    printf("\033[?25h\033[2J\033[1;1H");
    return 0;
}