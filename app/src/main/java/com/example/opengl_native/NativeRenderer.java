package com.example.opengl_native;


import android.content.Context;
import android.content.res.AssetManager;
import android.opengl.GLSurfaceView;
import android.util.Log;


import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;

public class NativeRenderer implements GLSurfaceView.Renderer {

    static {
        System.loadLibrary("opengl_native");
    }

    private final Context context;

    public NativeRenderer(Context context) {
        this.context = context;
    }

    @Override
    public void onSurfaceCreated(GL10 gl, EGLConfig config) {
        nativeInit(context.getAssets());
    }

    @Override
    public void onSurfaceChanged(GL10 gl, int width, int height) {
        nativeResize(width, height);
        Log.d("renderer", "resized: w: " + width + " h: " + height);
    }

    @Override
    public void onDrawFrame(GL10 gl) {
        nativeRender();
    }

    private native void nativeInit(AssetManager assetManager);
    private native void nativeResize(int width, int height);
    private native void nativeRender();
}