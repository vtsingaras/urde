set(INPUT_SOURCES
        IController.hpp DolphinIController.cpp
        CControllerAxis.hpp
        CControllerButton.hpp
        CControllerGamepadData.hpp CControllerGamepadData.cpp
        CDolphinController.hpp CDolphinController.cpp
        CKeyboardMouseController.hpp
        ControlMapper.hpp ControlMapper.cpp
        CInputGenerator.hpp CInputGenerator.cpp
        CFinalInput.hpp CFinalInput.cpp
        CRumbleManager.hpp CRumbleManager.cpp
        CRumbleGenerator.hpp CRumbleGenerator.cpp
        CRumbleVoice.hpp CRumbleVoice.cpp
        RumbleFxTable.hpp RumbleFxTable.cpp)

if(ANDROID)
    list(APPEND INPUT_SOURCES
        ../platforms/android/CAndroidController.hpp
        ../platforms/android/CAndroidController.cpp)
endif()

runtime_add_list(Input INPUT_SOURCES)
