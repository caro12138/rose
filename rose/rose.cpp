#include <iostream>
#include <vector>
#include <cmath>
#include <windows.h>
#include <conio.h>
#include <random>

using namespace std;

// 坐标结构体
struct Point { float x, y; };
// 粒子结构体
struct Particle {
    Point pos, vel;
    int color;
    float life;
};

// 控制台控制
void setCursor(short x, short y) {
    COORD c = { x, y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void hideCursor() {
    CONSOLE_CURSOR_INFO ci = { 1, 0 };
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
}

// 烟花类
class Firework {
    vector<Particle> particles;
    Point launchPos;
    int stage; // 0:发射 1:升空 2:悬停 3:绽放 4:消失
    float timer;
    float riseY;

public:
    Firework(int x) : stage(0), timer(0), riseY(24) {
        launchPos = { (float)x, 24 };
    }

    bool update() {
        timer += 0.05f;
        switch (stage) {
        case 0: // 发射阶段
            setCursor(launchPos.x, 24);
            cout << "|";
            if (timer > 1.5f) stage = 1;
            return true;

        case 1: // 升空阶段
            setCursor(launchPos.x, riseY);
            cout << " ";
            riseY -= 0.8f;
            setCursor(launchPos.x, (int)riseY);
            cout << ".";
            if (riseY < 8) { stage = 2; timer = 0; }
            return true;

        case 2: // 悬停阶段
            setCursor(launchPos.x, (int)riseY);
            cout << (timer < 0.3f ? "O" : "o");
            if (timer > 0.6f) {
                stage = 3;
                // 生成彩虹色粒子
                random_device rd;
                mt19937 gen(rd());
                uniform_int_distribution<> dis(0, 360);
                for (int i = 0; i < 150; i++) {
                    float ang = dis(gen) * 3.14f / 180;
                    float spd = 0.5f + (float)rand() / RAND_MAX * 1.2f;
                    particles.push_back({
                        {launchPos.x, riseY},
                        {cos(ang) * spd, sin(ang) * spd},
                        31 + (i % 6), // 31-36: 红到青的彩虹色
                        1.0f
                        });
                }
            }
            return true;

        case 3: // 绽放阶段
            // 清除旧粒子
            for (auto& p : particles) {
                setCursor(p.pos.x, p.pos.y);
                cout << " ";
            }
            // 更新粒子
            for (auto& p : particles) {
                p.pos.x += p.vel.x;
                p.pos.y += p.vel.y;
                p.vel.y += 0.02f; // 重力
                p.life -= 0.01f;
            }
            // 绘制新粒子
            for (auto& p : particles) {
                if (p.life > 0) {
                    setCursor((int)p.pos.x, (int)p.pos.y);
                    printf("\033[%dm·\033[0m", p.color);
                }
            }
            if (timer > 3.0f) stage = 4;
            return true;

        case 4: // 消失阶段
            for (auto& p : particles) {
                setCursor((int)p.pos.x, (int)p.pos.y);
                cout << " ";
            }
            return false;
        }
        return true;
    }
};

int main() {
    // 初始化控制台
    system("mode con cols=80 lines=25");
    hideCursor();
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode;
    GetConsoleMode(hOut, &mode);
    SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    vector<Firework> fireworks;
    float spawnTimer = 0;

    while (!_kbhit()) {
        spawnTimer += 0.05f;
        // 随机生成新烟花
        if (spawnTimer > 2.0f && rand() % 3 == 0) {
            fireworks.emplace_back(10 + rand() % 60);
            spawnTimer = 0;
        }

        // 更新所有烟花
        for (auto it = fireworks.begin(); it != fireworks.end();) {
            if (!it->update()) it = fireworks.erase(it);
            else ++it;
        }

        Sleep(50);
    }

    // 清理
    system("cls");
    printf("\033[0m");
    return 0;
}