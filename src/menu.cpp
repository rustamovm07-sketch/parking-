#include "menu.h"

#include <array>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <unordered_map>

#include "auth.h"
#include "parking.h"
#include "services.h"

using ui::tr;

namespace {

int currentLanguage = ui::UZ;

using Texts = std::array<const char*, 3>;  // {O'zbekcha, Русский, English}

const std::unordered_map<std::string, Texts>& translations() {
    static const std::unordered_map<std::string, Texts> table = {
        // ---------- Umumiy ----------
        {"main_title",   {"PARKING TIZIMI — ASOSIY MENYU", "СИСТЕМА ПАРКОВКИ — ГЛАВНОЕ МЕНЮ", "PARKING SYSTEM — MAIN MENU"}},
        {"m_language",   {"Tilni tanlash", "Выбор языка", "Choose language"}},
        {"m_login",      {"Kirish", "Вход", "Log in"}},
        {"m_register",   {"Ro‘yxatdan o‘tish", "Регистрация", "Register"}},
        {"m_reset",      {"Parolni tiklash", "Восстановление пароля", "Reset password"}},
        {"m_parking",    {"Parking", "Парковка", "Parking"}},
        {"m_services",   {"Xizmatlar", "Услуги", "Services"}},
        {"m_ads",        {"Reklamalar", "Реклама", "Advertisements"}},
        {"m_promotions", {"Aksiyalar", "Акции", "Promotions"}},
        {"m_about",      {"Tizim haqida", "О системе", "About the system"}},
        {"m_exit",       {"Chiqish", "Выход", "Exit"}},
        {"back",         {"Orqaga", "Назад", "Back"}},
        {"logout",       {"Hisobdan chiqish", "Выйти из аккаунта", "Log out"}},
        {"choice",       {"Tanlovingiz", "Ваш выбор", "Your choice"}},
        {"err_choice",   {"Noto‘g‘ri tanlov. Menyudagi raqamlardan birini kiriting.",
                          "Неверный выбор. Введите один из номеров меню.",
                          "Invalid choice. Enter one of the menu numbers."}},
        {"err_number",   {"Noto‘g‘ri qiymat. Ruxsat etilgan oraliqdagi son kiriting",
                          "Неверное значение. Введите число из допустимого диапазона",
                          "Invalid value. Enter a number in the allowed range"}},
        {"press_enter",  {"Davom etish uchun Enter bosing", "Нажмите Enter для продолжения", "Press Enter to continue"}},
        {"yes",          {"ha", "да", "yes"}},
        {"no",           {"yo‘q", "нет", "no"}},
        {"confirm_exit", {"Dasturdan chiqishni xohlaysizmi?", "Вы действительно хотите выйти?", "Do you really want to exit?"}},
        {"goodbye",      {"Xayr! Barcha ma’lumotlar saqlandi.", "До свидания! Все данные сохранены.", "Goodbye! All data has been saved."}},
        {"lang_title",   {"TILNI TANLANG", "ВЫБЕРИТЕ ЯЗЫК", "CHOOSE LANGUAGE"}},
        {"lang_changed", {"Til o‘zgartirildi.", "Язык изменён.", "Language changed."}},
        {"hint_cancel",  {"Bekor qilish uchun istalgan bosqichda 0 kiriting.",
                          "Для отмены введите 0 на любом шаге.",
                          "Enter 0 at any step to cancel."}},
        {"cancelled",    {"Amal bekor qilindi.", "Действие отменено.", "Action cancelled."}},
        {"total",        {"Jami", "Всего", "Total"}},
        {"current_value",{"Joriy qiymat", "Текущее значение", "Current value"}},
        {"new_value",    {"Yangi qiymat", "Новое значение", "New value"}},
        {"updated_ok",   {"Ma’lumotlar yangilandi.", "Данные обновлены.", "Data updated."}},
        {"confirm_delete",{"Haqiqatan ham o‘chirmoqchimisiz?", "Вы действительно хотите удалить?", "Are you sure you want to delete?"}},
        {"deleted_ok",   {"Muvaffaqiyatli o‘chirildi.", "Успешно удалено.", "Deleted successfully."}},
        {"manage",       {"Boshqarish", "Управление", "Manage"}},
        {"a_list",       {"Ro‘yxatni ko‘rish", "Просмотр списка", "View list"}},
        {"a_add",        {"Qo‘shish", "Добавить", "Add"}},
        {"a_edit",       {"Tahrirlash", "Редактировать", "Edit"}},
        {"a_delete",     {"O‘chirish", "Удалить", "Delete"}},

        // ---------- Ro'yxatdan o'tish / kirish ----------
        {"register_title",     {"RO‘YXATDAN O‘TISH", "РЕГИСТРАЦИЯ", "REGISTRATION"}},
        {"ask_fullname",       {"Ism-familiya", "Имя и фамилия", "Full name"}},
        {"ask_phone",          {"Telefon raqami (masalan, +998901234567)", "Номер телефона (например, +998901234567)", "Phone number (e.g. +998901234567)"}},
        {"ask_email",          {"Email", "Email", "Email"}},
        {"ask_login",          {"Login", "Логин", "Login"}},
        {"ask_password",       {"Parol", "Пароль", "Password"}},
        {"ask_new_password",   {"Yangi parol", "Новый пароль", "New password"}},
        {"ask_password_again", {"Parolni takrorlang", "Повторите пароль", "Repeat password"}},
        {"err_fullname",       {"Ism-familiya 3–60 belgidan iborat bo‘lib, raqamsiz bo‘lishi kerak.",
                                "Имя и фамилия: 3–60 символов, без цифр.",
                                "Full name must be 3–60 characters without digits."}},
        {"err_phone",          {"Telefon raqami noto‘g‘ri: 9–15 ta raqam, boshida + bo‘lishi mumkin.",
                                "Неверный номер: 9–15 цифр, в начале может быть +.",
                                "Invalid phone: 9–15 digits, may start with +."}},
        {"err_email",          {"Email noto‘g‘ri formatda (masalan, name@example.com).",
                                "Неверный формат email (например, name@example.com).",
                                "Invalid email format (e.g. name@example.com)."}},
        {"err_login_format",   {"Login: 3–20 belgi, lotin harflari, raqamlar, '_' yoki '.', harf bilan boshlanadi.",
                                "Логин: 3–20 символов, латинские буквы, цифры, '_' или '.', начинается с буквы.",
                                "Login: 3–20 characters, Latin letters, digits, '_' or '.', must start with a letter."}},
        {"err_login_reserved", {"Bu login tizim uchun ajratilgan. Boshqa login tanlang.",
                                "Этот логин зарезервирован системой. Выберите другой.",
                                "This login is reserved by the system. Choose another one."}},
        {"err_login_taken",    {"Bu login allaqachon mavjud. Boshqa login tanlang.",
                                "Такой логин уже существует. Выберите другой.",
                                "This login already exists. Choose another one."}},
        {"err_password",       {"Parol 6–32 belgi, kamida bitta harf va bitta raqam, bo‘sh joysiz bo‘lishi kerak.",
                                "Пароль: 6–32 символа, минимум одна буква и одна цифра, без пробелов.",
                                "Password: 6–32 characters, at least one letter and one digit, no spaces."}},
        {"err_password_mismatch", {"Parollar mos kelmadi.", "Пароли не совпадают.", "Passwords do not match."}},
        {"register_ok",        {"Hisob yaratildi! Endi tizimga kirishingiz mumkin.",
                                "Аккаунт создан! Теперь вы можете войти.",
                                "Account created! You can now log in."}},
        {"login_title",        {"TIZIMGA KIRISH", "ВХОД В СИСТЕМУ", "LOG IN"}},
        {"login_ok",           {"Xush kelibsiz, ", "Добро пожаловать, ", "Welcome, "}},
        {"err_credentials",    {"Login yoki parol noto‘g‘ri.", "Неверный логин или пароль.", "Wrong login or password."}},
        {"err_too_many_attempts", {"Urinishlar soni tugadi. Asosiy menyuga qaytildi.",
                                   "Попытки исчерпаны. Возврат в главное меню.",
                                   "Too many attempts. Returning to the main menu."}},
        {"reset_title",        {"PAROLNI TIKLASH", "ВОССТАНОВЛЕНИЕ ПАРОЛЯ", "RESET PASSWORD"}},
        {"reset_hint",         {"Shaxsingizni tasdiqlash uchun login, telefon va emailni kiriting.",
                                "Для подтверждения личности введите логин, телефон и email.",
                                "Enter your login, phone and email to verify your identity."}},
        {"err_reset_verify",   {"Kiritilgan ma’lumotlar hisobga mos kelmadi.",
                                "Введённые данные не совпадают с данными аккаунта.",
                                "The entered data does not match the account."}},
        {"reset_ok",           {"Parol muvaffaqiyatli yangilandi.", "Пароль успешно обновлён.", "Password updated successfully."}},

        // ---------- Profil va foydalanuvchilar ----------
        {"profile_title",  {"SHAXSIY MA’LUMOTLAR", "ЛИЧНЫЕ ДАННЫЕ", "PERSONAL INFORMATION"}},
        {"f_id",           {"ID", "ID", "ID"}},
        {"f_fullname",     {"Ism-familiya", "Имя и фамилия", "Full name"}},
        {"f_phone",        {"Telefon", "Телефон", "Phone"}},
        {"f_email",        {"Email", "Email", "Email"}},
        {"f_login",        {"Login", "Логин", "Login"}},
        {"f_role",         {"Rol", "Роль", "Role"}},
        {"f_password",     {"Yangi parol o‘rnatish", "Установить новый пароль", "Set a new password"}},
        {"role_user",      {"Foydalanuvchi", "Пользователь", "User"}},
        {"role_admin",     {"Administrator", "Администратор", "Administrator"}},
        {"update_title",   {"MA’LUMOTLARNI YANGILASH", "ОБНОВЛЕНИЕ ДАННЫХ", "UPDATE INFORMATION"}},
        {"users_title",    {"BARCHA FOYDALANUVCHILAR", "ВСЕ ПОЛЬЗОВАТЕЛИ", "ALL USERS"}},
        {"no_users",       {"Foydalanuvchilar yo‘q.", "Пользователей нет.", "No users."}},
        {"col_bookings",   {"Bandlar", "Брони", "Bookings"}},
        {"ask_user_id",    {"Foydalanuvchi ID (0 — orqaga)", "ID пользователя (0 — назад)", "User ID (0 — back)"}},
        {"err_user_not_found", {"Bunday ID li foydalanuvchi topilmadi.", "Пользователь с таким ID не найден.", "No user with this ID."}},

        // ---------- Kabinetlar ----------
        {"user_cabinet",   {"PERSONAL KABINET", "ЛИЧНЫЙ КАБИНЕТ", "PERSONAL CABINET"}},
        {"admin_cabinet",  {"ADMIN KABINET", "КАБИНЕТ АДМИНИСТРАТОРА", "ADMIN CABINET"}},
        {"uc_profile",     {"Shaxsiy ma’lumotlarim", "Мои личные данные", "My personal information"}},
        {"uc_update",      {"Ism, telefon yoki emailni yangilash", "Изменить имя, телефон или email", "Update name, phone or email"}},
        {"uc_book",        {"Parking joylari va band qilish", "Парковочные места и бронирование", "Parking places and booking"}},
        {"uc_my",          {"Mening band joylarim", "Мои забронированные места", "My bookings"}},
        {"uc_release",     {"Band joyni bo‘shatish", "Освободить место", "Release a place"}},
        {"uc_services",    {"Xizmatlar", "Услуги", "Services"}},
        {"uc_promotions",  {"Aksiyalar", "Акции", "Promotions"}},
        {"uc_rules",       {"Parking qoidalari", "Правила парковки", "Parking rules"}},
        {"ac_users",       {"Barcha foydalanuvchilar", "Все пользователи", "All users"}},
        {"ac_user_edit",   {"Foydalanuvchini ko‘rish / tahrirlash", "Просмотр / редактирование пользователя", "View / edit a user"}},
        {"ac_places",      {"Parking joylarini boshqarish", "Управление парковочными местами", "Manage parking places"}},
        {"ac_occupancy",   {"Bandlik holati", "Статус занятости", "Occupancy status"}},
        {"ac_services",    {"Xizmatlarni boshqarish", "Управление услугами", "Manage services"}},
        {"ac_ads",         {"Reklamalarni boshqarish", "Управление рекламой", "Manage advertisements"}},
        {"ac_promotions",  {"Aksiyalarni boshqarish", "Управление акциями", "Manage promotions"}},
        {"logout_ok",      {"Hisobdan chiqildi.", "Вы вышли из аккаунта.", "You have logged out."}},
        {"err_access_denied", {"Ruxsat yo‘q: bu bo‘lim faqat administrator uchun.",
                               "Доступ запрещён: раздел только для администратора.",
                               "Access denied: this section is for the administrator only."}},

        // ---------- Parking ----------
        {"places_title",   {"PARKING JOYLARI", "ПАРКОВОЧНЫЕ МЕСТА", "PARKING PLACES"}},
        {"col_address",    {"Manzil", "Адрес", "Address"}},
        {"col_price",      {"Narx", "Цена", "Price"}},
        {"col_status",     {"Holat", "Статус", "Status"}},
        {"col_booked_by",  {"Band qilgan", "Кем занято", "Booked by"}},
        {"col_booked_at",  {"Band vaqti", "Время брони", "Booked at"}},
        {"col_duration",   {"Davomiylik", "Длительность", "Duration"}},
        {"col_cost",       {"Hozirgi summa", "Текущая сумма", "Current cost"}},
        {"status_free",    {"bo‘sh", "свободно", "free"}},
        {"status_busy",    {"band", "занято", "busy"}},
        {"per_hour",       {"/soat", "/час", "/hour"}},
        {"currency",       {"so‘m", "сум", "UZS"}},
        {"hours",          {"soat", "ч", "h"}},
        {"minutes",        {"daq", "мин", "min"}},
        {"no_places",      {"Parking joylari hali qo‘shilmagan.", "Парковочные места ещё не добавлены.", "No parking places yet."}},
        {"no_free_places", {"Hozircha bo‘sh joy yo‘q.", "Свободных мест пока нет.", "There are no free places right now."}},
        {"guest_hint",     {"Joyni band qilish uchun tizimga kiring yoki ro‘yxatdan o‘ting.",
                            "Чтобы забронировать место, войдите или зарегистрируйтесь.",
                            "Log in or register to book a place."}},
        {"ask_book_id",    {"Band qilinadigan joy ID (0 — orqaga)", "ID места для брони (0 — назад)", "Place ID to book (0 — back)"}},
        {"err_place_not_found", {"Bunday ID li parking joyi topilmadi.", "Парковочное место с таким ID не найдено.", "No parking place with this ID."}},
        {"err_place_busy", {"Bu joy allaqachon band. Boshqa bo‘sh joyni tanlang.",
                            "Это место уже занято. Выберите другое свободное место.",
                            "This place is already busy. Choose another free place."}},
        {"err_already_yours", {"Bu joyni siz allaqachon band qilgansiz.", "Вы уже забронировали это место.", "You have already booked this place."}},
        {"confirm_book",   {"Joyni band qilishni tasdiqlaysizmi", "Подтверждаете бронирование места", "Confirm booking of place"}},
        {"book_ok",        {"Joy muvaffaqiyatli band qilindi!", "Место успешно забронировано!", "Place booked successfully!"}},
        {"my_title",       {"MENING BAND JOYLARIM", "МОИ ЗАБРОНИРОВАННЫЕ МЕСТА", "MY BOOKINGS"}},
        {"no_my_bookings", {"Sizda band qilingan joylar yo‘q.", "У вас нет забронированных мест.", "You have no booked places."}},
        {"cost_hint",      {"To‘lov har bir boshlangan soat uchun hisoblanadi (kamida 1 soat).",
                            "Оплата за каждый начатый час (минимум 1 час).",
                            "Each started hour is charged (minimum 1 hour)."}},
        {"ask_release_id", {"Bo‘shatiladigan joy ID (0 — orqaga)", "ID места для освобождения (0 — назад)", "Place ID to release (0 — back)"}},
        {"err_not_busy",   {"Bu joy band emas.", "Это место не занято.", "This place is not booked."}},
        {"err_not_yours",  {"Bu joyni siz band qilmagansiz. Faqat o‘zingiz band qilgan joyni bo‘shata olasiz.",
                            "Это место забронировано не вами. Можно освободить только своё место.",
                            "You did not book this place. You can release only your own places."}},
        {"confirm_release",{"Joyni bo‘shatishni tasdiqlaysizmi", "Подтверждаете освобождение места", "Confirm releasing place"}},
        {"release_ok",     {"Joy bo‘shatildi. To‘lov summasi", "Место освобождено. Сумма к оплате", "Place released. Amount to pay"}},
        {"admin_places_title", {"PARKING JOYLARINI BOSHQARISH", "УПРАВЛЕНИЕ ПАРКОВОЧНЫМИ МЕСТАМИ", "MANAGE PARKING PLACES"}},
        {"err_address",    {"Manzil 3–80 belgidan iborat bo‘lishi kerak.", "Адрес должен содержать 3–80 символов.", "Address must be 3–80 characters."}},
        {"ask_price",      {"Narx (so‘m/soat, 0 — bekor qilish)", "Цена (сум/час, 0 — отмена)", "Price (UZS/hour, 0 — cancel)"}},
        {"place_added",    {"Yangi parking joyi qo‘shildi. ID", "Новое парковочное место добавлено. ID", "New parking place added. ID"}},
        {"ask_place_id",   {"Parking joyi ID (0 — orqaga)", "ID парковочного места (0 — назад)", "Parking place ID (0 — back)"}},
        {"edit_place_title", {"PARKING JOYINI TAHRIRLASH", "РЕДАКТИРОВАНИЕ МЕСТА", "EDIT PARKING PLACE"}},
        {"warn_delete_busy", {"Diqqat: bu joy hozir band!", "Внимание: это место сейчас занято!", "Warning: this place is currently busy!"}},
        {"occupancy_title", {"BANDLIK HOLATI", "СТАТУС ЗАНЯТОСТИ", "OCCUPANCY STATUS"}},
        {"occupancy_rate", {"Bandlik darajasi", "Уровень занятости", "Occupancy rate"}},
        {"no_busy",        {"Hozircha band joylar yo‘q.", "Занятых мест пока нет.", "No places are booked right now."}},
        {"rules_title",    {"PARKING QOIDALARI", "ПРАВИЛА ПАРКОВКИ", "PARKING RULES"}},
        {"rules_text",
         {"  1. Faqat holati “bo‘sh” bo‘lgan joyni band qilish mumkin.\n"
          "  2. Har bir foydalanuvchi faqat o‘zi band qilgan joyni bo‘shata oladi.\n"
          "  3. To‘lov har bir boshlangan soat uchun joy narxi bo‘yicha hisoblanadi.\n"
          "  4. Avtomobilni faqat band qilingan joyga qo‘ying.\n"
          "  5. Parking hududida tezlik 5 km/soatdan oshmasligi kerak.\n"
          "  6. Hududda chekish va dvigatelni uzoq vaqt bekor ishlatish taqiqlanadi.\n"
          "  7. Qimmatbaho buyumlarni avtomobil ichida qoldirmang.",
          "  1. Бронировать можно только место со статусом «свободно».\n"
          "  2. Пользователь может освободить только своё забронированное место.\n"
          "  3. Оплата рассчитывается за каждый начатый час по цене места.\n"
          "  4. Ставьте автомобиль только на забронированное место.\n"
          "  5. Скорость на территории парковки — не более 5 км/ч.\n"
          "  6. Курение и длительная работа двигателя на холостом ходу запрещены.\n"
          "  7. Не оставляйте ценные вещи в автомобиле.",
          "  1. Only a place with the status \"free\" can be booked.\n"
          "  2. A user can release only the place they booked.\n"
          "  3. Payment is charged for each started hour at the place's price.\n"
          "  4. Park your car only in the place you booked.\n"
          "  5. Speed limit in the parking area is 5 km/h.\n"
          "  6. Smoking and long engine idling are prohibited.\n"
          "  7. Do not leave valuables inside the car."}},

        // ---------- Xizmatlar / reklamalar / aksiyalar ----------
        {"no_items",       {"Hozircha yozuvlar yo‘q.", "Записей пока нет.", "No entries yet."}},
        {"f_title",        {"Nomi", "Название", "Title"}},
        {"f_description",  {"Tavsif", "Описание", "Description"}},
        {"f_price_info",   {"Narx", "Цена", "Price"}},
        {"f_contact",      {"Aloqa", "Контакт", "Contact"}},
        {"f_valid_until",  {"Amal qilish muddati", "Срок действия", "Valid until"}},
        {"ask_item_id",    {"Yozuv ID (0 — orqaga)", "ID записи (0 — назад)", "Entry ID (0 — back)"}},
        {"err_item_not_found", {"Bunday ID li yozuv topilmadi.", "Запись с таким ID не найдена.", "No entry with this ID."}},
        {"err_text",       {"Matn 1–200 belgidan iborat bo‘lishi kerak.", "Текст должен содержать 1–200 символов.", "Text must be 1–200 characters."}},
        {"item_added",     {"Yozuv qo‘shildi. ID", "Запись добавлена. ID", "Entry added. ID"}},
        {"edit_item_title",{"YOZUVNI TAHRIRLASH", "РЕДАКТИРОВАНИЕ ЗАПИСИ", "EDIT ENTRY"}},
        {"about_text",
         {"  Parking tizimi, 1.0-versiya\n"
          "  C++ tilida yozilgan konsol dasturi.\n\n"
          "  Imkoniyatlar:\n"
          "   - ro‘yxatdan o‘tish, kirish va parolni tiklash;\n"
          "   - parking joylarini ko‘rish, band qilish va bo‘shatish;\n"
          "   - xizmatlar, reklamalar va aksiyalar;\n"
          "   - foydalanuvchi va administrator kabinetlari.\n\n"
          "  Ma’lumotlar data/ papkasidagi matnli fayllarda saqlanadi.\n"
          "  Tillar: O‘zbekcha, Русский, English.",
          "  Система парковки, версия 1.0\n"
          "  Консольная программа на C++.\n\n"
          "  Возможности:\n"
          "   - регистрация, вход и восстановление пароля;\n"
          "   - просмотр, бронирование и освобождение мест;\n"
          "   - услуги, реклама и акции;\n"
          "   - кабинеты пользователя и администратора.\n\n"
          "  Данные хранятся в текстовых файлах в папке data/.\n"
          "  Языки: O‘zbekcha, Русский, English.",
          "  Parking System, version 1.0\n"
          "  A console application written in C++.\n\n"
          "  Features:\n"
          "   - registration, login and password reset;\n"
          "   - viewing, booking and releasing parking places;\n"
          "   - services, advertisements and promotions;\n"
          "   - user and administrator cabinets.\n\n"
          "  Data is stored in text files in the data/ folder.\n"
          "  Languages: O‘zbekcha, Русский, English."}},
    };
    return table;
}

std::string trim(const std::string& s) {
    const char* spaces = " \t\r\n";
    auto start = s.find_first_not_of(spaces);
    if (start == std::string::npos) return "";
    auto end = s.find_last_not_of(spaces);
    return s.substr(start, end - start + 1);
}

// UTF-8 matndagi belgilar soni (baytlar emas)
std::size_t displayWidth(const std::string& s) {
    std::size_t n = 0;
    for (unsigned char c : s) {
        if ((c & 0xC0) != 0x80) ++n;
    }
    return n;
}

void chooseLanguage(AppData& data) {
    int choice = ui::menuChoice(tr("lang_title"), {"O‘zbekcha", "Русский", "English"}, tr("back"));
    if (choice == 0) return;
    ui::setLanguage(choice - 1);
    data.language = choice - 1;
    storage::saveSettings(data);
    ui::success(tr("lang_changed"));
    ui::pause();
}

} // namespace

// ---------- Til ----------

void ui::setLanguage(int lang) {
    if (lang >= UZ && lang <= EN) currentLanguage = lang;
}

int ui::getLanguage() {
    return currentLanguage;
}

std::string ui::tr(const std::string& key) {
    const auto& table = translations();
    auto it = table.find(key);
    if (it == table.end()) return key;
    return it->second[currentLanguage];
}

// ---------- Kiritish ----------

std::string ui::readLine(const std::string& prompt) {
    std::cout << "  " << prompt << ": " << std::flush;
    std::string line;
    if (!std::getline(std::cin, line)) {
        // Kiritish oqimi yopildi (masalan, Ctrl+Z) - dastur xavfsiz yakunlanadi
        std::cout << "\n  " << tr("goodbye") << "\n";
        std::exit(0);
    }
    // '|' belgisi fayl ajratuvchisi, shuning uchun uni almashtiramiz
    for (char& c : line) {
        if (c == '|') c = '/';
    }
    return trim(line);
}

bool ui::parseInt(const std::string& text, int& value) {
    if (text.empty()) return false;
    try {
        std::size_t pos = 0;
        long long v = std::stoll(text, &pos);
        if (pos != text.size() || v < -2147483647LL || v > 2147483647LL) return false;
        value = static_cast<int>(v);
        return true;
    } catch (...) {
        return false;
    }
}

bool ui::parseDouble(const std::string& text, double& value) {
    if (text.empty()) return false;
    std::string t = text;
    for (char& c : t) {
        if (c == ',') c = '.';
    }
    std::string cleaned;
    for (char c : t) {
        if (c != ' ') cleaned += c;
    }
    try {
        std::size_t pos = 0;
        double v = std::stod(cleaned, &pos);
        if (pos != cleaned.size() || !std::isfinite(v)) return false;
        value = v;
        return true;
    } catch (...) {
        return false;
    }
}

int ui::readInt(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        int value = 0;
        if (parseInt(readLine(prompt), value) && value >= minValue && value <= maxValue) return value;
        error(tr("err_number") + " [" + std::to_string(minValue) + " .. " + std::to_string(maxValue) + "].");
    }
}

double ui::readDouble(const std::string& prompt, double minValue, double maxValue) {
    while (true) {
        double value = 0;
        if (parseDouble(readLine(prompt), value) && value >= minValue && value <= maxValue) return value;
        error(tr("err_number") + " [" + std::to_string(static_cast<long long>(minValue)) + " .. " +
              std::to_string(static_cast<long long>(maxValue)) + "].");
    }
}

bool ui::readValidated(const std::string& prompt,
                       const std::function<bool(const std::string&)>& isValid,
                       const std::string& errorMessage,
                       std::string& out) {
    while (true) {
        std::string value = readLine(prompt);
        if (value == "0") return false;
        if (isValid(value)) {
            out = value;
            return true;
        }
        error(errorMessage);
    }
}

bool ui::confirm(const std::string& question) {
    while (true) {
        std::string answer = readLine(question + " (1 — " + tr("yes") + ", 0 — " + tr("no") + ")");
        if (answer == "1") return true;
        if (answer == "0") return false;
        error(tr("err_choice"));
    }
}

int ui::menuChoice(const std::string& title, const std::vector<std::string>& options,
                   const std::string& zeroOption) {
    while (true) {
        header(title);
        for (std::size_t i = 0; i < options.size(); ++i) {
            std::cout << "   " << (i + 1) << ". " << options[i] << "\n";
        }
        std::cout << "   0. " << zeroOption << "\n\n";

        int value = 0;
        std::string input = readLine(tr("choice"));
        if (parseInt(input, value) && value >= 0 && value <= static_cast<int>(options.size())) return value;
        error(tr("err_choice"));
    }
}

// ---------- Chiqarish ----------

void ui::header(const std::string& title) {
    std::cout << "\n  " << std::string(60, '=') << "\n"
              << "    " << title << "\n"
              << "  " << std::string(60, '=') << "\n";
}

void ui::success(const std::string& message) { std::cout << "  [+] " << message << "\n"; }
void ui::error(const std::string& message)   { std::cout << "  [!] " << message << "\n"; }
void ui::info(const std::string& message)    { std::cout << "  [i] " << message << "\n"; }

void ui::pause() {
    readLine(tr("press_enter"));
}

std::string ui::pad(const std::string& text, std::size_t width) {
    std::size_t w = displayWidth(text);
    if (w >= width) return text + " ";
    return text + std::string(width - w, ' ');
}

std::string ui::formatMoney(double amount) {
    long long value = static_cast<long long>(std::llround(amount));
    std::string digits = std::to_string(value < 0 ? -value : value);
    std::string result;
    int count = 0;
    for (auto it = digits.rbegin(); it != digits.rend(); ++it) {
        if (count > 0 && count % 3 == 0) result.insert(result.begin(), ' ');
        result.insert(result.begin(), *it);
        ++count;
    }
    if (value < 0) result.insert(result.begin(), '-');
    return result + " " + tr("currency");
}

std::string ui::formatTime(long long epochSeconds) {
    if (epochSeconds <= 0) return "-";
    std::time_t t = static_cast<std::time_t>(epochSeconds);
    std::tm* tm = std::localtime(&t);
    if (!tm) return "-";
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%d.%m.%Y %H:%M", tm);
    return buffer;
}

// ---------- Menyular ----------

void runMainMenu(AppData& data) {
    while (true) {
        int choice = ui::menuChoice(tr("main_title"),
                                    {tr("m_language"), tr("m_login"), tr("m_register"), tr("m_reset"),
                                     tr("m_parking"), tr("m_services"), tr("m_ads"), tr("m_promotions"),
                                     tr("m_about")},
                                    tr("m_exit"));
        switch (choice) {
            case 1: chooseLanguage(data); break;
            case 2: {
                int index = auth::login(data);
                if (index >= 0) {
                    // Rolga qarab tegishli kabinetga yo'naltirish
                    if (data.users[index].role == Role::Admin) adminCabinet(data, index);
                    else userCabinet(data, index);
                }
                break;
            }
            case 3: auth::registerUser(data); break;
            case 4: auth::resetPassword(data); break;
            case 5: parking::guestView(data); break;
            case 6: services::showList(data, Category::Services); break;
            case 7: services::showList(data, Category::Ads); break;
            case 8: services::showList(data, Category::Promotions); break;
            case 9: services::showAbout(); break;
            case 0:
                if (ui::confirm(tr("confirm_exit"))) {
                    ui::info(tr("goodbye"));
                    return;
                }
                break;
        }
    }
}

void userCabinet(AppData& data, int userIndex) {
    while (true) {
        const User& user = data.users[userIndex];
        int choice = ui::menuChoice(tr("user_cabinet") + " — " + user.fullName + " (" + user.login + ")",
                                    {tr("uc_profile"), tr("uc_update"), tr("uc_book"), tr("uc_my"),
                                     tr("uc_release"), tr("uc_services"), tr("uc_promotions"), tr("uc_rules")},
                                    tr("logout"));
        switch (choice) {
            case 1:
                auth::showProfile(data.users[userIndex]);
                ui::pause();
                break;
            case 2: auth::updateProfile(data, userIndex); break;
            case 3: parking::viewAndBook(data, data.users[userIndex]); break;
            case 4: parking::myBookings(data, data.users[userIndex]); break;
            case 5: parking::releasePlace(data, data.users[userIndex]); break;
            case 6: services::showList(data, Category::Services); break;
            case 7: services::showList(data, Category::Promotions); break;
            case 8: parking::showRules(); break;
            case 0:
                ui::success(tr("logout_ok"));
                return;
        }
    }
}

void adminCabinet(AppData& data, int userIndex) {
    // Qo'shimcha himoya: oddiy foydalanuvchi admin kabinetiga kira olmaydi
    if (userIndex < 0 || userIndex >= static_cast<int>(data.users.size()) ||
        data.users[userIndex].role != Role::Admin) {
        ui::error(tr("err_access_denied"));
        ui::pause();
        return;
    }
    while (true) {
        const User& admin = data.users[userIndex];
        int choice = ui::menuChoice(tr("admin_cabinet") + " — " + admin.fullName + " (" + admin.login + ")",
                                    {tr("ac_users"), tr("ac_user_edit"), tr("ac_places"), tr("ac_occupancy"),
                                     tr("ac_services"), tr("ac_ads"), tr("ac_promotions")},
                                    tr("logout"));
        switch (choice) {
            case 1:
                auth::listUsers(data);
                ui::pause();
                break;
            case 2: auth::adminManageUser(data); break;
            case 3: parking::adminManage(data, data.users[userIndex]); break;
            case 4: parking::showOccupancy(data); break;
            case 5: services::manage(data, Category::Services); break;
            case 6: services::manage(data, Category::Ads); break;
            case 7: services::manage(data, Category::Promotions); break;
            case 0:
                ui::success(tr("logout_ok"));
                return;
        }
    }
}
