#ifndef GL_DEBUG_H_
#define GL_DEBUG_H_

#include <assert.h>
#include <stdint.h>

uint32_t _GlCheckError(const char* File, int Line);
int _GlShaderCheckError(uint32_t Shader, uint32_t Pname, const char* File, int Line);
int _GlProgramCheckError(uint32_t Program, uint32_t Pname, const char* File, int Line);

#define glCheckError() assert(_GlCheckError(__FILE__, __LINE__) == 0)
#define glShaderCheckError(shader, type) assert(_GlShaderCheckError(shader, type, __FILE__, __LINE__) == 0)
#define glProgramCheckError(program, type) assert(_GlProgramCheckError(program, type, __FILE__, __LINE__) == 0)

#endif