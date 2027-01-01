/*
 * Notes
 * 
 */

/********************/
/*     includes     */
/********************/

#pragma GCC diagnostic ignored "-Wunused-parameter"


#include "platform/platform.h"

#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <math.h>

#include <xcb/xcb.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>

/********************/
/*      defines     */
/********************/

/********************/
/* static variables */
/********************/

static GLuint next_id   = 1;
static bool run         = true;

/********************/
/* static functions */
/********************/

static void gen_ids(GLsizei n, GLuint *ids)
{
    for (GLsizei i = 0; i < n; i++)
    {
        ids[i] = next_id++;
    }
}

/* State */
static void APIENTRY mock_glEnable(GLenum cap)
{

}


static void APIENTRY mock_glDisable(GLenum cap)
{

}


static void APIENTRY mock_glBlendFunc(GLenum sfactor, GLenum dfactor)
{

}


static void APIENTRY mock_glViewport(GLint x, GLint y, GLsizei width, GLsizei height)
{

}


static void APIENTRY mock_glClearColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a)
{

}


static void APIENTRY mock_glClear(GLbitfield mask)
{

}


static void APIENTRY mock_glDrawArrays(GLenum mode, GLint first, GLsizei count)
{

}


/* Buffers, vertex arrays */
static void APIENTRY mock_glCreateBuffers(GLsizei n, GLuint *buffers)
{
    gen_ids(n, buffers);
}


static void APIENTRY mock_glNamedBufferStorage(GLuint buffer, GLsizeiptr size, const void *data, GLbitfield flags)
{

}

static void APIENTRY mock_glBindVertexArray(GLuint array)
{

}


static void APIENTRY mock_glCreateVertexArrays(GLsizei n, GLuint *arrays)
{
    gen_ids(n, arrays);
}


static void APIENTRY mock_glVertexArrayAttribBinding(GLuint vaobj, GLuint attribindex, GLuint bindingindex)
{

}

static void APIENTRY mock_glVertexArrayVertexBuffer(GLuint vaobj, GLuint bindingindex, GLuint buffer, GLintptr offset, GLsizei stride)
{

}

static void APIENTRY mock_glVertexArrayAttribFormat(GLuint vaobj, GLuint attribindex, GLint size, GLenum type, GLboolean normalized, GLuint relativeoffset)
{

}


static void APIENTRY mock_glEnableVertexArrayAttrib(GLuint vaobj, GLuint index)
{

}


/* Shaders */
static GLuint APIENTRY mock_glCreateShaderProgramv(GLenum type, GLsizei count, const GLchar *const *strings)
{
    return next_id++;
}


static void APIENTRY mock_glGetProgramiv(GLuint program, GLenum pname, GLint *params)
{
    *params = (pname == GL_LINK_STATUS) ? GL_TRUE : 0;
}


static void APIENTRY mock_glGetProgramInfoLog(GLuint program, GLsizei bufSize, GLsizei *length, GLchar *infoLog)
{
    if (length)
    {
        *length = 0;
    }

    if (bufSize > 0)
    {
        infoLog[0] = '\0';
    }
}

static void APIENTRY mock_glGenProgramPipelines(GLsizei n, GLuint *pipelines)
{
    gen_ids(n, pipelines);
}


static void APIENTRY mock_glUseProgramStages(GLuint pipeline, GLbitfield stages, GLuint program)
{

}


static void APIENTRY mock_glBindProgramPipeline(GLuint pipeline)
{

}


static void APIENTRY mock_glProgramUniformMatrix2fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
{

}


/* Textures */
static void APIENTRY mock_glGenTextures(GLsizei n, GLuint *textures)
{
    gen_ids(n, textures);
}


static void APIENTRY mock_glBindTexture(GLenum target, GLuint texture)
{

}


static void APIENTRY mock_glBindTextureUnit(GLuint unit, GLuint texture)
{

}


static void APIENTRY mock_glCreateTextures(GLenum target, GLsizei n, GLuint *textures)
{
    gen_ids(n, textures);
}


static void APIENTRY mock_glDeleteTextures(GLsizei n, const GLuint *textures)
{

}


static void APIENTRY mock_glTexParameteri(GLenum target, GLenum pname, GLint param)
{

}


static void APIENTRY mock_glTexImage2D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void *pixels)
{

}


static void APIENTRY mock_glTextureParameteri(GLuint texture, GLenum pname, GLint param)
{

}


static void APIENTRY mock_glTextureStorage2D(GLuint texture, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height)
{

}


static void APIENTRY mock_glTextureSubImage2D(GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void *pixels)
{

}


/* Debug */
static void APIENTRY mock_glDebugMessageCallback(GLDEBUGPROC callback, const void *userParam)
{

}


/* Pointer definitions */
PFNGLENABLEPROC                   glEnable                   = mock_glEnable;
PFNGLDISABLEPROC                  glDisable                  = mock_glDisable;
PFNGLBLENDFUNCPROC                glBlendFunc                = mock_glBlendFunc;
PFNGLVIEWPORTPROC                 glViewport                 = mock_glViewport;
PFNGLCLEARCOLORPROC               glClearColor               = mock_glClearColor;
PFNGLCLEARPROC                    glClear                    = mock_glClear;
PFNGLDRAWARRAYSPROC               glDrawArrays               = mock_glDrawArrays;
PFNGLCREATEBUFFERSPROC            glCreateBuffers            = mock_glCreateBuffers;
PFNGLNAMEDBUFFERSTORAGEPROC       glNamedBufferStorage       = mock_glNamedBufferStorage;
PFNGLBINDVERTEXARRAYPROC          glBindVertexArray          = mock_glBindVertexArray;
PFNGLCREATEVERTEXARRAYSPROC       glCreateVertexArrays       = mock_glCreateVertexArrays;
PFNGLVERTEXARRAYATTRIBBINDINGPROC glVertexArrayAttribBinding = mock_glVertexArrayAttribBinding;
PFNGLVERTEXARRAYVERTEXBUFFERPROC  glVertexArrayVertexBuffer  = mock_glVertexArrayVertexBuffer;
PFNGLVERTEXARRAYATTRIBFORMATPROC  glVertexArrayAttribFormat  = mock_glVertexArrayAttribFormat;
PFNGLENABLEVERTEXARRAYATTRIBPROC  glEnableVertexArrayAttrib  = mock_glEnableVertexArrayAttrib;
PFNGLCREATESHADERPROGRAMVPROC     glCreateShaderProgramv     = mock_glCreateShaderProgramv;
PFNGLGETPROGRAMIVPROC             glGetProgramiv             = mock_glGetProgramiv;
PFNGLGETPROGRAMINFOLOGPROC        glGetProgramInfoLog        = mock_glGetProgramInfoLog;
PFNGLGENPROGRAMPIPELINESPROC      glGenProgramPipelines      = mock_glGenProgramPipelines;
PFNGLUSEPROGRAMSTAGESPROC         glUseProgramStages         = mock_glUseProgramStages;
PFNGLBINDPROGRAMPIPELINEPROC      glBindProgramPipeline      = mock_glBindProgramPipeline;
PFNGLPROGRAMUNIFORMMATRIX2FVPROC  glProgramUniformMatrix2fv  = mock_glProgramUniformMatrix2fv;
PFNGLGENTEXTURESPROC              glGenTextures              = mock_glGenTextures;
PFNGLBINDTEXTUREPROC              glBindTexture              = mock_glBindTexture;
PFNGLBINDTEXTUREUNITPROC          glBindTextureUnit          = mock_glBindTextureUnit;
PFNGLCREATETEXTURESPROC           glCreateTextures           = mock_glCreateTextures;
PFNGLDELETETEXTURESPROC           glDeleteTextures           = mock_glDeleteTextures;
PFNGLTEXPARAMETERIPROC            glTexParameteri            = mock_glTexParameteri;
PFNGLTEXIMAGE2DPROC               glTexImage2D               = mock_glTexImage2D;
PFNGLTEXTUREPARAMETERIPROC        glTextureParameteri        = mock_glTextureParameteri;
PFNGLTEXTURESTORAGE2DPROC         glTextureStorage2D         = mock_glTextureStorage2D;
PFNGLTEXTURESUBIMAGE2DPROC        glTextureSubImage2D        = mock_glTextureSubImage2D;
PFNGLDEBUGMESSAGECALLBACKPROC     glDebugMessageCallback     = mock_glDebugMessageCallback;

/********************/
/* public functions */
/********************/


void platform_init()
{
    run = true;
}


void platform_process_events()
{

}


bool platform_should_run()
{
    return run;
}


void platform_paint()
{

}


void platform_free()
{

}
