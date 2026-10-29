#include "../include/sceneLoader.h"

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace sceneLoader
{
    namespace
    {
        bool ParseString(
            const std::string& json,
            const char* key,
            std::string& value)
        {
            const std::string search =
                "\"" + std::string(key) + "\"";

            size_t pos = json.find(search);

            if (pos == std::string::npos)
                return false;

            pos = json.find(':', pos);

            if (pos == std::string::npos)
                return false;

            pos++;

            while (pos < json.size() &&
                (json[pos] == ' ' ||
                    json[pos] == '\t' ||
                    json[pos] == '\n' ||
                    json[pos] == '\r'))
            {
                pos++;
            }

            if (pos >= json.size() || json[pos] != '"')
                return false;

            pos++;

            const size_t end = json.find('"', pos);

            if (end == std::string::npos)
                return false;

            value = json.substr(pos, end - pos);

            return true;
        }

        bool ParseVector3(
            const std::string& json,
            const char* key,
            bfp::Vector3D& value)
        {
            const std::string search =
                "\"" + std::string(key) + "\"";

            size_t pos = json.find(search);

            if (pos == std::string::npos)
                return false;

            pos = json.find('[', pos);

            if (pos == std::string::npos)
                return false;

            float x = 0.0f;
            float y = 0.0f;
            float z = 0.0f;

            const int result = sscanf_s(
                json.c_str() + pos,
                "[%f, %f, %f]",
                &x,
                &y,
                &z
            );

            if (result != 3)
                return false;

            value.x = x;
            value.y = y;
            value.z = z;

            return true;
        }

        bool ParseFloat(
            const std::string& json,
            const char* key,
            float& value)
        {
            const std::string search =
                "\"" + std::string(key) + "\"";

            size_t pos = json.find(search);

            if (pos == std::string::npos)
                return false;

            pos = json.find(':', pos);

            if (pos == std::string::npos)
                return false;

            pos++;

            return sscanf_s(
                json.c_str() + pos,
                "%f",
                &value
            ) == 1;
        }

        bool ParseColor(
            const std::string& json,
            SceneColor& color)
        {
            size_t pos = json.find("\"color\"");

            if (pos == std::string::npos)
                return false;

            pos = json.find('[', pos);

            if (pos == std::string::npos)
                return false;

            int r = 255;
            int g = 255;
            int b = 255;

            const int result = sscanf_s(
                json.c_str() + pos,
                "[%d, %d, %d]",
                &r,
                &g,
                &b
            );

            if (result != 3)
                return false;

            // Limitar cada componente al intervalo RGB [0, 255].
            if (r < 0) r = 0;
            if (r > 255) r = 255;

            if (g < 0) g = 0;
            if (g > 255) g = 255;

            if (b < 0) b = 0;
            if (b > 255) b = 255;

            color.r = static_cast<unsigned char>(r);
            color.g = static_cast<unsigned char>(g);
            color.b = static_cast<unsigned char>(b);

            return true;
        }

        SceneObjectType ParseObjectType(
            const std::string& type)
        {
            if (type == "line")
                return SceneObjectType::Line;

            if (type == "rectangle")
                return SceneObjectType::Rectangle;

            if (type == "circle")
                return SceneObjectType::Circle;

            if (type == "cube")
                return SceneObjectType::Cube;

            return SceneObjectType::Line;
        }
    }

    bool LoadScene(
        const char* filename,
        Scene& scene,
        bfp::VirtualFileSystem& vfs)
    {
        if (filename == nullptr)
            return false;

        // Leer el archivo mediante el VFS.
        std::vector<char> data;

        if (!vfs.ReadFile(filename, data))
        {
            std::printf(
                "ERROR: No se pudo abrir: %s\n",
                filename
            );

            return false;
        }

        std::printf(
            "Archivo cargado: %zu bytes\n",
            data.size()
        );

        const std::string json(data.begin(), data.end());

        std::printf(
            "JSON abierto correctamente: %s\n",
            filename
        );

        std::printf(
            "JSON size: %zu\n",
            json.size()
        );

        // Buscar el array de objetos.
        const size_t objectsPos = json.find("\"objects\"");

        if (objectsPos == std::string::npos)
        {
            std::printf(
                "ERROR: No existe el array 'objects'\n"
            );

            return false;
        }

        const size_t arrayStart = json.find('[', objectsPos);

        if (arrayStart == std::string::npos)
        {
            std::printf(
                "ERROR: No se encontro '[' de objects\n"
            );

            return false;
        }

        scene.objects.clear();

        size_t searchPos = arrayStart;

        while (true)
        {
            const size_t objectStart =
                json.find('{', searchPos);

            if (objectStart == std::string::npos)
                break;

            const size_t objectEnd =
                json.find('}', objectStart);

            if (objectEnd == std::string::npos)
            {
                std::printf(
                    "ERROR: objeto sin '}'\n"
                );

                return false;
            }

            const std::string objectJson = json.substr(
                objectStart,
                objectEnd - objectStart + 1
            );

            SceneObject object;

            // Nombre.
            if (!ParseString(
                objectJson,
                "name",
                object.name))
            {
                object.name = "Unnamed";
            }

            // Tipo.
            std::string type;

            if (!ParseString(
                objectJson,
                "type",
                type))
            {
                std::printf(
                    "WARNING: objeto '%s' sin type\n",
                    object.name.c_str()
                );

                searchPos = objectEnd + 1;
                continue;
            }

            object.type = ParseObjectType(type);

            // Transformación.
            bfp::Vector3D position(
                0.0f, 0.0f, 0.0f
            );

            bfp::Vector3D rotation(
                0.0f, 0.0f, 0.0f
            );

            bfp::Vector3D scale(
                1.0f, 1.0f, 1.0f
            );

            ParseVector3(objectJson, "position", position);
            ParseVector3(objectJson, "rotation", rotation);
            ParseVector3(objectJson, "scale", scale);

            object.transform.position = position;
            object.transform.rotation = rotation;
            object.transform.scale = scale;

            // Geometría.
            object.width = 0.0f;
            object.height = 0.0f;
            object.radius = 0.0f;

            ParseFloat(objectJson, "width", object.width);
            ParseFloat(objectJson, "height", object.height);
            ParseFloat(objectJson, "radius", object.radius);

            // Color RGB. Si falta, se conserva el blanco.
            ParseColor(objectJson, object.color);

            // Construir la matriz de transformación.
            object.transform.UpdateMatrix();

            scene.objects.push_back(object);

            std::printf(
                "Loaded object: %s | type=%s | RGB=(%u,%u,%u)\n",
                object.name.c_str(),
                type.c_str(),
                static_cast<unsigned int>(object.color.r),
                static_cast<unsigned int>(object.color.g),
                static_cast<unsigned int>(object.color.b)
            );

            searchPos = objectEnd + 1;
        }

        std::printf(
            "Scene objects: %zu\n",
            scene.objects.size()
        );

        return true;
    }
}