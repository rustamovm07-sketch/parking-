#ifndef AUTH_H
#define AUTH_H

#include <string>

#include "storage.h"

namespace auth {
    // Parol xeshi (o'quv maqsadidagi sodda tuzli FNV-1a; parol ochiq saqlanmaydi)
    std::string hashPassword(const std::string& login, const std::string& password);

    bool isValidFullName(const std::string& value);
    bool isValidPhone(const std::string& value);
    bool isValidEmail(const std::string& value);
    bool isValidLogin(const std::string& value);
    bool isValidPassword(const std::string& value);

    int findUserByLogin(const AppData& data, const std::string& login);
    int findUserById(const AppData& data, int id);

    // Administrator hisobi yo'q bo'lsa, standart admin hisobini yaratadi
    void ensureDefaultAdmin(AppData& data);

    void registerUser(AppData& data);
    int login(const AppData& data);   // muvaffaqiyatli bo'lsa foydalanuvchi indeksi, aks holda -1
    void resetPassword(AppData& data);

    void showProfile(const User& user);
    void updateProfile(AppData& data, int userIndex);

    // Faqat administrator uchun
    void listUsers(const AppData& data);
    void adminManageUser(AppData& data);
}

#endif
