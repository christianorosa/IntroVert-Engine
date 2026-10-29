#include "../include/game.h"

#include "../../data/include/sceneLoader.h"
#include "../../graphics/graphics.h"
#include "../../input/include/Input.h"

#include <windows.h>
#include <cmath>
#include <cstdio>
#include <filesystem>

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
        g_Time = 0.0;

        scn = new Scene();
        g_camera = new bfp::Camera();
        vfs = new bfp::VirtualFileSystem();

        bfp::Vector3D cameraPosition(
            0.0f, 0.0f, -5.0f
        );

        g_camera->SetPosition(cameraPosition);

        std::printf(
            "Directorio de trabajo: %s\n",
            std::filesystem::current_path().string().c_str()
        );

        if (!vfs->MountDirectory("../assets"))
        {
            std::printf(
                "ERROR: no se pudo montar ../assets\n"
            );
        }
        else
        {
            std::printf(
                "Directorio ../assets montado correctamente\n"
            );
        }

        if (!vfs->MountArchive("../game.bfa"))
        {
            std::printf(
                "AVISO: no se pudo montar ../game.bfa\n"
            );
        }
        else
        {
            std::printf(
                "Archivo ../game.bfa montado correctamente\n"
            );
        }

        std::printf(
            "Montajes activos: %d\n",
            vfs->GetMountCount()
        );

        const char* scenePath = "levels/level01.json";

        if (!vfs->FileExists(scenePath))
        {
            std::printf(
                "ERROR: el VFS no encuentra %s\n",
                scenePath
            );

            return;
        }

        if (!sceneLoader::LoadScene(
            scenePath,
            *scn,
            *vfs))
        {
            std::printf(
                "ERROR: no se pudo cargar la escena\n"
            );

            return;
        }

        std::printf(
            "Escena cargada. Objetos: %zu\n",
            scn->objects.size()
        );
    }

    void Update(double deltaTime)
    {
        if (g_camera == nullptr)
            return;

        g_Time += deltaTime;

        // --------------------------------------------------------
        // ROTACIÓN DE CÁMARA CON EL RATÓN
        // Input::Update() debe ejecutarse antes de este método.
        // --------------------------------------------------------

        if (Input::IsMouseCaptured())
        {
            const float deltaX =
                static_cast<float>(Input::GetMouseDeltaX());

            const float deltaY =
                static_cast<float>(Input::GetMouseDeltaY());

            if (deltaX != 0.0f || deltaY != 0.0f)
            {
                g_camera->RotateCamera(deltaX, deltaY);
            }
        }


        static int debugCounter = 0;

        if (++debugCounter >= 30)
        {
            debugCounter = 0;

            std::printf(
                "Captura: %d | X: %d | Y: %d\n",
                Input::IsMouseCaptured() ? 1 : 0,
                Input::GetMouseDeltaX(),
                Input::GetMouseDeltaY()
            );
        }

        // --------------------------------------------------------
        // MOVIMIENTO DE CÁMARA CON WASD
        // --------------------------------------------------------

        const float movement =
            CAMERA_SPEED * static_cast<float>(deltaTime);

        bfp::Vector3D direction(
            0.0f, 0.0f, 0.0f
        );

        bfp::Vector3D forward =
            g_camera->GetLookDirection() -
            g_camera->GetPosition();

        // Mantener el movimiento en el plano horizontal.
        forward.y = 0.0f;

        if (forward.Magnitude() > 0.00001f)
            forward.Normalize();

        bfp::Vector3D right =
            g_camera->GetRightDirection();

        right.y = 0.0f;

        if (right.Magnitude() > 0.00001f)
            right.Normalize();

        if (Input::IsKeyDown('W'))
            direction += forward;

        if (Input::IsKeyDown('S'))
            direction -= forward;

        if (Input::IsKeyDown('D'))
            direction += right;

        if (Input::IsKeyDown('A'))
            direction -= right;

        if (direction.Magnitude() > 0.00001f)
        {
            direction.Normalize();

            g_camera->MoveCamera(
                direction,
                movement
            );
        }

        // --------------------------------------------------------
        // ANIMACIÓN DE CUBOS
        // --------------------------------------------------------

        if (scn == nullptr)
            return;

        for (auto& obj : scn->objects)
        {
            if (obj.type != SceneObjectType::Cube)
                continue;

            obj.transform.rotation.y +=
                90.0f * static_cast<float>(deltaTime);

            obj.transform.position.x =
                std::sin(static_cast<float>(g_Time)) * 2.0f;

            obj.transform.scale.x =
                1.0f +
                0.25f * std::sin(
                    static_cast<float>(g_Time) * 2.0f
                );

            obj.transform.scale.y =
                1.0f +
                0.25f * std::cos(
                    static_cast<float>(g_Time) * 2.0f
                );

            obj.transform.UpdateMatrix();
        }
    }


    void Game::Render()
    {
        Graphics::Clear(0.04f, 0.04f, 0.06f, 1.0f);
        Graphics::DrawTriangle();
    }


    void Shutdown()
    {
        delete g_camera;
        g_camera = nullptr;

        delete scn;
        scn = nullptr;

        delete vfs;
        vfs = nullptr;

        g_Time = 0.0;
    }
}