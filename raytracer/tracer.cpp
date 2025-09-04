#include "raylib.h"
#include <cmath>
#include <algorithm>

constexpr double WINDOW_WIDTH = 1200;
constexpr double WINDOW_HEIGHT = 800;
constexpr int FPS = 60;

constexpr double inf = 1e5;

struct m_Circle {
    double x;
    double y;
    double radius;
};

struct m_Ray {
    double o_x;
    double o_y;
    double d_x;
    double d_y;
};

int RayCircleIntersect(m_Circle& circle, m_Ray& ray) {

    float dx = ray.d_x;
    float dy = ray.d_y;
    float ox = ray.o_x;
    float oy = ray.o_y;

    float cx = circle.x;
    float cy = circle.y;
    float r = circle.radius;

    float a = pow(dx, 2) + pow(dy, 2);
    float b = 2*(dx*(ox - cx) + dy*(oy - cy));
    float c = pow((ox - cx), 2) + pow((oy - cy), 2) - pow(r, 2);
    
    float det = pow(b, 2) - 4*a*c;

    if(det <= 0) return inf; //tangent case and not hit case

    float t1 = (-b - sqrtf(det)) / (2*a);
    float t2 = (-b + sqrtf(det)) / (2*a);
    float t = std::min(t1, t2);

    return (t < 0) ? inf : t;
}

int main() {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Raytracing");
    SetTargetFPS(FPS);
    m_Circle source = {150, WINDOW_HEIGHT / 2, 100};
    m_Circle other = {900, WINDOW_HEIGHT / 2, 200};

    while( !WindowShouldClose() ) {


        //move the source circle
        source.x = GetMouseX();
        source.y = GetMouseY();

        //move the hitting circle
        if(IsKeyDown(KEY_RIGHT)) other.x += 5;
        if(IsKeyDown(KEY_LEFT))  other.x -= 5;
        if(IsKeyDown(KEY_DOWN))  other.y += 5;
        if(IsKeyDown(KEY_UP))    other.y -= 5;

        //change radius of hit circle
        if(IsKeyDown(KEY_LEFT_BRACKET))  other.radius -= 5;
        if(IsKeyDown(KEY_RIGHT_BRACKET)) other.radius += 5;

        BeginDrawing();
        ClearBackground(BLACK);

        DrawCircle(source.x, source.y, source.radius, RAYWHITE);
        DrawCircle(other.x, other.y, other.radius, RAYWHITE);

        int num_rays = 360;
        for(int i = 0; i < num_rays; ++i) {
            m_Ray ray = {};

            double angle = i * ((2 * PI) / num_rays); 

            ray.o_x = source.x;
            ray.o_y = source.y;
            ray.d_x = cosf(angle);
            ray.d_y = sinf(angle);

            float t = RayCircleIntersect(other, ray);

            int startPosX = ray.o_x;
            int startPosY = ray.o_y;
            int endPosX = ray.o_x + t * ray.d_x;
            int endPosY = ray.o_y + t * ray.d_y;

            DrawLine(startPosX, startPosY, endPosX, endPosY, RED);
        }

        EndDrawing();

    }

    CloseWindow();
}
