#ifndef SERVICES_H
#define SERVICES_H

#include "storage.h"

namespace services {
    // Xizmatlar / reklamalar / aksiyalarni ko'rish
    void showList(const AppData& data, Category category);

    // Administrator: qo'shish, tahrirlash, o'chirish
    void manage(AppData& data, Category category);

    void showAbout();
}

#endif
