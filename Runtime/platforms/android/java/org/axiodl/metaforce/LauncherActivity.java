package org.axiodl.metaforce;

import android.Manifest;
import android.content.Intent;
import android.content.SharedPreferences;
import android.content.pm.PackageManager;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.widget.Button;
import android.widget.TextView;
import android.widget.Toast;

import androidx.activity.result.ActivityResultLauncher;
import androidx.activity.result.contract.ActivityResultContracts;
import androidx.appcompat.app.AppCompatActivity;
import androidx.core.content.ContextCompat;
import androidx.preference.PreferenceManager;

import java.io.File;

public class LauncherActivity extends AppCompatActivity {
    private static final String PREF_ISO_PATH = "iso_path";
    private static final String PREF_ISO_NAME = "iso_name";

    private TextView isoStatus;
    private Button btnStartGame;
    private String selectedIsoPath;

    private final ActivityResultLauncher<Intent> isoPickerLauncher =
        registerForActivityResult(
            new ActivityResultContracts.StartActivityForResult(),
            result -> {
                if (result.getResultCode() == RESULT_OK && result.getData() != null) {
                    Uri uri = result.getData().getData();
                    if (uri != null) {
                        handleIsoSelection(uri);
                    }
                }
            });

    private final ActivityResultLauncher<String> storagePermissionLauncher =
        registerForActivityResult(
            new ActivityResultContracts.RequestPermission(),
            isGranted -> {
                if (isGranted) {
                    openIsoPicker();
                } else {
                    Toast.makeText(this, "Storage permission required to select ISO",
                        Toast.LENGTH_LONG).show();
                }
            });

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_launcher);

        isoStatus = findViewById(R.id.iso_status);
        Button btnSelectIso = findViewById(R.id.btn_select_iso);
        btnStartGame = findViewById(R.id.btn_start_game);
        Button btnSettings = findViewById(R.id.btn_settings);

        // Restore previously selected ISO
        SharedPreferences prefs = PreferenceManager.getDefaultSharedPreferences(this);
        selectedIsoPath = prefs.getString(PREF_ISO_PATH, null);
        String isoName = prefs.getString(PREF_ISO_NAME, null);

        if (selectedIsoPath != null && isoName != null) {
            updateIsoStatus(isoName, true);
        }

        btnSelectIso.setOnClickListener(v -> requestStoragePermissionAndPick());

        btnStartGame.setOnClickListener(v -> {
            if (selectedIsoPath != null) {
                startGame();
            }
        });

        btnSettings.setOnClickListener(v -> {
            Intent intent = new Intent(this, SettingsActivity.class);
            startActivity(intent);
        });
    }

    private void requestStoragePermissionAndPick() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.TIRAMISU) {
            // Android 13+, use scoped storage
            openIsoPicker();
        } else if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
            if (ContextCompat.checkSelfPermission(this,
                    Manifest.permission.READ_EXTERNAL_STORAGE)
                    == PackageManager.PERMISSION_GRANTED) {
                openIsoPicker();
            } else {
                storagePermissionLauncher.launch(Manifest.permission.READ_EXTERNAL_STORAGE);
            }
        } else {
            openIsoPicker();
        }
    }

    private void openIsoPicker() {
        Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        intent.setType("*/*");
        String[] mimeTypes = {"application/octet-stream", "application/x-iso9660-image"};
        intent.putExtra(Intent.EXTRA_MIME_TYPES, mimeTypes);
        isoPickerLauncher.launch(intent);
    }

    private void handleIsoSelection(Uri uri) {
        try {
            // Take persistent permission
            getContentResolver().takePersistableUriPermission(uri,
                Intent.FLAG_GRANT_READ_URI_PERMISSION);

            String fileName = UriHelper.getFileName(this, uri);
            String path = UriHelper.getPath(this, uri);

            if (fileName == null) {
                fileName = uri.getLastPathSegment();
            }

            // Save to preferences
            SharedPreferences prefs = PreferenceManager.getDefaultSharedPreferences(this);
            prefs.edit()
                .putString(PREF_ISO_PATH, uri.toString())
                .putString(PREF_ISO_NAME, fileName)
                .apply();

            selectedIsoPath = uri.toString();
            updateIsoStatus(fileName, true);

            Toast.makeText(this, "ISO selected: " + fileName, Toast.LENGTH_SHORT).show();
        } catch (Exception e) {
            Toast.makeText(this, "Error selecting ISO: " + e.getMessage(),
                Toast.LENGTH_LONG).show();
        }
    }

    private void updateIsoStatus(String fileName, boolean enabled) {
        isoStatus.setText(getString(R.string.iso_selected, fileName));
        btnStartGame.setEnabled(enabled);
    }

    private void startGame() {
        Intent intent = new Intent(this, GameActivity.class);
        intent.putExtra("iso_path", selectedIsoPath);
        startActivity(intent);
    }
}
