#include <mod/amlmod.h>
#include <android/log.h>
#include <stdio.h>
#include <string.h>

MYMOD(net.bolsitamongus.gpudetectv3, GPU Detector V3 Safe Test, 3.1, bolsitamongus)
NEEDGAME(com.rockstargames.gtasa)

BEGIN_DEPLIST()
    ADD_DEPENDENCY_VER(net.rusjj.aml, 1.4.0)
END_DEPLIST()

static const char* kTag = "GPUDetectorV3";

static void WriteDiagnostic(const char* message)
{
    __android_log_print(ANDROID_LOG_INFO, kTag, "%s", message);

    if (aml == NULL) return;

    const char* base = aml->GetAndroidDataPath();
    if (base == NULL || base[0] == '\0') return;

    char path[512];
    snprintf(path, sizeof(path), "%s/gpudetector.log", base);

    FILE* fp = fopen(path, "a");
    if (fp != NULL)
    {
        fprintf(fp, "%s\n", message);
        fclose(fp);
    }
}

ON_MOD_PRELOAD()
{
    WriteDiagnostic("GPUDetectorV3 SAFE TEST: preload reached");
}

ON_MOD_LOAD()
{
    WriteDiagnostic("GPUDetectorV3 SAFE TEST: mod loaded; EGL hook and overlay are disabled");
}

ON_MOD_UNLOAD()
{
    WriteDiagnostic("GPUDetectorV3 SAFE TEST: mod unloaded");
}
