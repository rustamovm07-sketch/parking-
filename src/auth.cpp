#include "auth.h"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>

#include "menu.h"

using ui::tr;

namespace {

const char* PASSWORD_SALT = "ParkingSystem#2026";

// Standart administrator hisobi (README.md da ko'rsatilgan)
const std::string DEFAULT_ADMIN_LOGIN    = "admin";
const std::string DEFAULT_ADMIN_PASSWORD = "Admin2026";

// Ro'yxatdan o'tishda olib bo'lmaydigan loginlar
const std::vector<std::string> RESERVED_LOGINS = {"admin", "administrator", "root", "system", "moderator"};

std::string toLower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string normalizePhone(const std::string& phone) {
    std::string out;
    for (char c : phone) {
        if (c != ' ' && c != '-' && c != '(' && c != ')') out += c;
    }
    return out;
}

bool isReserved(const std::string& login) {
    return std::find(RESERVED_LOGINS.begin(), RESERVED_LOGINS.end(), login) != RESERVED_LOGINS.end();
}

void cancelled() {
    ui::info(tr("cancelled"));
    ui::pause();
}

// Yangi parol va uning tasdig'ini so'raydi. "0" - bekor qilish.
bool askNewPassword(const std::string& prompt, std::string& out) {
    while (true) {
        std::string pass = ui::readLine(prompt);
        if (pass == "0") return false;
        if (!auth::isValidPassword(pass)) {
            ui::error(tr("err_password"));
            continue;
        }
        std::string again = ui::readLine(tr("ask_password_again"));
        if (again != pass) {
            ui::error(tr("err_password_mismatch"));
            continue;
        }
        out = pass;
        return true;
    }
}

bool askPhone(std::string& out) {
    std::string phone;
    if (!ui::readValidated(tr("ask_phone"), auth::isValidPhone, tr("err_phone"), phone)) return false;
    out = normalizePhone(phone);
    return true;
}

bool askEmail(std::string& out) {
    std::string email;
    if (!ui::readValidated(tr("ask_email"), auth::isValidEmail, tr("err_email"), email)) return false;
    out = toLower(email);
    return true;
}

int countBookings(const AppData& data, const std::string& login) {
    int n = 0;
    for (const auto& p : data.places) {
        if (p.busy && p.bookedBy == login) ++n;
    }
    return n;
}

// Ism / telefon / email (va admin uchun parol) tahrirlash menyusi
void editUserMenu(AppData& data, int index, bool allowPasswordChange) {
    while (true) {
        std::vector<std::string> options = {tr("f_fullname"), tr("f_phone"), tr("f_email")};
        if (allowPasswordChange) options.push_back(tr("f_password"));

        auth::showProfile(data.users[index]);
        int choice = ui::menuChoice(tr("update_title"), options, tr("back"));
        if (choice == 0) return;

        User& u = data.users[index];
        ui::info(tr("hint_cancel"));
        std::string value;
        bool changed = false;

        switch (choice) {
            case 1:
                ui::info(tr("current_value") + ": " + u.fullName);
                if (ui::readValidated(tr("new_value"), auth::isValidFullName, tr("err_fullname"), value)) {
                    u.fullName = value;
                    changed = true;
                }
                break;
            case 2:
                ui::info(tr("current_value") + ": " + u.phone);
                if (askPhone(value)) {
                    u.phone = value;
                    changed = true;
                }
                break;
            case 3:
                ui::info(tr("current_value") + ": " + u.email);
                if (askEmail(value)) {
                    u.email = value;
                    changed = true;
                }
                break;
            case 4:
                if (askNewPassword(tr("ask_new_password"), value)) {
                    u.passwordHash = auth::hashPassword(u.login, value);
                    changed = true;
                }
                break;
        }

        if (changed) {
            storage::saveUsers(data);
            ui::success(tr("updated_ok"));
        } else {
            ui::info(tr("cancelled"));
        }
        ui::pause();
    }
}

} // namespace

// ---------- Parol xeshi ----------

std::string auth::hashPassword(const std::string& login, const std::string& password) {
    // Tuzli (salt) FNV-1a 64-bit, 1000 marta takrorlanadi.
    // O'quv loyihasi uchun sodda namuna: parol faylda ochiq ko'rinishda saqlanmaydi.
    const std::string input = std::string(PASSWORD_SALT) + ":" + toLower(login) + ":" + password;
    unsigned long long h = 1469598103934665603ULL;
    for (int round = 0; round < 1000; ++round) {
        for (unsigned char c : input) {
            h ^= c;
            h *= 1099511628211ULL;
        }
        h ^= static_cast<unsigned long long>(round);
    }
    std::ostringstream os;
    os << std::hex << std::setw(16) << std::setfill('0') << h;
    return os.str();
}

// ---------- Tekshiruvlar ----------

bool auth::isValidFullName(const std::string& value) {
    if (value.size() < 3 || value.size() > 60) return false;
    bool hasLetter = false;
    for (unsigned char c : value) {
        if (std::isdigit(c)) return false;
        if (std::isalpha(c) || c >= 0x80) hasLetter = true;
    }
    return hasLetter;
}

bool auth::isValidPhone(const std::string& value) {
    std::string p = normalizePhone(value);
    if (!p.empty() && p[0] == '+') p = p.substr(1);
    if (p.size() < 9 || p.size() > 15) return false;
    return std::all_of(p.begin(), p.end(), [](unsigned char c) { return std::isdigit(c); });
}

bool auth::isValidEmail(const std::string& value) {
    if (value.size() < 5 || value.size() > 60) return false;
    if (value.find(' ') != std::string::npos) return false;
    auto at = value.find('@');
    if (at == std::string::npos || at == 0 || value.find('@', at + 1) != std::string::npos) return false;
    auto dot = value.find('.', at + 1);
    return dot != std::string::npos && dot > at + 1 && dot + 1 < value.size() && value.back() != '.';
}

bool auth::isValidLogin(const std::string& value) {
    if (value.size() < 3 || value.size() > 20) return false;
    if (!std::isalpha(static_cast<unsigned char>(value[0]))) return false;
    for (unsigned char c : value) {
        if (!(std::isalnum(c) || c == '_' || c == '.')) return false;
    }
    return true;
}

bool auth::isValidPassword(const std::string& value) {
    if (value.size() < 6 || value.size() > 32) return false;
    bool letter = false, digit = false;
    for (unsigned char c : value) {
        if (std::isspace(c)) return false;
        if (std::isalpha(c)) letter = true;
        if (std::isdigit(c)) digit = true;
    }
    return letter && digit;
}

// ---------- Qidiruv ----------

int auth::findUserByLogin(const AppData& data, const std::string& login) {
    const std::string key = toLower(login);
    for (std::size_t i = 0; i < data.users.size(); ++i) {
        if (data.users[i].login == key) return static_cast<int>(i);
    }
    return -1;
}

int auth::findUserById(const AppData& data, int id) {
    for (std::size_t i = 0; i < data.users.size(); ++i) {
        if (data.users[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

// ---------- Administrator ----------

void auth::ensureDefaultAdmin(AppData& data) {
    for (const auto& u : data.users) {
        if (u.role == Role::Admin) return;
    }
    if (findUserByLogin(data, DEFAULT_ADMIN_LOGIN) != -1) return;  // login boshqa hisobda band

    User admin;
    admin.id = storage::nextId(data.users);
    admin.fullName = "Tizim Administratori";
    admin.phone = "+998900000000";
    admin.email = "admin@parking.local";
    admin.login = DEFAULT_ADMIN_LOGIN;
    admin.passwordHash = hashPassword(DEFAULT_ADMIN_LOGIN, DEFAULT_ADMIN_PASSWORD);
    admin.role = Role::Admin;
    data.users.push_back(admin);
    storage::saveUsers(data);
}

// ---------- Ro'yxatdan o'tish ----------

void auth::registerUser(AppData& data) {
    ui::header(tr("register_title"));
    ui::info(tr("hint_cancel"));

    User u;
    if (!ui::readValidated(tr("ask_fullname"), isValidFullName, tr("err_fullname"), u.fullName)) {
        cancelled();
        return;
    }
    if (!askPhone(u.phone) || !askEmail(u.email)) {
        cancelled();
        return;
    }

    while (true) {
        std::string login = toLower(ui::readLine(tr("ask_login")));
        if (login == "0") {
            cancelled();
            return;
        }
        if (!isValidLogin(login)) {
            ui::error(tr("err_login_format"));
        } else if (isReserved(login)) {
            ui::error(tr("err_login_reserved"));
        } else if (findUserByLogin(data, login) != -1) {
            ui::error(tr("err_login_taken"));
        } else {
            u.login = login;
            break;
        }
    }

    std::string password;
    if (!askNewPassword(tr("ask_password"), password)) {
        cancelled();
        return;
    }

    u.id = storage::nextId(data.users);
    u.passwordHash = hashPassword(u.login, password);
    u.role = Role::User;  // Ro'yxatdan o'tishda har doim oddiy foydalanuvchi roli beriladi

    data.users.push_back(u);
    storage::saveUsers(data);
    ui::success(tr("register_ok"));
    ui::pause();
}

// ---------- Kirish ----------

int auth::login(const AppData& data) {
    ui::header(tr("login_title"));
    ui::info(tr("hint_cancel"));

    const int maxAttempts = 3;
    for (int attempt = 1; attempt <= maxAttempts; ++attempt) {
        std::string login = toLower(ui::readLine(tr("ask_login")));
        if (login == "0") return -1;
        std::string password = ui::readLine(tr("ask_password"));

        int index = findUserByLogin(data, login);
        if (index != -1 && data.users[index].passwordHash == hashPassword(login, password)) {
            ui::success(tr("login_ok") + data.users[index].fullName + "!");
            return index;
        }
        ui::error(tr("err_credentials") + " (" + std::to_string(attempt) + "/" +
                  std::to_string(maxAttempts) + ")");
    }
    ui::error(tr("err_too_many_attempts"));
    ui::pause();
    return -1;
}

// ---------- Parolni tiklash ----------

void auth::resetPassword(AppData& data) {
    ui::header(tr("reset_title"));
    ui::info(tr("reset_hint"));
    ui::info(tr("hint_cancel"));

    std::string login = toLower(ui::readLine(tr("ask_login")));
    if (login == "0") {
        cancelled();
        return;
    }
    std::string phone = normalizePhone(ui::readLine(tr("ask_phone")));
    std::string email = toLower(ui::readLine(tr("ask_email")));

    // Administrator parolini ommaviy tiklash shakli orqali o'zgartirib bo'lmaydi
    int index = findUserByLogin(data, login);
    if (index == -1 || data.users[index].role == Role::Admin ||
        data.users[index].phone != phone || data.users[index].email != email) {
        ui::error(tr("err_reset_verify"));
        ui::pause();
        return;
    }

    std::string password;
    if (!askNewPassword(tr("ask_new_password"), password)) {
        cancelled();
        return;
    }
    data.users[index].passwordHash = hashPassword(login, password);
    storage::saveUsers(data);
    ui::success(tr("reset_ok"));
    ui::pause();
}

// ---------- Profil ----------

void auth::showProfile(const User& user) {
    ui::header(tr("profile_title"));
    std::cout << "  " << ui::pad(tr("f_id"), 16) << ": " << user.id << "\n"
              << "  " << ui::pad(tr("f_fullname"), 16) << ": " << user.fullName << "\n"
              << "  " << ui::pad(tr("f_phone"), 16) << ": " << user.phone << "\n"
              << "  " << ui::pad(tr("f_email"), 16) << ": " << user.email << "\n"
              << "  " << ui::pad(tr("f_login"), 16) << ": " << user.login << "\n"
              << "  " << ui::pad(tr("f_role"), 16) << ": "
              << (user.role == Role::Admin ? tr("role_admin") : tr("role_user")) << "\n";
}

void auth::updateProfile(AppData& data, int userIndex) {
    editUserMenu(data, userIndex, false);
}

// ---------- Administrator: foydalanuvchilar ----------

void auth::listUsers(const AppData& data) {
    ui::header(tr("users_title"));
    if (data.users.empty()) {
        ui::info(tr("no_users"));
        return;
    }
    std::cout << "  " << ui::pad("ID", 5) << ui::pad(tr("f_login"), 15) << ui::pad(tr("f_fullname"), 26)
              << ui::pad(tr("f_phone"), 16) << ui::pad(tr("f_email"), 26) << ui::pad(tr("f_role"), 16)
              << tr("col_bookings") << "\n";
    std::cout << "  " << std::string(112, '-') << "\n";
    for (const auto& u : data.users) {
        std::cout << "  " << ui::pad(std::to_string(u.id), 5) << ui::pad(u.login, 15)
                  << ui::pad(u.fullName, 26) << ui::pad(u.phone, 16) << ui::pad(u.email, 26)
                  << ui::pad(u.role == Role::Admin ? tr("role_admin") : tr("role_user"), 16)
                  << countBookings(data, u.login) << "\n";
    }
    std::cout << "  " << tr("total") << ": " << data.users.size() << "\n";
}

void auth::adminManageUser(AppData& data) {
    while (true) {
        listUsers(data);
        int id = ui::readInt(tr("ask_user_id"), 0, 1000000);
        if (id == 0) return;
        int index = findUserById(data, id);
        if (index == -1) {
            ui::error(tr("err_user_not_found"));
            ui::pause();
            continue;
        }
        editUserMenu(data, index, true);
    }
}
