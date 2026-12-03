#include "services.h"

#include <iostream>
#include <string>
#include <vector>

#include "menu.h"

using ui::tr;

namespace {

const int MAX_ID = 1000000;

std::string titleKey(Category c) {
    switch (c) {
        case Category::Services:   return "m_services";
        case Category::Ads:        return "m_ads";
        case Category::Promotions: return "m_promotions";
    }
    return "m_services";
}

// Qo'shimcha maydon nomi: xizmat - narx, reklama - aloqa, aksiya - muddat
std::string extraKey(Category c) {
    switch (c) {
        case Category::Services:   return "f_price_info";
        case Category::Ads:        return "f_contact";
        case Category::Promotions: return "f_valid_until";
    }
    return "f_price_info";
}

bool isValidText(const std::string& s) {
    return !s.empty() && s.size() <= 200;
}

int findItem(const std::vector<InfoItem>& list, int id) {
    for (std::size_t i = 0; i < list.size(); ++i) {
        if (list[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

void printItems(const std::vector<InfoItem>& list, Category c) {
    if (list.empty()) {
        ui::info(tr("no_items"));
        return;
    }
    for (const auto& it : list) {
        std::cout << "  [" << it.id << "] " << it.title << "\n"
                  << "      " << it.description << "\n"
                  << "      " << tr(extraKey(c)) << ": " << it.extra << "\n\n";
    }
}

void addItem(AppData& data, Category c) {
    auto& list = storage::items(data, c);
    ui::header(tr("a_add") + ": " + tr(titleKey(c)));
    ui::info(tr("hint_cancel"));

    InfoItem it;
    if (!ui::readValidated(tr("f_title"), isValidText, tr("err_text"), it.title) ||
        !ui::readValidated(tr("f_description"), isValidText, tr("err_text"), it.description) ||
        !ui::readValidated(tr(extraKey(c)), isValidText, tr("err_text"), it.extra)) {
        ui::info(tr("cancelled"));
        ui::pause();
        return;
    }
    it.id = storage::nextId(list);
    list.push_back(it);
    storage::saveItems(data, c);
    ui::success(tr("item_added") + ": " + std::to_string(it.id));
    ui::pause();
}

void editItem(AppData& data, Category c) {
    auto& list = storage::items(data, c);
    ui::header(tr("a_edit") + ": " + tr(titleKey(c)));
    printItems(list, c);
    if (list.empty()) {
        ui::pause();
        return;
    }
    int id = ui::readInt(tr("ask_item_id"), 0, MAX_ID);
    if (id == 0) return;
    int index = findItem(list, id);
    if (index == -1) {
        ui::error(tr("err_item_not_found"));
        ui::pause();
        return;
    }

    while (true) {
        InfoItem& it = list[index];
        int choice = ui::menuChoice(tr("edit_item_title") + " #" + std::to_string(it.id) + " - " + it.title,
                                    {tr("f_title"), tr("f_description"), tr(extraKey(c))}, tr("back"));
        if (choice == 0) return;

        std::string* field = (choice == 1) ? &it.title : (choice == 2) ? &it.description : &it.extra;
        ui::info(tr("current_value") + ": " + *field);
        ui::info(tr("hint_cancel"));
        std::string value;
        if (ui::readValidated(tr("new_value"), isValidText, tr("err_text"), value)) {
            *field = value;
            storage::saveItems(data, c);
            ui::success(tr("updated_ok"));
        } else {
            ui::info(tr("cancelled"));
        }
        ui::pause();
    }
}

void deleteItem(AppData& data, Category c) {
    auto& list = storage::items(data, c);
    ui::header(tr("a_delete") + ": " + tr(titleKey(c)));
    printItems(list, c);
    if (list.empty()) {
        ui::pause();
        return;
    }
    int id = ui::readInt(tr("ask_item_id"), 0, MAX_ID);
    if (id == 0) return;
    int index = findItem(list, id);
    if (index == -1) {
        ui::error(tr("err_item_not_found"));
        ui::pause();
        return;
    }
    if (!ui::confirm(tr("confirm_delete") + " \"" + list[index].title + "\"")) {
        ui::info(tr("cancelled"));
        ui::pause();
        return;
    }
    list.erase(list.begin() + index);
    storage::saveItems(data, c);
    ui::success(tr("deleted_ok"));
    ui::pause();
}

} // namespace

void services::showList(const AppData& data, Category category) {
    ui::header(tr(titleKey(category)));
    printItems(storage::items(data, category), category);
    ui::pause();
}

void services::manage(AppData& data, Category category) {
    while (true) {
        int choice = ui::menuChoice(tr("manage") + ": " + tr(titleKey(category)),
                                    {tr("a_list"), tr("a_add"), tr("a_edit"), tr("a_delete")}, tr("back"));
        switch (choice) {
            case 0: return;
            case 1: showList(data, category); break;
            case 2: addItem(data, category); break;
            case 3: editItem(data, category); break;
            case 4: deleteItem(data, category); break;
        }
    }
}

void services::showAbout() {
    ui::header(tr("m_about"));
    std::cout << tr("about_text") << "\n";
    ui::pause();
}
