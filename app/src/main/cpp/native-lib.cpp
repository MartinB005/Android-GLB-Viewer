#include <jni.h>
#include <android/log.h>
#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>


#define LOGI(...) ((void)__android_log_print(ANDROID_LOG_INFO, "NativeGL", __VA_ARGS__))

#define TINYGLTF_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#define TINYGLTF_NOEXCEPTION
#define JSON_NOEXCEPTION
#include "tiny_gltf.h"
#include "renderer.h"


tinygltf::Model model;


bool loadGLBFromAssets(tinygltf::Model* model, const char* assetPath, AAssetManager* am) {
    if (!am) {
        LOGI("AssetManager not set!");
        return false;
    }

    AAsset* asset = AAssetManager_open(
            am,
            assetPath,
            AASSET_MODE_BUFFER);

    if (!asset) {
        LOGI("Failed to open asset: %s", assetPath);
        return false;
    }

    size_t size = AAsset_getLength(asset);
    const unsigned char* data =
            static_cast<const unsigned char*>(AAsset_getBuffer(asset));

    tinygltf::TinyGLTF loader;
    std::string err, warn;

    bool ok = loader.LoadBinaryFromMemory(
            model,
            &err,
            &warn,
            data,
            size);

    AAsset_close(asset);

    if (!warn.empty()) LOGI("GLTF warn: %s", warn.c_str());
    if (!ok) {
        LOGI("GLB load error: %s", err.c_str());
        return false;
    }

    LOGI("GLB loaded from assets!");
    return true;
}


std::string loadShaderFromAsset(AAssetManager* mgr, const char* path) {
    AAsset* asset = AAssetManager_open(mgr, path, AASSET_MODE_BUFFER);
    if (!asset) return "";

    size_t size = AAsset_getLength(asset);
    std::string shader((char*)AAsset_getBuffer(asset), size);
    AAsset_close(asset);
    return shader;
}

// Initialize
extern "C"
JNIEXPORT void JNICALL
Java_com_example_opengl_1native_NativeRenderer_nativeInit(JNIEnv* env, jobject, jobject assetManager) {
    LOGI("GL_VERSION: %s", glGetString(GL_VERSION));
    LOGI("GLSL_VERSION: %s", glGetString(GL_SHADING_LANGUAGE_VERSION));

    AAssetManager* am = AAssetManager_fromJava(env, assetManager);
    std::string fragment_shader = loadShaderFromAsset(am, "shaders/fragment_shader.glsl");
    std::string vertex_shader = loadShaderFromAsset(am, "shaders/vertex_shader.glsl");

    init(vertex_shader, fragment_shader);

    bool success = loadGLBFromAssets(&model, "swing.glb", am);

    if (!success) LOGI("Error occurred during loading GLB.");
    prepareModel(&model);
}

// Resize
extern "C"
JNIEXPORT void JNICALL
Java_com_example_opengl_1native_NativeRenderer_nativeResize(JNIEnv*, jobject, jint w, jint h) {
    resize(w, h);
}

// Render
extern "C"
JNIEXPORT void JNICALL
Java_com_example_opengl_1native_NativeRenderer_nativeRender(JNIEnv*, jobject) {
    glClearColor(0.05f, 0.05f, 0.3f, 1.0f); // RGBA
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    render(&model);
}
