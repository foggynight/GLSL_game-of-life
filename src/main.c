#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include <raylib.h>

#define ALIVE (Color){ 255, 255, 255, 255 }
#define DEAD  (Color){   0,   0,   0, 255 }

const int screen_w = 1280;
const int screen_h = 720;

const float world_w = 160;
const float world_h = 90;

const int target_fps = 10;
const double update_delay = 1.0 / target_fps;

void error(const char *msg) {
    fprintf(stderr, "error: %s\n", msg);
    exit(1);
}

void spawn_glider_R(int x, int y) {
    DrawPixel(x, y + 1, ALIVE);
    for (int i = 0; i < 3; ++i) {
        DrawPixel(x + 1, y + i, ALIVE);
    }
    DrawPixel(x + 2, y + 2, ALIVE);
}

int main(void) {
    const char *frag_shader_path = "src/shader.frag";

    InitWindow(screen_w, screen_h, "Conway's: Game of Life (GLSL)");
    SetTargetFPS(target_fps);

    Shader shader = LoadShader(0, frag_shader_path);
    if (shader.id <= 0) error("failed to load shader");

    int location_resolution = GetShaderLocation(shader, "resolution");
    const float resolution[2] = { world_w, world_h };
    SetShaderValue(shader, location_resolution, resolution, SHADER_UNIFORM_VEC2);

    RenderTexture2D world1 = LoadRenderTexture(world_w, world_h);
    RenderTexture2D world2 = LoadRenderTexture(world_w, world_h);

    // Pointers to be swapped.
    RenderTexture2D *world_curr = &world1;
    RenderTexture2D *world_prev = &world2;

    // Initialize worlds.
    BeginTextureMode(world1);
        spawn_glider_R(10, 20);
        spawn_glider_R(30, 40);
        spawn_glider_R(60, 50);
        spawn_glider_R(90, 20);
        spawn_glider_R(120, 60);
        spawn_glider_R(150, 20);
    EndTextureMode();
    BeginTextureMode(world2);
        DrawRectangle(0, 0, world_w, world_h, DEAD);
    EndTextureMode();

    double update_time = 0.0;
    SetTargetFPS(target_fps);
    while (!WindowShouldClose()) {
        ClearBackground(BLACK);
        BeginDrawing();
            DrawTexturePro(
                world_curr->texture,
                (Rectangle){ 0, 0, world_w, world_h },
                (Rectangle){ 0, 0, screen_w, screen_h },
                (Vector2){ 0, 0 },
                0,
                WHITE);
        EndDrawing();

        update_time += GetFrameTime();
        if (update_time >= update_delay) {
            update_time = 0.0;

            RenderTexture2D *curr = world_curr;
            world_curr = world_prev;
            world_prev = curr;

            BeginTextureMode(*world_curr);
                BeginShaderMode(shader);
                    DrawTexturePro(
                        world_prev->texture,
                        (Rectangle){ 0, 0, world_w, -world_h },
                        (Rectangle){ 0, 0, world_w, world_h },
                        (Vector2){ 0, 0 },
                        0,
                        WHITE);
                EndShaderMode();
            EndTextureMode();
        }
    }

    UnloadRenderTexture(world2);
    UnloadRenderTexture(world1);
    UnloadShader(shader);
    CloseWindow();
    return 0;
}
