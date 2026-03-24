#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include <raylib.h>

#define ALIVE (Color){ 255, 255, 255, 255 }
#define DEAD  (Color){   0,   0,   0, 255 }

const int target_fps = 10;
const double update_delay = 1.0 / target_fps;

const int screen_w = 1280;
const int screen_h = 720;

const float world_w = 160;
const float world_h = 90;

const char char_alive = '#';
const char char_dead  = '.';

void error(const char *msg) {
    fprintf(stderr, "error: %s\n", msg);
    exit(1);
}

// Must be called inside "BeginTextureMode" and "EndTextureMode" of world.
void load_world(const char *world_filename) {
    FILE *file = fopen(world_filename, "r");
    if (file == NULL) { error("failed to open world file"); }

    char *buffer = malloc(world_w + 2);
    if (!buffer) { error("failed to allocate world row"); }

    int y = 0;
    while (fgets(buffer, world_w + 2, file) != NULL) {
        for (int x = 0; x < world_w; ++x) {
            Color color = (buffer[x] == char_alive) ? ALIVE : DEAD;
            DrawPixel(x, world_h - y - 1, color);
        }
        if (y++ >= world_h) { break; }
    }

    free(buffer);
}

void spawn_glider_R(int x, int y) {
    DrawPixel(x, y + 1, ALIVE);
    for (int i = 0; i < 3; ++i) {
        DrawPixel(x + 1, y + i, ALIVE);
    }
    DrawPixel(x + 2, y + 2, ALIVE);
}

int main(int argc, char **argv) {
    const char *world_filename = NULL;
    if (argc > 1) { world_filename = argv[1]; }

    InitWindow(screen_w, screen_h, "Conway's: Game of Life (GLSL)");
    SetTargetFPS(target_fps);

    const char *frag_shader_path = "src/shader.frag";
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
        DrawRectangle(0, 0, world_w, world_h, DEAD);
        if (world_filename != NULL) {
            load_world(world_filename);
        }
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
