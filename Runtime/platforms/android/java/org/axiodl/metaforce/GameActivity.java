package org.axiodl.metaforce;

import android.app.NativeActivity;
import android.content.Intent;
import android.content.SharedPreferences;
import android.net.Uri;
import android.os.Bundle;
import android.view.InputDevice;
import android.view.KeyEvent;
import android.view.MotionEvent;
import android.view.View;
import android.view.WindowManager;

import androidx.preference.PreferenceManager;

import java.io.FileDescriptor;
import java.io.FileInputStream;
import java.io.InputStream;

public class GameActivity extends NativeActivity {
    static {
        System.loadLibrary("metaforce");
    }

    private String isoPath;
    private int isoFileDescriptor = -1;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        // Keep screen on during gameplay
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);

        // Hide system UI for immersive experience
        hideSystemUI();

        // Get ISO path from intent
        Intent intent = getIntent();
        isoPath = intent.getStringExtra("iso_path");

        if (isoPath != null) {
            openIsoFile();
        }

        // Pass settings to native code
        initializeNativeSettings();
    }

    @Override
    protected void onResume() {
        super.onResume();
        hideSystemUI();
    }

    private void hideSystemUI() {
        View decorView = getWindow().getDecorView();
        decorView.setSystemUiVisibility(
            View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
            | View.SYSTEM_UI_FLAG_LAYOUT_STABLE
            | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
            | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
            | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
            | View.SYSTEM_UI_FLAG_FULLSCREEN);
    }

    private void openIsoFile() {
        try {
            Uri uri = Uri.parse(isoPath);
            FileInputStream fis = (FileInputStream) getContentResolver().openInputStream(uri);
            if (fis != null) {
                FileDescriptor fd = fis.getFD();
                isoFileDescriptor = fd.hashCode(); // This is a simplification
                nativeSetIsoPath(isoPath);
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    private void initializeNativeSettings() {
        SharedPreferences prefs = PreferenceManager.getDefaultSharedPreferences(this);

        String graphicsApi = prefs.getString("graphics_api", "vulkan");
        int resolutionScale = prefs.getInt("resolution_scale", 100);
        int msaa = Integer.parseInt(prefs.getString("msaa", "1"));
        int volume = prefs.getInt("volume", 100);
        boolean vibration = prefs.getBoolean("vibration", true);
        boolean developerMode = prefs.getBoolean("developer_mode", false);

        nativeSetGraphicsAPI(graphicsApi);
        nativeSetResolutionScale(resolutionScale / 100.0f);
        nativeSetMSAA(msaa);
        nativeSetVolume(volume / 100.0f);
        nativeSetVibration(vibration);
        nativeSetDeveloperMode(developerMode);
    }

    @Override
    public boolean onGenericMotionEvent(MotionEvent event) {
        // Handle gamepad analog input
        if ((event.getSource() & InputDevice.SOURCE_JOYSTICK) == InputDevice.SOURCE_JOYSTICK
                && event.getAction() == MotionEvent.ACTION_MOVE) {
            nativeOnGamepadMotion(
                event.getDeviceId(),
                event.getAxisValue(MotionEvent.AXIS_X),
                event.getAxisValue(MotionEvent.AXIS_Y),
                event.getAxisValue(MotionEvent.AXIS_Z),
                event.getAxisValue(MotionEvent.AXIS_RZ),
                event.getAxisValue(MotionEvent.AXIS_LTRIGGER),
                event.getAxisValue(MotionEvent.AXIS_RTRIGGER)
            );
            return true;
        }
        return super.onGenericMotionEvent(event);
    }

    @Override
    public boolean onKeyDown(int keyCode, KeyEvent event) {
        if (isGamepadButton(event)) {
            nativeOnGamepadButton(event.getDeviceId(), keyCode, true);
            return true;
        }
        return super.onKeyDown(keyCode, event);
    }

    @Override
    public boolean onKeyUp(int keyCode, KeyEvent event) {
        if (isGamepadButton(event)) {
            nativeOnGamepadButton(event.getDeviceId(), keyCode, false);
            return true;
        }
        return super.onKeyUp(keyCode, event);
    }

    private boolean isGamepadButton(KeyEvent event) {
        int source = event.getSource();
        return (source & InputDevice.SOURCE_GAMEPAD) == InputDevice.SOURCE_GAMEPAD
            || (source & InputDevice.SOURCE_JOYSTICK) == InputDevice.SOURCE_JOYSTICK;
    }

    @Override
    protected void onDestroy() {
        super.onDestroy();
        nativeShutdown();
    }

    // Native methods
    private native void nativeSetIsoPath(String path);
    private native void nativeSetGraphicsAPI(String api);
    private native void nativeSetResolutionScale(float scale);
    private native void nativeSetMSAA(int samples);
    private native void nativeSetVolume(float volume);
    private native void nativeSetVibration(boolean enabled);
    private native void nativeSetDeveloperMode(boolean enabled);
    private native void nativeOnGamepadMotion(int deviceId, float lx, float ly, float rx, float ry, float lt, float rt);
    private native void nativeOnGamepadButton(int deviceId, int button, boolean pressed);
    private native void nativeShutdown();
}
