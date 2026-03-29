#include "shader.h"
#include "glm/gtc/type_ptr.hpp"

Shader::Shader(const char* vertexPath, const char* fragmentPath){
    std::string vertexCode;
    std::string fragmentCode;
    std::ifstream vShaderFile;
    std::ifstream fShaderFile;

    vShaderFile.exceptions (std::ifstream::failbit | std::ifstream::badbit);
    fShaderFile.exceptions (std::ifstream::failbit | std::ifstream::badbit);

    try{
        std::cout << "[INFO] Loading vertex shader: " << vertexPath << std::endl;
        std::cout << "[INFO] Loading fragment shader: " << fragmentPath << std::endl;
        vShaderFile.open(vertexPath);
        fShaderFile.open(fragmentPath);

        std::stringstream vShaderStream, fShaderStream;

        vShaderStream << vShaderFile.rdbuf();
        fShaderStream << fShaderFile.rdbuf();

        vShaderFile.close();
        fShaderFile.close();

        vertexCode = vShaderStream.str();
        fragmentCode = fShaderStream.str();
        std::cout << "[INFO] Vertex shader length: " << vertexCode.size() << std::endl;
        std::cout << "[INFO] Fragment shader length: " << fragmentCode.size() << std::endl;
    }
    catch(std::ifstream::failure e){
        std::cout << "ERROR::SHADER::FILE NOT READ SUCCESSFULLY" << e.what() << std::endl;
    }

    const char* vShaderCode = vertexCode.c_str();
    const char* fShaderCode = fragmentCode.c_str();

    // Compile Shaders

    unsigned int vertexShader, fragmentShader;
    int success;
    char infoLog[512];

    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vShaderCode, NULL);
    glCompileShader(vertexShader);

    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    
    if (!success){
        glGetShaderInfoLog(vertexShader, sizeof(infoLog), NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED" << infoLog << std::endl;
    }

    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fShaderCode, NULL);
    glCompileShader(fragmentShader);

    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);

    if (!success){
        glGetShaderInfoLog(fragmentShader, sizeof(infoLog), NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED" << infoLog << std::endl;
    }

    ID = glCreateProgram();

    glAttachShader(ID, vertexShader);
    glAttachShader(ID, fragmentShader);
    glLinkProgram(ID);

    glGetProgramiv(ID, GL_LINK_STATUS, &success);
    if (!success){
        glGetProgramInfoLog(ID, sizeof(infoLog), NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

}

void Shader::use(){
    glUseProgram(ID);
}

void Shader::setBool(const std::string& name, const bool value) const{
    GLint location = glGetUniformLocation(ID, name.c_str());
    if (location == -1){
        std::cerr << "Uniform name: " << name << " does not exist" << std::endl;
        exit(1);
    }
    glUniform1i(location, (int)value);
}

void Shader::setInt(const std::string& name, const int value) const{
    GLint location = glGetUniformLocation(ID, name.c_str());
    if (location == -1){
        std::cerr << "Uniform name: " << name << " does not exist" << std::endl;
        exit(1);
    }
    glUniform1i(location, (int)value);
}

void Shader::setFloat(const std::string& name, const float value) const{
    GLint location = glGetUniformLocation(ID, name.c_str());
    if (location == -1){
        std::cerr << "Uniform name: " << name << " does not exist" << std::endl;
        exit(1);
    }
    glUniform1f(location, (float)value);
}

void Shader::setVec4(const std::string& name, const float redValue, const float greenValue, const float blueValue, const float alpha) const{
    GLint location = glGetUniformLocation(ID, name.c_str());
    if (location == -1){
        std::cerr << "Uniform name: " << name << " does not exist" << std::endl;
        exit(1);
    }
    glUniform4f(location, redValue, greenValue, blueValue, alpha); 
}

void Shader::setUniformMat4(const std::string& name, const glm::mat4& matrix) const{
    GLint location = glGetUniformLocation(ID, name.c_str());
    if (location == -1){
        std::cerr << "Uniform name: " << name << " does not exist" << std::endl;
        exit(1);
    }
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}
