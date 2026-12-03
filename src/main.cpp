#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

#include "auth.h"
#include "menu.h"
#include "storage.h"

int main() {
#ifdef _WIN32
    // Windows terminalida o'zbek, rus va ingliz harflari to'g'ri ko'rinishi uchun UTF-8
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    AppData data;
    storage::loadAll(data);          // data/ ichidagi fayllardan yuklash
    auth::ensureDefaultAdmin(data);  // standart administrator hisobi
    ui::setLanguage(data.language);  // oxirgi tanlangan til

    runMainMenu(data);

    storage::saveAll(data);
    return 0;
}
