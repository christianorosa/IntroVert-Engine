#include "../include/game.h"

#include "../../data/include/sceneLoader.h"
#include "../../graphics/graphics.h"
#include "../../input/include/Input.h"

#include <cmath>
#include <cstdio>

namespace Game
{
    bfp::Camera* g_camera = nullptr;
    Scene* scn = nullptr;
    bfp::VirtualFileSystem* vfs = nullptr;

    namespace
    {
        double g_Time = 0.0;
        constexpr float CAMERA_SPEED = 5.0f;
    }

    void Init()
    {
        scn = new Scene;
        g_camera = new bfp::Camera;
        vfs = new bfp::VirtualFileSystem;

        g_Time = 0.0;

        g_camera->SetPosition(
            bfp::Vector3D(0.0f, 0.0f, -5.0f)
        );

        if (!vfs->MountDirectory("assets"))
        {
            std::printf("ERROR: no se pudo montar assets\n");
        }

        if (!vfs->MountArchive("game.bfa"))
        {
            std::printf("ERROR: no se pudo montar game.bfa\n");
        }

        std::printf("VFS mounts: %d\n", vfs->GetMountCount());

        if (!sceneLoader::LoadScene(
            "levels/level01.json",
            *scn,
            *vfs))
        {
            std::printf("ERROR: no se pudo cargar la escena\n");
        }

        std::printf(
            "Scene objects after load: %zu\n",
            scn->objects.size()
        );
    }

    void Update(double deltaTime)
    {
        if (scn == nullptr || g_camera == nullptr)
            return;

        g_Time += deltaTime;

        const float movement =
            CAMERA_SPEED * static_cast<float>(deltaTime);

        bfp::Vector3D direction(0.0f, 0.0f, 0.0f);

        if (Input::IsKeyDown('W'))
            direction.z += 1.0f;

        if (Input::IsKeyDown('S'))
            direction.z -= 1.0f;

        if (Input::IsKeyDown('A'))
            direction.x -= 1.0f;

        if (Input::IsKeyDown('D'))
            direction.x += 1.0f;

        if (direction.x != 0.0f || direction.z != 0.0f)
        {
            direction.Normalize();
            g_camera->MoveCamera(direction, movement);
        }

        for (SceneObject& obj : scn->objects)
        {
            switch (obj.type)
            {
            case SceneObjectType::Cube:
            {
                /*obj.transform.rotation.y +=
                    90.0f * static_cast<float>(deltaTime);*/

                /*obj.transform.position.x =
                    3.0f * std::sin(static_cast<float>(g_Time * 2.0));*/

                /*obj.transform.scale.x =
                    1.0f +
                    0.5f * std::sin(static_cast<float>(g_Time * 4.0));

                obj.transform.scale.y =
                    1.0f +
                    0.5f * std::sin(static_cast<float>(g_Time * 4.0));

                obj.transform.scale.z = 1.0f;*/
                obj.transform.UpdateMatrix();

                break;
            }

            case SceneObjectType::Circle:
            default:
                break;
            }
        }
    }

    void Render()
    {
        if (scn == nullptr || g_camera == nullptr)
            return;

        // Calcular la matriz de vista con la posición actual de la cámara.
        const bfp::Vector3D cameraPos =
            g_camera->GetPosition();

        bfp::Vector3D cameraDir =
            g_camera->GetLookDirection() - cameraPos;

        bfp::Vector3D cameraUp =
            g_camera->GetUpDirection();

        bfp::Vector3D cameraRight =
            g_camera->GetRightDirection();

        cameraDir.Normalize();

        bfp::Matrix4x4 viewMatrix;

        viewMatrix.CreateViewMatrix(
            cameraPos,
            cameraDir,
            cameraUp,
            cameraRight
        );

        const Graphics::color red =
            Graphics::Color::paint(255, 0, 0);

        const Graphics::color green =
            Graphics::Color::paint(0, 255, 0);

        const Graphics::color blue =
            Graphics::Color::paint(0, 0, 255);

        const Graphics::color yellow =
            Graphics::Color::paint(255, 255, 0);

        Graphics::Clear(red, green, blue, yellow);

        for (SceneObject& obj : scn->objects)
        {
            switch (obj.type)
            {
            case SceneObjectType::Line:
            {
                Graphics::color color =
                    Graphics::Color::paint(255, 0, 255);

                Graphics::DrawLine(
                    static_cast<int>(obj.transform.position.x),
                    static_cast<int>(obj.transform.position.y),
                    static_cast<int>(obj.transform.position.x + 100.0f),
                    static_cast<int>(obj.transform.position.y),
                    color
                );

                break;
            }

            case SceneObjectType::Rectangle:
            {
                Graphics::color color =
                    Graphics::Color::paint(0, 255, 0);

                Graphics::DrawRect(
                    static_cast<int>(obj.transform.position.x),
                    static_cast<int>(obj.transform.position.y),
                    static_cast<int>(obj.width),
                    static_cast<int>(obj.height),
                    color
                );

                break;
            }

            case SceneObjectType::Circle:
            {
                Graphics::color color =
                    Graphics::Color::paint(0, 155, 55);

                // Estas llamadas aún no incorporan la matriz de vista.
                Graphics::DrawCircle(
                    bfp::Vector3D(55.0f, 0.0f, 5.0f),
                    static_cast<int>(obj.radius),
                    obj.transform.GetMatrix(),
                    color
                );

                Graphics::DrawCircle(
                    bfp::Vector3D(0.0f, 55.0f, 5.0f),
                    static_cast<int>(obj.radius),
                    obj.transform.GetMatrix(),
                    color
                );

                Graphics::DrawCircle(
                    bfp::Vector3D(0.0f, 0.0f, 5.0f),
                    static_cast<int>(obj.radius),
                    obj.transform.GetMatrix(),
                    color
                );

                break;
            }

            case SceneObjectType::Cube:
            {
                Graphics::color color =
                    Graphics::Color::paint(0, 0, 0);

                Graphics::DrawCube(
                    obj.transform.GetMatrix(),
                    viewMatrix,
                    color
                );

                break;
            }

            default:
                break;
            }
        }
    }

    void Shutdown()
    {
        delete g_camera;
        g_camera = nullptr;

        delete scn;
        scn = nullptr;

        delete vfs;
        vfs = nullptr;
    }
}
