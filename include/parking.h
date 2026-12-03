#ifndef PARKING_H
#define PARKING_H

#include <string>

#include "storage.h"

namespace parking {
    std::string statusText(const ParkingPlace& place);

    // Mehmon (tizimga kirmagan) uchun ko'rish
    void guestView(const AppData& data);

    // Foydalanuvchi funksiyalari
    void viewAndBook(AppData& data, const User& user);
    void myBookings(const AppData& data, const User& user);
    void releasePlace(AppData& data, const User& user);
    void showRules();

    // Administrator funksiyalari
    void adminManage(AppData& data, const User& admin);
    void showOccupancy(const AppData& data);
}

#endif
