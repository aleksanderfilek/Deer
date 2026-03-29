#include "gldebug.h"

#include "glew.h"
//#include "logger/system/logsystem.h"

#include <stdio.h>

uint32_t _GlCheckError(const char* File, int Line)
{
    uint32_t errorCode = 0;
    while ((errorCode = glGetError()) != GL_NO_ERROR)
    {
        static const char* errors[] = {
            "INVALID_ENUM", 
            "INVALID_VALUE", 
            "INVALID_OPERATION",
            "STACK_OVERFLOW",
            "STACK_UNDERFLOW",
            "OUT_OF_MEMORY",
            "INVALID_FRAMEBUFFER_OPERATION"
        };

        const int errorId = errorCode - GL_INVALID_ENUM;
        char errorMsg[4096];
        sprintf(errorMsg, "[OPENGL ERROR] %s | %s (%d)\n", errors[errorId], File, Line);
        //Log(errorMsg);
    }
    return errorCode;
}

int _GlShaderCheckError(uint32_t Shader, uint32_t Pname, const char* File, int Line)
{
    int errorCode = 0;
    glGetShaderiv(Shader, Pname, &errorCode);
    if (!errorCode)
    {
        char infoLog[512];
        glGetShaderInfoLog(Shader, 512, NULL, infoLog);

        static const char* errors[] = {
            "Vertex Shader", 
            "Geometry Shader", 
            "Fragment Shader"
        };

        int shaderType;
        glGetShaderiv(Shader, GL_SHADER_TYPE, &shaderType);

        int errorId = 0;
        switch (shaderType)
        {
        case GL_VERTEX_SHADER:
            errorId = 0;
            break;
        case GL_GEOMETRY_SHADER:
            errorId = 1;
            break;
        case GL_FRAGMENT_SHADER:
            errorId = 2;
            break;
        }

        static const char* statusMsg[] = {
            "Delete Status Failed",
            "Compile Status Failed"
        };

        int statusMsgId = 0;
        switch (Pname)
        {
        case  GL_DELETE_STATUS:
            statusMsgId = 0;
            break;
        case  GL_COMPILE_STATUS:
            statusMsgId = 1;
            break;
        }

        char errorMsg[4096];
        sprintf(errorMsg, "[OPENGL ERROR] %s : %s - %s| %s (%d)\n", errors[errorId], statusMsg[statusMsgId], infoLog , File, Line);
        //Log(errorMsg);
        return 1;
    }

    return 0;
}

int _GlProgramCheckError(uint32_t Program, uint32_t Pname, const char* File, int Line)
{
    int errorCode = 0;
    glGetProgramiv(Program, Pname, &errorCode);
    if (errorCode == GL_FALSE)
    {
        static const char* errors[] = {
            "Delete Status Failed", 
            "Attach Status Failed", 
            "Link Status Failed"
        };

        int errorId = 0; 
        switch (Pname)
        {
        case GL_DELETE_STATUS:
            errorId = 0;
            break;
        case GL_ATTACHED_SHADERS:
            errorId = 1;
            break;
        case GL_LINK_STATUS:
            errorId = 2;
            break;
        }

        char infoLog[512];
        glGetProgramInfoLog(Program, 512, NULL, infoLog);

        char errorMsg[4096];
        sprintf(errorMsg, "[OPENGL ERROR] %s : %s | %s (%d)\n", errors[errorId], infoLog, File, Line);
        //Log(errorMsg);
        return 1;
    }

    return 0;
}