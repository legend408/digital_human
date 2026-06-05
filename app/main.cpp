#ifdef _WIN32
#include <windows.h>
#endif

#include "SystemController.h"

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    SystemController sys;
    sys.run();
    return 0;
}
