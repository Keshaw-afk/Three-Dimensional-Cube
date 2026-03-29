#pragma once

#include <glad/glad.h>

#include <string>
#include <glm/glm.hpp>
#include <fstream>
#include <sstream>
#include <iostream>

class Shader {
    public:

    unsigned int ID;

    Shader(const char* vertexPath, const char* fragmentPath);

    void use();

    void setBool(const std::string& name, const bool value) const;
    void setInt(const std::string& name, const int value) const;
    void setFloat(const std::string& name, const float value) const;
    void setVec4(const std::string& name, const float redValue, const float greenValue, const float blueValue, const float alpha) const;
    void setUniformMat4(const std::string& name, const glm::mat4& matrix) const;
};
