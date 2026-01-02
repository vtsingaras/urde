#include <jni.h>
#include <android/native_activity.h>
#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>
#include <android_native_app_glue.h>
#include <memory>
#include <string>

#include "Runtime/MP1/MP1.hpp"
#include "Runtime/Graphics/CGraphics.hpp"

namespace {
    struct AndroidAppState {
        std::string isoPath;
        std::string graphicsAPI = "vulkan";
        float resolutionScale = 1.0f;
        int msaaSamples = 1;
        float volume = 1.0f;
        bool vibrationEnabled = true;
        bool developerMode = false;

        std::unique_ptr<metaforce::MP1::CMain> game;
    };

    AndroidAppState* g_appState = nullptr;
}

extern "C" {

JNIEXPORT void JNICALL
Java_org_axiodl_metaforce_GameActivity_nativeSetIsoPath(
    JNIEnv* env, jobject /* this */, jstring path) {
    if (!g_appState) {
        g_appState = new AndroidAppState();
    }
    const char* pathStr = env->GetStringUTFChars(path, nullptr);
    g_appState->isoPath = pathStr;
    env->ReleaseStringUTFChars(path, pathStr);
}

JNIEXPORT void JNICALL
Java_org_axiodl_metaforce_GameActivity_nativeSetGraphicsAPI(
    JNIEnv* env, jobject /* this */, jstring api) {
    if (!g_appState) {
        g_appState = new AndroidAppState();
    }
    const char* apiStr = env->GetStringUTFChars(api, nullptr);
    g_appState->graphicsAPI = apiStr;
    env->ReleaseStringUTFChars(api, apiStr);
}

JNIEXPORT void JNICALL
Java_org_axiodl_metaforce_GameActivity_nativeSetResolutionScale(
    JNIEnv* env, jobject /* this */, jfloat scale) {
    if (!g_appState) {
        g_appState = new AndroidAppState();
    }
    g_appState->resolutionScale = scale;
}

JNIEXPORT void JNICALL
Java_org_axiodl_metaforce_GameActivity_nativeSetMSAA(
    JNIEnv* env, jobject /* this */, jint samples) {
    if (!g_appState) {
        g_appState = new AndroidAppState();
    }
    g_appState->msaaSamples = samples;
}

JNIEXPORT void JNICALL
Java_org_axiodl_metaforce_GameActivity_nativeSetVolume(
    JNIEnv* env, jobject /* this */, jfloat volume) {
    if (!g_appState) {
        g_appState = new AndroidAppState();
    }
    g_appState->volume = volume;
}

JNIEXPORT void JNICALL
Java_org_axiodl_metaforce_GameActivity_nativeSetVibration(
    JNIEnv* env, jobject /* this */, jboolean enabled) {
    if (!g_appState) {
        g_appState = new AndroidAppState();
    }
    g_appState->vibrationEnabled = enabled;
}

JNIEXPORT void JNICALL
Java_org_axiodl_metaforce_GameActivity_nativeSetDeveloperMode(
    JNIEnv* env, jobject /* this */, jboolean enabled) {
    if (!g_appState) {
        g_appState = new AndroidAppState();
    }
    g_appState->developerMode = enabled;
}

JNIEXPORT void JNICALL
Java_org_axiodl_metaforce_GameActivity_nativeOnGamepadMotion(
    JNIEnv* env, jobject /* this */,
    jint deviceId, jfloat lx, jfloat ly, jfloat rx, jfloat ry,
    jfloat lt, jfloat rt) {
    // Forward to Android controller implementation
    // This will be handled by CAndroidController
}

JNIEXPORT void JNICALL
Java_org_axiodl_metaforce_GameActivity_nativeOnGamepadButton(
    JNIEnv* env, jobject /* this */,
    jint deviceId, jint button, jboolean pressed) {
    // Forward to Android controller implementation
}

JNIEXPORT void JNICALL
Java_org_axiodl_metaforce_GameActivity_nativeShutdown(
    JNIEnv* env, jobject /* this */) {
    if (g_appState) {
        g_appState->game.reset();
        delete g_appState;
        g_appState = nullptr;
    }
}

// Native activity callbacks
void android_app_cmd_callback(struct android_app* app, int32_t cmd) {
    switch (cmd) {
        case APP_CMD_INIT_WINDOW:
            // Initialize rendering
            if (g_appState && g_appState->game) {
                // Window ready
            }
            break;
        case APP_CMD_TERM_WINDOW:
            // Cleanup rendering
            break;
        case APP_CMD_GAINED_FOCUS:
            // Resume game
            break;
        case APP_CMD_LOST_FOCUS:
            // Pause game
            break;
    }
}

int32_t android_input_callback(struct android_app* app, AInputEvent* event) {
    // Input handled via Java GameActivity
    return 0;
}

void android_main(struct android_app* app) {
    app->onAppCmd = android_app_cmd_callback;
    app->onInputEvent = android_input_callback;

    if (!g_appState) {
        g_appState = new AndroidAppState();
    }

    // Main game loop
    while (!app->destroyRequested) {
        int events;
        struct android_poll_source* source;

        while (ALooper_pollAll(0, nullptr, &events, (void**)&source) >= 0) {
            if (source != nullptr) {
                source->process(app, source);
            }
        }

        // Game update and render
        if (g_appState->game && app->window != nullptr) {
            // g_appState->game->Update();
            // g_appState->game->Render();
        }
    }

    // Cleanup
    if (g_appState) {
        delete g_appState;
        g_appState = nullptr;
    }
}

} // extern "C"
