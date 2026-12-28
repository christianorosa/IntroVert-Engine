#include "engine/maths/include/Vector3D.h"
#include "engine/data/include/sceneLoader.h"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>

int main()
{
    const IntroVert::Vector3D vector(3.0f, 4.0f, 0.0f);
    if (std::abs(vector.Magnitude() - 5.0f) > 0.0001f)
        return 1;

    const auto fixture = std::filesystem::current_path() / "introvert_smoke_fixture";
    std::filesystem::create_directories(fixture);
    {
        std::ofstream sceneFile(fixture / "scene.json");
        sceneFile << R"({"objects":[{"name":"Smoke test","type":"cube","position":[1,2,3],"color":[12,34,56]}]})";
        if (!sceneFile)
            return 2;
    }
    IntroVert::VirtualFileSystem vfs;
    Scene scene;
    const bool mounted = vfs.MountDirectory(fixture.string().c_str());
    const bool loaded = mounted && sceneLoader::LoadScene("scene.json", scene, vfs);
    const bool correct = loaded && scene.objects.size() == 1
        && scene.objects[0].name == "Smoke test"
        && scene.objects[0].type == SceneObjectType::Cube
        && scene.objects[0].transform.position.x == 1.0f
        && scene.objects[0].color.g == 34;
    vfs.UnmountAll();
    std::filesystem::remove(fixture / "scene.json");
    std::filesystem::remove(fixture);
    if (!correct)
        return 3;
    std::cout << "Portable maths and scene/VFS smoke test passed.\n";
    return 0;
}
