#include <mod/amlmod.h>

#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <android/log.h>

#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

MYMOD(net.bolsitamongus.gpudetectv3, GPU Detector V3, 3.0, bolsitamongus)
NEEDGAME(com.rockstargames.gtasa)

BEGIN_DEPLIST()
    ADD_DEPENDENCY_VER(net.rusjj.aml, 1.4.0)
END_DEPLIST()

static const char* kTag = "GPUDetectorV3";

static void LogInfo(const char* message)
{
    __android_log_print(ANDROID_LOG_INFO, kTag, "%s", message);
}

static void LogError(const char* message)
{
    __android_log_print(ANDROID_LOG_ERROR, kTag, "%s", message);
}
static bool gCaptured = false;
static int gOverlayId = 0;
static bool gLogPathReady = false;
static char gLogPath[512] = {0};
static uint32_t gFrames = 0;
static timespec gFpsStart = {0, 0};

static void InitLogPath()
{
    if (gLogPathReady) return;
    gLogPathReady = true;

    const char* base = (aml != NULL) ? aml->GetAndroidDataPath() : NULL;
    if (base == NULL || base[0] == '\0')
    {
        snprintf(gLogPath, sizeof(gLogPath), "/sdcard/gpudetector.log");
        return;
    }

    snprintf(gLogPath, sizeof(gLogPath), "%s/gpudetector.log", base);
}

static void LogLine(const char* fmt, ...)
{
    char line[4096];
    va_list args;
    va_start(args, fmt);
    vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);

    __android_log_print(ANDROID_LOG_INFO, kTag, "%s", line);

    InitLogPath();
    FILE* fp = fopen(gLogPath, "a");
    if (fp != NULL)
    {
        fputs(line, fp);
        fputc('\n', fp);
        fclose(fp);
    }
}

static bool HasExtension(const char* list, const char* wanted)
{
    if (list == NULL || wanted == NULL || wanted[0] == '\0') return false;
    const size_t n = strlen(wanted);
    const char* p = list;

    while ((p = strstr(p, wanted)) != NULL)
    {
        const bool left = (p == list || p[-1] == ' ');
        const char rightChar = p[n];
        const bool right = (rightChar == '\0' || rightChar == ' ');
        if (left && right) return true;
        p += n;
    }
    return false;
}

static const char* GLString(GLenum name)
{
    const GLubyte* value = glGetString(name);
    return value ? reinterpret_cast<const char*>(value) : "(no disponible)";
}

static void LogExtension(const char* all, const char* name)
{
    LogLine("EXTENSION %-48s %s", name,
            HasExtension(all, name) ? "SUPPORTED" : "NOT_SUPPORTED");
}

static void CaptureGPU()
{
    if (gCaptured || eglGetCurrentContext() == EGL_NO_CONTEXT) return;

    const char* extensions = GLString(GL_EXTENSIONS);

    GLint maxTexture = 0;
    GLint maxCube = 0;
    GLint maxRenderbuffer = 0;
    GLint maxTextureUnits = 0;
    GLint maxCombinedUnits = 0;
    GLint maxVertexAttribs = 0;
    GLint maxVertexUniforms = 0;
    GLint maxFragmentUniforms = 0;
    GLint maxVaryings = 0;
    GLint precisionRange[2] = {0, 0};
    GLint precisionBits = 0;

    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTexture);
    glGetIntegerv(GL_MAX_CUBE_MAP_TEXTURE_SIZE, &maxCube);
    glGetIntegerv(GL_MAX_RENDERBUFFER_SIZE, &maxRenderbuffer);
    glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &maxTextureUnits);
    glGetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &maxCombinedUnits);
    glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &maxVertexAttribs);
    glGetIntegerv(GL_MAX_VERTEX_UNIFORM_VECTORS, &maxVertexUniforms);
    glGetIntegerv(GL_MAX_FRAGMENT_UNIFORM_VECTORS, &maxFragmentUniforms);
    glGetIntegerv(GL_MAX_VARYING_VECTORS, &maxVaryings);
    glGetShaderPrecisionFormat(GL_FRAGMENT_SHADER, GL_HIGH_FLOAT,
                               precisionRange, &precisionBits);

    LogLine("========== GPU DETECTOR V3 ==========");
    LogLine("GL_VENDOR: %s", GLString(GL_VENDOR));
    LogLine("GL_RENDERER: %s", GLString(GL_RENDERER));
    LogLine("GL_VERSION: %s", GLString(GL_VERSION));
    LogLine("GLSL_VERSION: %s", GLString(GL_SHADING_LANGUAGE_VERSION));
    LogLine("MAX_TEXTURE_SIZE: %d", maxTexture);
    LogLine("MAX_CUBE_MAP_TEXTURE_SIZE: %d", maxCube);
    LogLine("MAX_RENDERBUFFER_SIZE: %d", maxRenderbuffer);
    LogLine("MAX_TEXTURE_IMAGE_UNITS: %d", maxTextureUnits);
    LogLine("MAX_COMBINED_TEXTURE_IMAGE_UNITS: %d", maxCombinedUnits);
    LogLine("MAX_VERTEX_ATTRIBS: %d", maxVertexAttribs);
    LogLine("MAX_VERTEX_UNIFORM_VECTORS: %d", maxVertexUniforms);
    LogLine("MAX_FRAGMENT_UNIFORM_VECTORS: %d", maxFragmentUniforms);
    LogLine("MAX_VARYING_VECTORS: %d", maxVaryings);
    LogLine("FRAGMENT_HIGHP_RANGE: %d..%d", precisionRange[0], precisionRange[1]);
    LogLine("FRAGMENT_HIGHP_PRECISION: %d", precisionBits);

    LogExtension(extensions, "GL_OES_depth_texture");
    LogExtension(extensions, "GL_OES_packed_depth_stencil");
    LogExtension(extensions, "GL_OES_texture_half_float");
    LogExtension(extensions, "GL_OES_texture_float");
    LogExtension(extensions, "GL_OES_compressed_ETC1_RGB8_texture");
    LogExtension(extensions, "GL_KHR_texture_compression_astc_ldr");
    LogExtension(extensions, "GL_EXT_texture_compression_s3tc");
    LogExtension(extensions, "GL_IMG_texture_compression_pvrtc");
    LogExtension(extensions, "GL_EXT_color_buffer_half_float");
    LogExtension(extensions, "GL_EXT_color_buffer_float");
    LogExtension(extensions, "GL_EXT_texture_format_BGRA8888");
    LogExtension(extensions, "GL_OES_EGL_image_external");

    LogLine("GL_EXTENSIONS: %s", extensions);
    LogLine("=====================================");
    gCaptured = true;
    if (aml != NULL && gOverlayId != 0)
    {
        char overlay[512];
        snprintf(overlay, sizeof(overlay), "GPU DETECTOR V3\\n%s\\nOpenGL: %s",
                 GLString(GL_RENDERER), GLString(GL_VERSION));
        aml->SetOverlayText(gOverlayId, overlay);
    }
    clock_gettime(CLOCK_MONOTONIC, &gFpsStart);
    gFrames = 0;
}

static void UpdateFPS()
{
    ++gFrames;
    timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);

    const double elapsed =
        static_cast<double>(now.tv_sec - gFpsStart.tv_sec) +
        static_cast<double>(now.tv_nsec - gFpsStart.tv_nsec) / 1000000000.0;

    if (elapsed >= 5.0)
    {
        const double fps = static_cast<double>(gFrames) / elapsed;
        LogLine("FPS_AVERAGE_5S: %.2f", fps);
        if (aml != NULL && gOverlayId != 0)
        {
            char overlay[512];
            snprintf(overlay, sizeof(overlay), "GPU DETECTOR V3\\n%s\\nOpenGL: %s\\nFPS: %.1f",
                     GLString(GL_RENDERER), GLString(GL_VERSION), fps);
            aml->SetOverlayText(gOverlayId, overlay);
        }
        gFrames = 0;
        gFpsStart = now;
    }
}

typedef EGLBoolean (*EglSwapBuffersFn)(EGLDisplay, EGLSurface);
static EglSwapBuffersFn gOriginalEglSwapBuffers = NULL;

static EGLBoolean HookEglSwapBuffers(EGLDisplay display, EGLSurface surface)
{
    if (eglGetCurrentContext() != EGL_NO_CONTEXT)
    {
        CaptureGPU();
        if (gCaptured) UpdateFPS();
    }
    return gOriginalEglSwapBuffers ? gOriginalEglSwapBuffers(display, surface) : EGL_FALSE;
}

ON_MOD_PRELOAD()
{
    LogInfo("GPUDetectorV3 preload");
}

ON_MOD_LOAD()
{
    LogInfo("GPUDetectorV3: initializing for GTA SA Android");
    if (aml != NULL)
    {
        gOverlayId = aml->AddOverlayText("GPU DETECTOR V3\\nEsperando contexto OpenGL...", 0.02f, 0.03f);
        if (gOverlayId != 0) aml->ShowOverlay(gOverlayId, 250, OVERLAY_SLIDE_NONE, 0);
        else LogError("AML overlay could not be created");
    }
    const uintptr_t eglHandle = aml->GetLib("libEGL.so");
    if (eglHandle == 0)
    {
        LogError("libEGL.so not loaded; EGL hook not installed");
        return;
    }

    void* eglSymbol = reinterpret_cast<void*>(aml->GetSym(eglHandle, "eglSwapBuffers"));
    if (eglSymbol == NULL)
    {
        LogError("eglSwapBuffers symbol not found");
        return;
    }

    const bool hooked = aml->Hook(eglSymbol,
                                  reinterpret_cast<void*>(HookEglSwapBuffers),
                                  reinterpret_cast<void**>(&gOriginalEglSwapBuffers));
    if (!hooked || gOriginalEglSwapBuffers == NULL)
    {
        LogError("AML could not install eglSwapBuffers hook");
        return;
    }
    LogInfo("eglSwapBuffers hook installed");
}

ON_MOD_UNLOAD()
{
    if (aml != NULL && gOverlayId != 0) aml->RemoveOverlay(gOverlayId);
    gOverlayId = 0;
    LogInfo("GPUDetectorV3 unloading");
}
