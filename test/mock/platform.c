/*
 * Notes
 * 
 */

/********************/
/*     includes     */
/********************/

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

PFNGLENABLEPROC                     glEnable;
PFNGLDISABLEPROC                    glDisable;
PFNGLBLENDFUNCPROC                  glBlendFunc;
PFNGLVIEWPORTPROC                   glViewport;
PFNGLCLEARCOLORPROC                 glClearColor;
PFNGLCLEARPROC                      glClear;
PFNGLDRAWARRAYSPROC                 glDrawArrays;
PFNGLCREATEBUFFERSPROC              glCreateBuffers;
PFNGLNAMEDBUFFERSTORAGEPROC         glNamedBufferStorage;
PFNGLBINDVERTEXARRAYPROC            glBindVertexArray;
PFNGLCREATEVERTEXARRAYSPROC         glCreateVertexArrays;
PFNGLVERTEXARRAYATTRIBBINDINGPROC   glVertexArrayAttribBinding;
PFNGLVERTEXARRAYVERTEXBUFFERPROC    glVertexArrayVertexBuffer;
PFNGLVERTEXARRAYATTRIBFORMATPROC    glVertexArrayAttribFormat;
PFNGLENABLEVERTEXARRAYATTRIBPROC    glEnableVertexArrayAttrib;
PFNGLCREATESHADERPROGRAMVPROC       glCreateShaderProgramv;
PFNGLGETPROGRAMIVPROC               glGetProgramiv;
PFNGLGETPROGRAMINFOLOGPROC          glGetProgramInfoLog;
PFNGLGENPROGRAMPIPELINESPROC        glGenProgramPipelines;
PFNGLUSEPROGRAMSTAGESPROC           glUseProgramStages;
PFNGLBINDPROGRAMPIPELINEPROC        glBindProgramPipeline;
PFNGLPROGRAMUNIFORMMATRIX2FVPROC    glProgramUniformMatrix2fv;
PFNGLGENTEXTURESPROC                glGenTextures;
PFNGLBINDTEXTUREPROC                glBindTexture;
PFNGLBINDTEXTUREUNITPROC            glBindTextureUnit;
PFNGLCREATETEXTURESPROC             glCreateTextures;
PFNGLDELETETEXTURESPROC             glDeleteTextures;
PFNGLTEXPARAMETERIPROC              glTexParameteri;
PFNGLTEXIMAGE2DPROC                 glTexImage2D;
PFNGLTEXTUREPARAMETERIPROC          glTextureParameteri;
PFNGLTEXTURESTORAGE2DPROC           glTextureStorage2D;
PFNGLTEXTURESUBIMAGE2DPROC          glTextureSubImage2D;
PFNGLDEBUGMESSAGECALLBACKPROC       glDebugMessageCallback;

static bool run                 = true;

/********************/
/* static functions */
/********************/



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
