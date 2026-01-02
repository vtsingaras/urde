#include "Runtime/Input/CDolphinController.hpp"

#if defined(__ANDROID__)
#include "Runtime/platforms/android/CAndroidController.hpp"
#endif

namespace metaforce {
IController* IController::Create() {
#if defined(__ANDROID__)
  return new CAndroidController();
#else
  CDolphinController* cont = new CDolphinController();
  cont->Initialize();
  return cont;
#endif
}
}