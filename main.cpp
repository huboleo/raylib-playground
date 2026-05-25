#include "raylib.h"
#include <cstddef>
#include <vector>

struct Player {
  Vector2 position;
  float speed;
  float size;
};

int main() {
  InitWindow(1000, 800, "window");
  SetTargetFPS(60);

  Player player{.position = {500, 400}, .speed = 5.0f, .size = 20.0f};

  const float PLAYER_RADIUS{10.0f};

  std::vector<Vector2> points;
  constexpr float POINT_SIZE{10.0f};
  constexpr float POINT_RADIUS{5.0f};

  for (size_t i{0}; i < 20; i++) {
    Vector2 rand_position{.x = (float)GetRandomValue(100, 800),
                          .y = (float)GetRandomValue(100, 600)};
    points.emplace_back(rand_position);
  }

  while (!WindowShouldClose()) {

    if (IsKeyDown(KEY_W) &&
        player.position.y - player.speed >= 0 + player.size) {
      player.position.y -= player.speed;
    }

    if (IsKeyDown(KEY_S) &&
        player.position.y + player.speed <= 800 - player.size) {
      player.position.y += player.speed;
    }

    if (IsKeyDown(KEY_A) &&
        player.position.x - player.speed >= 0 + player.size) {
      player.position.x -= player.speed;
    }

    if (IsKeyDown(KEY_D) &&
        player.position.x + player.speed <= 1000 - player.size) {
      player.position.x += player.speed;
    }

    for (auto it = points.begin(); it != points.end();) {
      Vector2 &point = *it;
      float dx{player.position.x - point.x};
      float dy{player.position.y - point.y};
      float squaredDist{(dx * dx) + (dy * dy)};
      float radius = player.size / 2;
      float squaredRadii{(radius + POINT_RADIUS) *
                         (radius + POINT_RADIUS)};
      if (squaredDist < squaredRadii) {
        it = points.erase(it);
        player.size += 2;
      } else {
        ++it;
      }
    }

    BeginDrawing();
    ClearBackground(RAYWHITE);

    for (auto &point : points) {
      DrawCircleV(point, POINT_SIZE, BLUE);
    }

    DrawCircleV(player.position, player.size, RED);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
