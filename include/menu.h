#ifndef MENU_H
#define MENU_H

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

#include "storage.h"

namespace ui {
    enum Language { UZ = 0, RU = 1, EN = 2 };

    void setLanguage(int lang);
    int getLanguage();

    // Kalit bo'yicha tanlangan tildagi matn
    std::string tr(const std::string& key);

    // Kiritish yordamchilari
    std::string readLine(const std::string& prompt);
    bool parseInt(const std::string& text, int& value);
    bool parseDouble(const std::string& text, double& value);
    int readInt(const std::string& prompt, int minValue, int maxValue);
    double readDouble(const std::string& prompt, double minValue, double maxValue);
    // "0" kiritilsa false qaytaradi (bekor qilish)
    bool readValidated(const std::string& prompt,
                       const std::function<bool(const std::string&)>& isValid,
                       const std::string& errorMessage,
                       std::string& out);
    bool confirm(const std::string& question);
    // Raqamlangan menyu: 1..n - bandlar, 0 - orqaga/chiqish
    int menuChoice(const std::string& title,
                   const std::vector<std::string>& options,
                   const std::string& zeroOption);

    // Chiqarish yordamchilari
    void header(const std::string& title);
    void success(const std::string& message);
    void error(const std::string& message);
    void info(const std::string& message);
    void pause();
    std::string pad(const std::string& text, std::size_t width);
    std::string formatMoney(double amount);
    std::string formatTime(long long epochSeconds);
}

void runMainMenu(AppData& data);
void userCabinet(AppData& data, int userIndex);
void adminCabinet(AppData& data, int userIndex);

#endif
