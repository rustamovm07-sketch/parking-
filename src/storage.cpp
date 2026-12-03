#include "storage.h"

#include <fstream>
#include <iostream>
#include <sstream>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

namespace {

const std::string DATA_DIR        = "data/";
const std::string USERS_FILE      = DATA_DIR + "users.txt";
const std::string PLACES_FILE     = DATA_DIR + "parking_places.txt";
const std::string SERVICES_FILE   = DATA_DIR + "services.txt";
const std::string ADS_FILE        = DATA_DIR + "ads.txt";
const std::string PROMOTIONS_FILE = DATA_DIR + "promotions.txt";
const std::string SETTINGS_FILE   = DATA_DIR + "settings.txt";

void ensureDataDir() {
#ifdef _WIN32
    _mkdir("data");
#else
    mkdir("data", 0755);
#endif
}

std::vector<std::string> split(const std::string& line, char sep = '|') {
    std::vector<std::string> parts;
    std::string part;
    std::stringstream ss(line);
    while (std::getline(ss, part, sep)) parts.push_back(part);
    if (!line.empty() && line.back() == sep) parts.push_back("");
    return parts;
}

// Faylni qatorlarga o'qiydi. '#' bilan boshlangan va bo'sh qatorlar o'tkazib yuboriladi.
bool readLines(const std::string& path, std::vector<std::string>& out) {
    std::ifstream in(path);
    if (!in) return false;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        out.push_back(line);
    }
    return true;
}

void writeLines(const std::string& path, const std::string& headerLine,
                const std::vector<std::string>& lines) {
    std::ofstream out(path, std::ios::trunc);
    if (!out) {
        std::cerr << "  [!] File write error: " << path << "\n";
        return;
    }
    out << headerLine << "\n";
    for (const auto& l : lines) out << l << "\n";
}

bool toInt(const std::string& s, int& v) {
    try {
        std::size_t pos = 0;
        v = std::stoi(s, &pos);
        return pos == s.size();
    } catch (...) {
        return false;
    }
}

bool toLongLong(const std::string& s, long long& v) {
    try {
        std::size_t pos = 0;
        v = std::stoll(s, &pos);
        return pos == s.size();
    } catch (...) {
        return false;
    }
}

bool toDouble(const std::string& s, double& v) {
    try {
        std::size_t pos = 0;
        v = std::stod(s, &pos);
        return pos == s.size();
    } catch (...) {
        return false;
    }
}

std::string formatPrice(double price) {
    std::ostringstream os;
    os << static_cast<long long>(price + 0.5);
    return os.str();
}

// ---------- Namunaviy (standart) ma'lumotlar ----------

std::vector<ParkingPlace> defaultPlaces() {
    std::vector<ParkingPlace> list;
    auto add = [&](int id, const std::string& address, double price) {
        ParkingPlace p;
        p.id = id;
        p.address = address;
        p.price = price;
        list.push_back(p);
    };
    add(1, "Toshkent, Amir Temur ko'chasi 15, A-1", 5000);
    add(2, "Toshkent, Amir Temur ko'chasi 15, A-2", 5000);
    add(3, "Toshkent, Amir Temur ko'chasi 15, A-3", 6000);
    add(4, "Toshkent, Mustaqillik shoh ko'chasi 7, B-1", 7000);
    add(5, "Toshkent, Mustaqillik shoh ko'chasi 7, B-2", 7000);
    add(6, "Toshkent, Bobur ko'chasi 22, C-1 (yopiq)", 10000);
    add(7, "Toshkent, Bobur ko'chasi 22, C-2 (yopiq)", 10000);
    add(8, "Toshkent, Chilonzor 9-kvartal, D-1", 4000);
    return list;
}

std::vector<InfoItem> defaultServices() {
    return {
        {1, "Avtomoyka", "Kuzov va salonni to'liq yuvish, quritish va polirovka", "60 000 so'm"},
        {2, "Restoran \"Yo'l bo'yi\"", "Milliy va Yevropa taomlari, parking mijozlariga 10% chegirma", "o'rtacha chek 80 000 so'm"},
        {3, "Lounge bar", "Issiq va salqin ichimliklar, yengil gazaklar", "30 000 so'mdan"},
        {4, "Avtotexnik xizmat", "Kompyuter diagnostikasi, moy almashtirish, tormoz tizimi", "100 000 so'mdan"},
        {5, "Shinomontaj", "G'ildirak almashtirish, balansirovka, shinalarni damlash", "40 000 so'mdan"},
    };
}

std::vector<InfoItem> defaultAds() {
    return {
        {1, "Avto ehtiyot qismlar do'koni", "Original va sifatli ehtiyot qismlar, kafolat bilan", "+998 90 000 00 01"},
        {2, "Avtosug'urta xizmati", "OSAGO va KASKO polislarini 10 daqiqada rasmiylashtirish", "+998 90 000 00 02"},
        {3, "Haydovchilik maktabi", "B toifali kurslar, tajribali instruktorlar", "+998 90 000 00 03"},
    };
}

std::vector<InfoItem> defaultPromotions() {
    return {
        {1, "Birinchi soat bepul", "Yangi ro'yxatdan o'tgan foydalanuvchilar uchun birinchi soat bepul", "31.12.2026 gacha"},
        {2, "Moyka + parking", "Parking joyini band qilganlarga avtomoykada 20% chegirma", "31.01.2027 gacha"},
        {3, "Tungi tarif", "22:00 dan 07:00 gacha parking narxi 50% arzon", "doimiy"},
    };
}

// ---------- Yuklash ----------

void loadUsers(AppData& data) {
    std::vector<std::string> lines;
    if (!readLines(USERS_FILE, lines)) return;
    for (const auto& line : lines) {
        auto f = split(line);
        if (f.size() != 7) continue;
        User u;
        if (!toInt(f[0], u.id)) continue;
        u.fullName = f[1];
        u.phone = f[2];
        u.email = f[3];
        u.login = f[4];
        u.passwordHash = f[5];
        u.role = (f[6] == "admin") ? Role::Admin : Role::User;
        data.users.push_back(u);
    }
}

void loadPlaces(AppData& data) {
    std::vector<std::string> lines;
    if (!readLines(PLACES_FILE, lines)) {
        data.places = defaultPlaces();
        storage::savePlaces(data);
        return;
    }
    for (const auto& line : lines) {
        auto f = split(line);
        if (f.size() != 6) continue;
        ParkingPlace p;
        if (!toInt(f[0], p.id) || !toDouble(f[2], p.price)) continue;
        p.address = f[1];
        p.busy = (f[3] == "band");
        if (p.busy) {
            p.bookedBy = f[4];
            if (!toLongLong(f[5], p.bookedAt)) p.bookedAt = 0;
        }
        data.places.push_back(p);
    }
}

void loadItems(const std::string& path, std::vector<InfoItem>& list,
               std::vector<InfoItem> (*defaults)(), AppData& data, Category category) {
    std::vector<std::string> lines;
    if (!readLines(path, lines)) {
        list = defaults();
        storage::saveItems(data, category);
        return;
    }
    for (const auto& line : lines) {
        auto f = split(line);
        if (f.size() != 4) continue;
        InfoItem it;
        if (!toInt(f[0], it.id)) continue;
        it.title = f[1];
        it.description = f[2];
        it.extra = f[3];
        list.push_back(it);
    }
}

void loadSettings(AppData& data) {
    std::vector<std::string> lines;
    if (!readLines(SETTINGS_FILE, lines)) return;
    for (const auto& line : lines) {
        auto pos = line.find('=');
        if (pos == std::string::npos) continue;
        if (line.substr(0, pos) == "language") {
            int lang = 0;
            if (toInt(line.substr(pos + 1), lang) && lang >= 0 && lang <= 2) data.language = lang;
        }
    }
}

std::string itemsPath(Category c) {
    switch (c) {
        case Category::Services:   return SERVICES_FILE;
        case Category::Ads:        return ADS_FILE;
        case Category::Promotions: return PROMOTIONS_FILE;
    }
    return SERVICES_FILE;
}

std::string itemsHeader(Category c) {
    switch (c) {
        case Category::Services:   return "# id|nomi|tavsif|narx";
        case Category::Ads:        return "# id|sarlavha|matn|aloqa";
        case Category::Promotions: return "# id|nomi|tavsif|muddat";
    }
    return "#";
}

} // namespace

// ---------- Ochiq funksiyalar ----------

std::vector<InfoItem>& storage::items(AppData& data, Category category) {
    switch (category) {
        case Category::Services:   return data.services;
        case Category::Ads:        return data.ads;
        case Category::Promotions: return data.promotions;
    }
    return data.services;
}

const std::vector<InfoItem>& storage::items(const AppData& data, Category category) {
    switch (category) {
        case Category::Services:   return data.services;
        case Category::Ads:        return data.ads;
        case Category::Promotions: return data.promotions;
    }
    return data.services;
}

void storage::loadAll(AppData& data) {
    ensureDataDir();
    loadSettings(data);
    loadUsers(data);
    loadPlaces(data);
    loadItems(SERVICES_FILE, data.services, defaultServices, data, Category::Services);
    loadItems(ADS_FILE, data.ads, defaultAds, data, Category::Ads);
    loadItems(PROMOTIONS_FILE, data.promotions, defaultPromotions, data, Category::Promotions);
}

void storage::saveUsers(const AppData& data) {
    std::vector<std::string> lines;
    for (const auto& u : data.users) {
        lines.push_back(std::to_string(u.id) + "|" + u.fullName + "|" + u.phone + "|" + u.email +
                        "|" + u.login + "|" + u.passwordHash + "|" +
                        (u.role == Role::Admin ? "admin" : "user"));
    }
    writeLines(USERS_FILE, "# id|ism_familiya|telefon|email|login|parol_xeshi|rol", lines);
}

void storage::savePlaces(const AppData& data) {
    std::vector<std::string> lines;
    for (const auto& p : data.places) {
        lines.push_back(std::to_string(p.id) + "|" + p.address + "|" + formatPrice(p.price) + "|" +
                        (p.busy ? "band" : "bosh") + "|" + (p.busy ? p.bookedBy : "-") + "|" +
                        std::to_string(p.busy ? p.bookedAt : 0));
    }
    writeLines(PLACES_FILE, "# id|manzil|narx_som_soat|holat(bosh/band)|band_qilgan_login|band_vaqti", lines);
}

void storage::saveItems(const AppData& data, Category category) {
    std::vector<std::string> lines;
    for (const auto& it : items(data, category)) {
        lines.push_back(std::to_string(it.id) + "|" + it.title + "|" + it.description + "|" + it.extra);
    }
    writeLines(itemsPath(category), itemsHeader(category), lines);
}

void storage::saveSettings(const AppData& data) {
    writeLines(SETTINGS_FILE, "# 0 - O'zbekcha, 1 - Russkiy, 2 - English",
               {"language=" + std::to_string(data.language)});
}

void storage::saveAll(const AppData& data) {
    saveUsers(data);
    savePlaces(data);
    saveItems(data, Category::Services);
    saveItems(data, Category::Ads);
    saveItems(data, Category::Promotions);
    saveSettings(data);
}
