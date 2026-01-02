#pragma once

#include "Runtime/Input/IController.hpp"
#include "Runtime/RetroTypes.hpp"
#include <map>
#include <mutex>

namespace metaforce {

class CAndroidController : public IController {
public:
    CAndroidController();
    ~CAndroidController() override = default;

    void Poll() override;
    [[nodiscard]] u32 GetDeviceCount() const override;
    [[nodiscard]] CControllerGamepadData& GetGamepadData(u32 controller) override;
    [[nodiscard]] u32 GetControllerType(u32 controller) const override;
    void SetMotorState(EIOPort port, EMotorState state) override;

    // Android-specific methods called from JNI
    void OnGamepadMotion(int deviceId, float lx, float ly, float rx, float ry, float lt, float rt);
    void OnGamepadButton(int deviceId, int button, bool pressed);
    void OnGamepadConnected(int deviceId);
    void OnGamepadDisconnected(int deviceId);

    static CAndroidController* GetInstance();

private:
    struct ControllerState {
        int deviceId = -1;
        bool connected = false;
        CControllerGamepadData gamepadData;

        // Analog state
        float leftStickX = 0.0f;
        float leftStickY = 0.0f;
        float rightStickX = 0.0f;
        float rightStickY = 0.0f;
        float leftTrigger = 0.0f;
        float rightTrigger = 0.0f;

        // Button state (bit flags)
        uint32_t buttons = 0;
    };

    std::map<int, ControllerState> m_controllers;
    std::mutex m_mutex;
    u32 m_deviceCount = 0;

    static CAndroidController* s_instance;

    void UpdateGamepadData(ControllerState& state);
    int MapDeviceIdToSlot(int deviceId);
};

} // namespace metaforce
