#include "CAndroidController.hpp"
#include <android/keycodes.h>
#include <cmath>

namespace metaforce {

CAndroidController* CAndroidController::s_instance = nullptr;

CAndroidController::CAndroidController() {
    s_instance = this;
}

CAndroidController* CAndroidController::GetInstance() {
    return s_instance;
}

void CAndroidController::Poll() {
    std::lock_guard<std::mutex> lock(m_mutex);

    // Update gamepad data from current controller states
    for (auto& [deviceId, state] : m_controllers) {
        if (state.connected) {
            UpdateGamepadData(state);
        }
    }
}

u32 CAndroidController::GetDeviceCount() const {
    return m_deviceCount;
}

CControllerGamepadData& CAndroidController::GetGamepadData(u32 controller) {
    std::lock_guard<std::mutex> lock(m_mutex);

    // Find the nth connected controller
    u32 count = 0;
    for (auto& [deviceId, state] : m_controllers) {
        if (state.connected) {
            if (count == controller) {
                return state.gamepadData;
            }
            count++;
        }
    }

    // Return first controller as fallback
    static CControllerGamepadData dummy;
    return dummy;
}

u32 CAndroidController::GetControllerType(u32 controller) const {
    // Return standard controller type
    return SBIG('STND');
}

void CAndroidController::SetMotorState(EIOPort port, EMotorState state) {
    // TODO: Implement vibration via Java/JNI
}

void CAndroidController::OnGamepadMotion(int deviceId, float lx, float ly,
                                          float rx, float ry, float lt, float rt) {
    std::lock_guard<std::mutex> lock(m_mutex);

    auto& state = m_controllers[deviceId];
    if (!state.connected) {
        state.connected = true;
        state.deviceId = deviceId;
        m_deviceCount++;
    }

    state.leftStickX = lx;
    state.leftStickY = -ly; // Invert Y axis
    state.rightStickX = rx;
    state.rightStickY = -ry; // Invert Y axis
    state.leftTrigger = lt;
    state.rightTrigger = rt;
}

void CAndroidController::OnGamepadButton(int deviceId, int button, bool pressed) {
    std::lock_guard<std::mutex> lock(m_mutex);

    auto& state = m_controllers[deviceId];
    if (!state.connected) {
        state.connected = true;
        state.deviceId = deviceId;
        m_deviceCount++;
    }

    // Map Android keycodes to button flags
    uint32_t buttonFlag = 0;

    switch (button) {
        case AKEYCODE_BUTTON_A:
            buttonFlag = 1 << 0;
            break;
        case AKEYCODE_BUTTON_B:
            buttonFlag = 1 << 1;
            break;
        case AKEYCODE_BUTTON_X:
            buttonFlag = 1 << 2;
            break;
        case AKEYCODE_BUTTON_Y:
            buttonFlag = 1 << 3;
            break;
        case AKEYCODE_BUTTON_L1:
            buttonFlag = 1 << 4;
            break;
        case AKEYCODE_BUTTON_R1:
            buttonFlag = 1 << 5;
            break;
        case AKEYCODE_BUTTON_L2:
            buttonFlag = 1 << 6;
            break;
        case AKEYCODE_BUTTON_R2:
            buttonFlag = 1 << 7;
            break;
        case AKEYCODE_BUTTON_START:
            buttonFlag = 1 << 8;
            break;
        case AKEYCODE_BUTTON_SELECT:
            buttonFlag = 1 << 9;
            break;
        case AKEYCODE_BUTTON_THUMBL:
            buttonFlag = 1 << 10;
            break;
        case AKEYCODE_BUTTON_THUMBR:
            buttonFlag = 1 << 11;
            break;
        case AKEYCODE_DPAD_UP:
            buttonFlag = 1 << 12;
            break;
        case AKEYCODE_DPAD_DOWN:
            buttonFlag = 1 << 13;
            break;
        case AKEYCODE_DPAD_LEFT:
            buttonFlag = 1 << 14;
            break;
        case AKEYCODE_DPAD_RIGHT:
            buttonFlag = 1 << 15;
            break;
    }

    if (pressed) {
        state.buttons |= buttonFlag;
    } else {
        state.buttons &= ~buttonFlag;
    }
}

void CAndroidController::OnGamepadConnected(int deviceId) {
    std::lock_guard<std::mutex> lock(m_mutex);

    auto& state = m_controllers[deviceId];
    if (!state.connected) {
        state.connected = true;
        state.deviceId = deviceId;
        m_deviceCount++;
    }
}

void CAndroidController::OnGamepadDisconnected(int deviceId) {
    std::lock_guard<std::mutex> lock(m_mutex);

    auto it = m_controllers.find(deviceId);
    if (it != m_controllers.end() && it->second.connected) {
        it->second.connected = false;
        m_deviceCount--;
    }
}

void CAndroidController::UpdateGamepadData(ControllerState& state) {
    auto& data = state.gamepadData;

    // Update analog sticks
    data.SetLeftStick(state.leftStickX, state.leftStickY);
    data.SetRightStick(state.rightStickX, state.rightStickY);

    // Update triggers
    data.SetLeftTrigger(state.leftTrigger);
    data.SetRightTrigger(state.rightTrigger);

    // Update buttons from button state
    data.SetButtonA((state.buttons & (1 << 0)) != 0);
    data.SetButtonB((state.buttons & (1 << 1)) != 0);
    data.SetButtonX((state.buttons & (1 << 2)) != 0);
    data.SetButtonY((state.buttons & (1 << 3)) != 0);
    data.SetLeftShoulder((state.buttons & (1 << 4)) != 0);
    data.SetRightShoulder((state.buttons & (1 << 5)) != 0);
    data.SetStart((state.buttons & (1 << 8)) != 0);
    data.SetSelect((state.buttons & (1 << 9)) != 0);
    data.SetDPadUp((state.buttons & (1 << 12)) != 0);
    data.SetDPadDown((state.buttons & (1 << 13)) != 0);
    data.SetDPadLeft((state.buttons & (1 << 14)) != 0);
    data.SetDPadRight((state.buttons & (1 << 15)) != 0);

    data.SetIsConnected(state.connected);
}

int CAndroidController::MapDeviceIdToSlot(int deviceId) {
    int slot = 0;
    for (const auto& [id, state] : m_controllers) {
        if (id == deviceId) {
            return slot;
        }
        if (state.connected) {
            slot++;
        }
    }
    return 0;
}

} // namespace metaforce
