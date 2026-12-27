#pragma once

#include <stdbool.h>
#include <GL/glcorearb.h>

extern PFNGLENABLEPROC                      glEnable;
extern PFNGLDISABLEPROC                     glDisable;
extern PFNGLBLENDFUNCPROC                   glBlendFunc;
extern PFNGLVIEWPORTPROC                    glViewport;
extern PFNGLCLEARCOLORPROC                  glClearColor;
extern PFNGLCLEARPROC                       glClear;
extern PFNGLDRAWARRAYSPROC                  glDrawArrays;
extern PFNGLCREATEBUFFERSPROC               glCreateBuffers;
extern PFNGLNAMEDBUFFERSTORAGEPROC          glNamedBufferStorage;
extern PFNGLBINDVERTEXARRAYPROC             glBindVertexArray;
extern PFNGLCREATEVERTEXARRAYSPROC          glCreateVertexArrays;
extern PFNGLVERTEXARRAYATTRIBBINDINGPROC    glVertexArrayAttribBinding;
extern PFNGLVERTEXARRAYVERTEXBUFFERPROC     glVertexArrayVertexBuffer;
extern PFNGLVERTEXARRAYATTRIBFORMATPROC     glVertexArrayAttribFormat;
extern PFNGLENABLEVERTEXARRAYATTRIBPROC     glEnableVertexArrayAttrib;
extern PFNGLCREATESHADERPROGRAMVPROC        glCreateShaderProgramv;
extern PFNGLGETPROGRAMIVPROC                glGetProgramiv;
extern PFNGLGETPROGRAMINFOLOGPROC           glGetProgramInfoLog;
extern PFNGLGENPROGRAMPIPELINESPROC         glGenProgramPipelines;
extern PFNGLUSEPROGRAMSTAGESPROC            glUseProgramStages;
extern PFNGLBINDPROGRAMPIPELINEPROC         glBindProgramPipeline;
extern PFNGLPROGRAMUNIFORMMATRIX2FVPROC     glProgramUniformMatrix2fv;
extern PFNGLGENTEXTURESPROC                 glGenTextures;
extern PFNGLBINDTEXTUREPROC                 glBindTexture;
extern PFNGLBINDTEXTUREUNITPROC             glBindTextureUnit;
extern PFNGLCREATETEXTURESPROC              glCreateTextures;
extern PFNGLDELETETEXTURESPROC              glDeleteTextures;
extern PFNGLTEXTUREPARAMETERIPROC           glTextureParameteri;
extern PFNGLTEXPARAMETERIPROC               glTexParameteri;
extern PFNGLTEXIMAGE2DPROC                  glTexImage2D;
extern PFNGLTEXTURESTORAGE2DPROC            glTextureStorage2D;
extern PFNGLTEXTURESUBIMAGE2DPROC           glTextureSubImage2D;
extern PFNGLDEBUGMESSAGECALLBACKPROC        glDebugMessageCallback;

void platform_init();
void platform_process_events();
bool platform_should_run();
void platform_paint();
void platform_free();