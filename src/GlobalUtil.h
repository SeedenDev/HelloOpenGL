#pragma once

#include <filesystem>
#include <iostream>
#include <fstream>
#include <glm/mat4x4.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

namespace Geometry //TODO: better name
{
    struct Transform2D
    {
        glm::vec2 position = glm::vec2(0.0f);
        glm::vec3 rotation = glm::vec3(0.0f);
        glm::vec2 scale = glm::vec2(1.0f);
    };

    struct Transform3D
    {
        glm::vec3 position = glm::vec3(0.0f);
        glm::vec3 rotation = glm::vec3(0.0f);
        glm::vec3 scale = glm::vec3(1.0f);
    };
};

namespace MathUtil
{
    extern glm::mat4 ComputeModelMatrix(const Geometry::Transform3D& transform);
}

namespace Curl
{
    extern std::string GetRemoteData(const std::string& url);
}

namespace FileUtil {

	inline const std::filesystem::path g_WorkingDir = std::filesystem::current_path();

    inline std::string LoadFileContent(const std::filesystem::path& filePath){
        // C++ way of reading file, on the basis of how to do it with the C API (could be a little bit quicker)
        //TODO: refactor with this UTF8 way of opening/accessing files everywhere in the project (and like i should just ALWAYS use it when i'm handling files)
        const std::u8string absolutePath = std::filesystem::absolute(filePath).u8string();
        std::cout << "Loading file: " << std::string(absolutePath.begin(), absolutePath.end()) << std::endl;

        std::ifstream stream(filePath, std::ios::binary);
        if (!stream) throw std::runtime_error("Failed to open file.");

        stream.seekg(0, std::ios::end);
        std::streampos size = stream.tellg();
        if (size < 0) throw std::runtime_error("File size is invalid: " + std::to_string(size));

        std::string contents;
        contents.resize(size);
        stream.seekg(0, std::ios::beg);
        stream.read(&contents[0], size);
        if (!stream) throw std::runtime_error("Failed to read file.");

        stream.close();
        return contents;
    }
    inline std::string LoadFileContent(const std::string& filePath) {
    	return LoadFileContent(std::u8string(filePath.begin(), filePath.end()));
    }
}