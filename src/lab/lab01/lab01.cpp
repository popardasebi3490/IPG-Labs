#include "lab/lab01/lab01.h"

#include <vector>

using namespace std;
using namespace lab;

Lab01::Lab01()
{
    window->SetSize(1280, 720);
}


Lab01::~Lab01()
{
}

void Lab01::Initialize()
{
    Exercise1();
    Exercise2();
    Exercise3();
    Exercise4();
    Exercise5();
    Exercise6();
    Bonus2();
}

void Lab01::Exercise1()
{
    SetExercise();

    // TODO(student): Ex. 1
    {
        SetPanel("1", { -3, -2, 100 }, { 0, 0, 1280, 720 });

        glm::vec2 v1(5, 2);
        glm::vec2 v2(2, 3);

        RenderVector(v1, glm::vec3(1, 0, 0), "v1");
        RenderVector(v2, glm::vec3(0, 1, 0), "v2");

        glm::vec2 v12 = v1 + v2;

        RenderVector(v12, glm::vec3(0, 0, 1), "v12");

        RenderVector(v2, glm::vec3(0, 1, 0), "v2", v1);

        RenderVector(v1, glm::vec3(1, 0, 0), "v1", v2);
    }
}

void Lab01::Exercise2()
{
    SetExercise();

    // TODO(student): Ex. 2
    {
        SetPanel("2", { -7, -5, 75 }, { 0, 0, 1280, 720 });

        {
            glm::vec2 p1(1, 1);
            glm::vec2 p2(3, -3);

            RenderPoint(p1, glm::vec3(1, 0, 0), "P1");
            RenderPoint(p2, glm::vec3(0, 0, 1), "P2");

            glm::vec2 v21 = p1 - p2;

            RenderVector(v21, glm::vec3(1, 0, 1), "v21", p2);
        }

        {
            glm::vec2 p3(-1, -2);
            glm::vec2 p4(-5, -4);

            RenderPoint(p3, glm::vec3(1, 0, 0), "P3");
            RenderPoint(p4, glm::vec3(0, 0, 1), "P4");

            glm::vec2 v43 = p3 - p4;

            RenderVector(v43, glm::vec3(1, 0, 1), "v43", p4);
        }

        {
            glm::vec2 p5(6, 3);
            glm::vec2 p6(4, 1);

            RenderPoint(p5, glm::vec3(1, 0, 0), "P5");
            RenderPoint(p6, glm::vec3(0, 0, 1), "P6");

            glm::vec2 v56 = p6 - p5;

            RenderVector(v56, glm::vec3(1, 0, 1), "v56", p5);
        }

        {
            glm::vec2 p7(5, 4);
            glm::vec2 p8(-3, 4);

            RenderPoint(p7, glm::vec3(1, 0, 0), "P7");
            RenderPoint(p8, glm::vec3(0, 0, 1), "P8");

            glm::vec2 v87 = p7 - p8;

            RenderVector(v87, glm::vec3(1, 0, 1), "v87", p8);
        }
    }
}

void Lab01::Exercise3()
{
    SetExercise();

    // TODO(student): Ex. 3
    {
        SetPanel("3", { -7, -5, 75 }, { 0, 0, 1280, 720 });

        glm::vec2 v1(4, 3);
        glm::vec2 v2(-3, 3);
        glm::vec2 v3(-6, -2);
        glm::vec2 v4(-2, -4);
        glm::vec2 v5(3, -2);

        RenderVector(v1, glm::vec3(1, 0, 0), "v1");
        RenderVector(v2, glm::vec3(0, 1, 0), "v2");
        RenderVector(v3, glm::vec3(0, 1, 1), "v3");
        RenderVector(v4, glm::vec3(0, 0, 1), "v4");
        RenderVector(v5, glm::vec3(1, 0, 1), "v5");

        glm::vec2 origin(0, 0);

        RenderVector(glm::normalize(v1), glm::vec3(0, 0, 0), "", origin);
        RenderVector(glm::normalize(v2), glm::vec3(0, 0, 0), "", origin);
        RenderVector(glm::normalize(v3), glm::vec3(0, 0, 0), "", origin);
        RenderVector(glm::normalize(v4), glm::vec3(0, 0, 0), "", origin);
        RenderVector(glm::normalize(v5), glm::vec3(0, 0, 0), "", origin);
    }
}

void Lab01::Exercise4()
{
    SetExercise ();

    // TODO(student): Ex. 4
    {
        SetPanel("4", { -3, -2, 100 }, { 0, 0, 1280, 720 });

        glm::vec2 v1(4, 1.5);
        glm::vec2 v2(2, 3);

        RenderVector(v1, glm::vec3(1, 0, 0), "v1");
        RenderVector(v2, glm::vec3(0, 1, 0), "v2");

        float inner_start_angle = std::atan2(v1.y, v1.x);
        
        glm::vec2 norm_v1 = glm::normalize(v1);
        glm::vec2 norm_v2 = glm::normalize(v2);
        float inner_angle = std::acos(glm::dot(norm_v1, norm_v2));

        glm::vec2 center(0, 0);
        float radius = 3.0f;

        RenderArc(inner_start_angle, inner_angle, glm::vec3(0, 0, 1), radius, center);

        // Bonus ex1

        float outside_start_angle = std::atan2(v2.y, v2.x);
        float outside_angle = 2.0f * glm::pi<float>() - inner_angle;
        
        RenderArc(outside_start_angle, outside_angle, glm::vec3(1, 0, 1), 1.0f, center);
    }
}

void Lab01::Exercise5()
{
    SetExercise();

    // TODO(student): Ex. 5
    {
        SetPanel("5", { -7, -5, 75 }, { 0, 0, 1280, 720 });

        {
            glm::vec2 p1(1, 1);
            glm::vec2 p2(3, 1);
            glm::vec2 p3(2, 4);

            RenderTriangle(p1, p2, p3, glm::vec3(0, 1, 1));

            RenderPoint(p1, glm::vec3(1, 0, 0), "P1");
            RenderPoint(p2, glm::vec3(0, 0, 1), "P2");
            RenderPoint(p3, glm::vec3(0, 1, 0), "P3");
       
            float a = glm::length(p2 - p1);
            float b = glm::length(p3 - p2);
            float c = glm::length(p1 - p3);

            float semi_perimeter = (a + b + c) / 2.0f;
            float area = std::sqrt(semi_perimeter * (semi_perimeter - a) * (semi_perimeter - b) * (semi_perimeter - c));

            glm::vec2 center = (p1 + p2 + p3) / 3.0f;

            RenderText(center, std::to_string(area), glm::vec3(0, 0, 0), 1.0f);
        }

        {
            glm::vec2 p1(-1.5, -3.7);
            glm::vec2 p2(-2.5, 3.2);
            glm::vec2 p3(-6.1, 2.9);

            RenderTriangle(p1, p2, p3, glm::vec3(0, 1, 1));

            RenderPoint(p1, glm::vec3(1, 0, 0), "P1");
            RenderPoint(p2, glm::vec3(0, 0, 1), "P2");
            RenderPoint(p3, glm::vec3(0, 1, 0), "P3");

            float a = glm::length(p2 - p1);
            float b = glm::length(p3 - p2);
            float c = glm::length(p1 - p3);

            float semi_perimeter = (a + b + c) / 2.0f;
            float area = std::sqrt(semi_perimeter * (semi_perimeter - a) * (semi_perimeter - b) * (semi_perimeter - c));

            glm::vec2 center = (p1 + p2 + p3) / 3.0f;

            RenderText(center, std::to_string(area), glm::vec3(0, 0, 0), 1.0f);
        }

        {
            glm::vec2 p1(2.3, -2.1);
            glm::vec2 p2(7.1, -3.5);
            glm::vec2 p3(7.5, 3.7);

            RenderTriangle(p1, p2, p3, glm::vec3(0, 1, 1));

            RenderPoint(p1, glm::vec3(1, 0, 0), "P1");
            RenderPoint(p2, glm::vec3(0, 0, 1), "P2");
            RenderPoint(p3, glm::vec3(0, 1, 0), "P3");

            float a = glm::length(p2 - p1);
            float b = glm::length(p3 - p2);
            float c = glm::length(p1 - p3);

            float semi_perimeter = (a + b + c) / 2.0f;
            float area = std::sqrt(semi_perimeter * (semi_perimeter - a) * (semi_perimeter - b) * (semi_perimeter - c));

            glm::vec2 center = (p1 + p2 + p3) / 3.0f;

            RenderText(center, std::to_string(area), glm::vec3(0, 0, 0), 1.0f);
        }
    }
} 

void Lab01::Exercise6()
{
    SetExercise();

    // TODO(student): Ex. 6
    {
        SetPanel("6", { -7, -5, 75 }, { 0, 0, 1280, 720 });

        glm::vec2 p1(-4, 3);
        glm::vec2 p2(6, 2);
        glm::vec2 p3(1, -4);

        RenderTriangle(p1, p2, p3, glm::vec3(0, 1, 1));

        RenderPoint(p1, glm::vec3(0, 0, 1), "P1");
        RenderPoint(p2, glm::vec3(0, 0, 1), "P2");
        RenderPoint(p3, glm::vec3(0, 0, 1), "P3");

        std::vector<glm::vec2> check_points{
            glm::vec2(1, 1), glm::vec2(3.21, 3.2),
            glm::vec2(-2.16, 2.9), glm::vec2(2, -2),
            glm::vec2(-1.1, -0.9), glm::vec2(-1.9, 2.1),
            glm::vec2(-4, 0), glm::vec2(-4, -2.5),
            glm::vec2(4.5, 1.1), glm::vec2(5.9, -3.1),
            glm::vec2(7.1, 1.9), glm::vec2(-5.9, 1.5)
        };

        float a = glm::length(p2 - p1);
        float b = glm::length(p3 - p2);
        float c = glm::length(p1 - p3);
        float s = (a + b + c) / 2.0f;
        float area_v1v2v3 = std::sqrt(s * (s - a) * (s - b) * (s - c));

        const float EPSILON = 0.01f;

        for (const glm::vec2 &check_point : check_points) 
        {
            // p, v1, v2
            float a1 = glm::length(p2 - p1);
            float b1 = glm::length(check_point - p2);
            float c1 = glm::length(p1 - check_point);
            float s1 = (a1 + b1 + c1) / 2.0f;
            float area_pv1v2 = std::sqrt(s1 * (s1 - a1) * (s1 - b1) * (s1 - c1));

            // p, v1, v3
            float a2 = glm::length(check_point - p1);
            float b2 = glm::length(p3 - p1);
            float c2 = glm::length(p3 - check_point);
            float s2 = (a2 + b2 + c2) / 2.0f;
            float area_pv1v3 = std::sqrt(s2 * (s2 - a2) * (s2 - b2) * (s2 - c2));

            // p, v2, v3
            float a3 = glm::length(p2 - check_point);
            float b3 = glm::length(p3 - p2);
            float c3 = glm::length(check_point - p3);
            float s3 = (a3 + b3 + c3) / 2.0f;
            float area_pv2v3 = std::sqrt(s3 * (s3 - a3) * (s3 - b3) * (s3 - c3));

            bool inside_triangle = abs(area_v1v2v3 - (area_pv1v3 + area_pv1v2 + area_pv2v3)) < EPSILON;
            
            glm::vec3 color = inside_triangle ? glm::vec3(0, 1, 0) : glm::vec3(1, 0, 0);

            if (color == glm::vec3(0, 1, 0)) RenderPoint(check_point, color, "IN");
            else RenderPoint(check_point, color, "OUT");
        }
    }
}

void Lab01::Bonus2()
{
    SetExercise();

    // TODO(student): BONUS 2 - Draw `steps` quarter circle arcs, starting from `start_point`
    // with `start_radius`, with the radii following the Fibonacci sequence
    
       SetPanel("7", { 0, 0, 72 }, { 0, 0, 1280, 720 });

        const int steps = 20;
        const glm::vec2 start_point(0, 0);      // the bottom-left corner of the window
        const float start_radius = 720.0f / 72.0f; // the height of the window

        std::vector<float> fib(steps, 0.0f);
        fib[0] = 1.0f;
        fib[1] = 1.0f;
        for (int i = 2; i < steps; i++)
        {
            fib[i] = fib[i - 1] + fib[i - 2];
        }

		float scale = start_radius / fib[steps - 1];
        for (int i = 0; i < steps; i++)
        {
            fib[i] *= scale;
        }

        float move_angle = glm::half_pi<float>();
        float end_angle = glm::pi<float>();
        glm::vec2 center = start_point + glm::vec2(fib[steps - 1], 0.0f);

        for (int i = steps - 1; i >= 0; i--)
        {
            float start_angle = end_angle - move_angle;

            RenderArc(start_angle, move_angle, glm::vec3(0, 0, 1), fib[i], center);

            if (i > 0)
            {
                center += (fib[i] - fib[i - 1]) * glm::vec2(std::cos(start_angle), std::sin(start_angle));
            }

            end_angle = start_angle;
        }

        RenderPoint(start_point, glm::vec3(1, 0, 0), "P");
}

