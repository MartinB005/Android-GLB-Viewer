//
// Created by martin-belej on 2/10/26.
//

#ifndef OPENGL_NATIVE_SHADERS_H
#define OPENGL_NATIVE_SHADERS_H

#include <iostream>
#include <vector>


GLuint compileShader(GLenum shaderType, const std::string& source) {
    GLuint shaderID = glCreateShader(shaderType);
    const char* sourcePtr = source.c_str();
    glShaderSource(shaderID, 1, &sourcePtr, nullptr);
    glCompileShader(shaderID);

    GLint result = GL_FALSE;
    int infoLogLength;
    glGetShaderiv(shaderID, GL_COMPILE_STATUS, &result);
    glGetShaderiv(shaderID, GL_INFO_LOG_LENGTH, &infoLogLength);

    if (infoLogLength > 0) {
        std::vector<char> errorMessage(infoLogLength + 1);
        glGetShaderInfoLog(shaderID, infoLogLength, nullptr, &errorMessage[0]);
        LOGI("Shader compile log:\n%s\n", &errorMessage[0]);
    }

    if (result == GL_FALSE) {
        LOGI("Shader compilation failed!\n");
        glDeleteShader(shaderID);
        return 0;
    }

    return shaderID;
}

GLuint linkProgram(GLuint vertexShaderID, GLuint fragmentShaderID) {
    GLuint programID = glCreateProgram();
    glAttachShader(programID, vertexShaderID);
    glAttachShader(programID, fragmentShaderID);
    glLinkProgram(programID);

    // Check link status
    GLint result = GL_FALSE;
    int infoLogLength;
    glGetProgramiv(programID, GL_LINK_STATUS, &result);
    glGetProgramiv(programID, GL_INFO_LOG_LENGTH, &infoLogLength);

    if (infoLogLength > 0) {
        std::vector<char> programErrorMessage(infoLogLength + 1);
        glGetProgramInfoLog(programID, infoLogLength, nullptr, &programErrorMessage[0]);
        LOGI("Program link log:\n%s\n", &programErrorMessage[0]);
    }

    if (result == GL_FALSE) {
        LOGI("Program linking failed!\n");
        glDeleteProgram(programID);
        return 0;
    }

    glDetachShader(programID, vertexShaderID);
    glDetachShader(programID, fragmentShaderID);
    glDeleteShader(vertexShaderID);
    glDeleteShader(fragmentShaderID);

    return programID;
}

GLuint loadShaders(const std::string& vertexShader, const std::string& fragmentShader) {
    GLuint vs = compileShader(GL_VERTEX_SHADER, vertexShader);
    if (!vs) return 0;

    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragmentShader);
    if (!fs) return 0;

    return linkProgram(vs, fs);
}


#endif //OPENGL_NATIVE_SHADERS_H
