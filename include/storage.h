#ifndef STORAGE_H
#define STORAGE_H

#include <string>
#include <vector>

// Hisob roli: oddiy foydalanuvchi yoki administrator
enum class Role { User, Admin };

// Ma'lumot bo'limlari (xizmatlar, reklamalar, aksiyalar)
enum class Category { Services, Ads, Promotions };

struct User {
    int id = 0;
    std::string fullName;
    std::string phone;
    std::string email;
    std::string login;
    std::string passwordHash;
    Role role = Role::User;
};

struct ParkingPlace {
    int id = 0;
    std::string address;
    double price = 0.0;      // so'm / soat
    bool busy = false;       // false = "bo'sh", true = "band"
    std::string bookedBy;    // band qilgan foydalanuvchi logini
    long long bookedAt = 0;  // band qilingan vaqt (epoch, soniya)
};

struct InfoItem {
    int id = 0;
    std::string title;
    std::string description;
    std::string extra;       // xizmat: narx, reklama: aloqa, aksiya: muddat
};

struct AppData {
    std::vector<User> users;
    std::vector<ParkingPlace> places;
    std::vector<InfoItem> services;
    std::vector<InfoItem> ads;
    std::vector<InfoItem> promotions;
    int language = 0;        // 0 - O'zbekcha, 1 - Русский, 2 - English
};

namespace storage {
    // Barcha ma'lumotlarni data/ papkasidan yuklaydi (fayl bo'lmasa namunaviy ma'lumot yaratadi)
    void loadAll(AppData& data);
    void saveAll(const AppData& data);

    void saveUsers(const AppData& data);
    void savePlaces(const AppData& data);
    void saveItems(const AppData& data, Category category);
    void saveSettings(const AppData& data);

    std::vector<InfoItem>& items(AppData& data, Category category);
    const std::vector<InfoItem>& items(const AppData& data, Category category);

    // Ro'yxatdagi eng katta ID + 1
    template <typename T>
    int nextId(const std::vector<T>& list) {
        int maxId = 0;
        for (const auto& x : list) {
            if (x.id > maxId) maxId = x.id;
        }
        return maxId + 1;
    }
}

#endif
