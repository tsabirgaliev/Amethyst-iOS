/* Registers the SDL3Bridge JNI methods implemented in sdl3_hook.m.
 *
 * The Minecraft 26.x SDL3 path calls SDL3Bridge.nativePrepare() before LWJGL
 * loads libSDL3. The bridge functions live in the Amethyst executable, but the
 * stock libSDL3 has no JNI_OnLoad for them, so resolve the exported symbols with
 * dlsym(RTLD_DEFAULT) and register them from this tiny helper library.
 */
#include <jni.h>
#include <dlfcn.h>
#include <stdio.h>

#define BRIDGE_METHOD(java_name, signature) \
    { (char *)#java_name, (char *)(signature), NULL }

static JNINativeMethod bridge_methods[] = {
    BRIDGE_METHOD(nativePrepare, "()V"),
    BRIDGE_METHOD(nativeLoaded, "()V"),
    BRIDGE_METHOD(nativeInit, "(JI)Z"),
    BRIDGE_METHOD(nativeInitSubSystem, "(JI)Z"),
    BRIDGE_METHOD(nativeCreateWindow, "(JJIIJ)J"),
    BRIDGE_METHOD(nativeCreateWindowWithProperties, "(JI)J"),
    BRIDGE_METHOD(nativeAttachWindow, "(JJ)V"),
    BRIDGE_METHOD(nativeInvokeOnMain, "(JJJJJ)J"),
    BRIDGE_METHOD(nativeRegisterInput, "()V"),
    BRIDGE_METHOD(nativeSetGrabbing, "(Z)V"),
    BRIDGE_METHOD(nativeSetControllerPassthrough, "(Z)V"),
    BRIDGE_METHOD(nativeLastMainError, "()Ljava/lang/String;"),
};

static const char *bridge_symbols[] = {
    "Java_org_lwjgl_sdl_SDL3Bridge_nativePrepare",
    "Java_org_lwjgl_sdl_SDL3Bridge_nativeLoaded",
    "Java_org_lwjgl_sdl_SDL3Bridge_nativeInit",
    "Java_org_lwjgl_sdl_SDL3Bridge_nativeInitSubSystem",
    "Java_org_lwjgl_sdl_SDL3Bridge_nativeCreateWindow",
    "Java_org_lwjgl_sdl_SDL3Bridge_nativeCreateWindowWithProperties",
    "Java_org_lwjgl_sdl_SDL3Bridge_nativeAttachWindow",
    "Java_org_lwjgl_sdl_SDL3Bridge_nativeInvokeOnMain",
    "Java_org_lwjgl_sdl_SDL3Bridge_nativeRegisterInput",
    "Java_org_lwjgl_sdl_SDL3Bridge_nativeSetGrabbing",
    "Java_org_lwjgl_sdl_SDL3Bridge_nativeSetControllerPassthrough",
    "Java_org_lwjgl_sdl_SDL3Bridge_nativeLastMainError",
};

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved) {
    (void)reserved;
    JNIEnv *env = NULL;
    if ((*vm)->GetEnv(vm, (void **)&env, JNI_VERSION_1_4) != JNI_OK || env == NULL) {
        return JNI_ERR;
    }

    const int count = (int)(sizeof(bridge_methods) / sizeof(bridge_methods[0]));
    int missing = 0;
    for (int i = 0; i < count; i++) {
        bridge_methods[i].fnPtr = dlsym(RTLD_DEFAULT, bridge_symbols[i]);
        if (bridge_methods[i].fnPtr == NULL) {
            fprintf(stderr, "[SDL3 reg] missing symbol %s\n", bridge_symbols[i]);
            missing++;
        }
    }

    jclass bridge = (*env)->FindClass(env, "org/lwjgl/sdl/SDL3Bridge");
    if (bridge != NULL) {
        jint rc = (*env)->RegisterNatives(env, bridge, bridge_methods, count);
        fprintf(stderr, "[SDL3 reg] SDL3Bridge RegisterNatives rc=%d missing=%d\n", (int)rc, missing);
        if ((*env)->ExceptionCheck(env)) (*env)->ExceptionClear(env);
    } else {
        fprintf(stderr, "[SDL3 reg] SDL3Bridge class not found\n");
        if ((*env)->ExceptionCheck(env)) (*env)->ExceptionClear(env);
    }

    JNINativeMethod lifecycle[] = {
        BRIDGE_METHOD(nativeIsBackground, "()Z"),
    };
    lifecycle[0].fnPtr = dlsym(RTLD_DEFAULT, "Java_org_lwjgl_sdl_SDL3Lifecycle_nativeIsBackground");
    jclass life = (*env)->FindClass(env, "org/lwjgl/sdl/SDL3Lifecycle");
    if (life != NULL) {
        if (lifecycle[0].fnPtr != NULL) {
            (*env)->RegisterNatives(env, life, lifecycle, 1);
        } else {
            fprintf(stderr, "[SDL3 reg] missing SDL3Lifecycle.nativeIsBackground\n");
        }
        if ((*env)->ExceptionCheck(env)) (*env)->ExceptionClear(env);
    }

    return JNI_VERSION_1_4;
}
