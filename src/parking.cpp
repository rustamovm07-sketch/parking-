#include "parking.h"

#include <ctime>
#include <iostream>
#include <vector>

#include "auth.h"
#include "menu.h"

using ui::tr;

namespace {

const int MAX_ID = 1000000;

int findPlace(const AppData& data, int id) {
    for (std::size_t i = 0; i < data.places.size(); ++i) {
        if (data.places[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

long long nowSeconds() {
    return static_cast<long long>(std::time(nullptr));
}

// Har bir boshlangan soat to'liq soat sifatida hisoblanadi (kamida 1 soat)
long long billedHours(const ParkingPlace& p) {
    long long seconds = nowSeconds() - p.bookedAt;
    if (seconds < 0 || p.bookedAt == 0) seconds = 0;
    long long hours = (seconds + 3599) / 3600;
    return hours < 1 ? 1 : hours;
}

std::string durationText(const ParkingPlace& p) {
    long long seconds = nowSeconds() - p.bookedAt;
    if (seconds < 0 || p.bookedAt == 0) seconds = 0;
    long long h = seconds / 3600;
    long long m = (seconds % 3600) / 60;
    return std::to_string(h) + " " + tr("hours") + " " + std::to_string(m) + " " + tr("minutes");
}

void printSummary(const AppData& data) {
    int busy = 0;
    for (const auto& p : data.places) {
        if (p.busy) ++busy;
    }
    int total = static_cast<int>(data.places.size());
    std::cout << "  " << tr("total") << ": " << total << "  |  " << tr("status_free") << ": "
              << (total - busy) << "  |  " << tr("status_busy") << ": " << busy << "\n";
}

void printTable(const AppData& data, const std::vector<int>& indexes, bool showOwner) {
    std::cout << "  " << ui::pad("ID", 5) << ui::pad(tr("col_address"), 46)
              << ui::pad(tr("col_price"), 18) << ui::pad(tr("col_status"), 10);
    if (showOwner) std::cout << ui::pad(tr("col_booked_by"), 14) << tr("col_booked_at");
    std::cout << "\n  " << std::string(showOwner ? 111 : 79, '-') << "\n";

    for (int i : indexes) {
        const ParkingPlace& p = data.places[i];
        std::cout << "  " << ui::pad(std::to_string(p.id), 5) << ui::pad(p.address, 46)
                  << ui::pad(ui::formatMoney(p.price) + tr("per_hour"), 18)
                  << ui::pad(parking::statusText(p), 10);
        if (showOwner) {
            std::cout << ui::pad(p.busy ? p.bookedBy : "-", 14)
                      << (p.busy ? ui::formatTime(p.bookedAt) : "-");
        }
        std::cout << "\n";
    }
}

void printAll(const AppData& data, bool showOwner) {
    if (data.places.empty()) {
        ui::info(tr("no_places"));
        return;
    }
    std::vector<int> all;
    for (std::size_t i = 0; i < data.places.size(); ++i) all.push_back(static_cast<int>(i));
    printTable(data, all, showOwner);
    std::cout << "\n";
    printSummary(data);
}

std::vector<int> userPlaces(const AppData& data, const std::string& login) {
    std::vector<int> result;
    for (std::size_t i = 0; i < data.places.size(); ++i) {
        if (data.places[i].busy && data.places[i].bookedBy == login) result.push_back(static_cast<int>(i));
    }
    return result;
}

bool isValidAddress(const std::string& s) {
    return s.size() >= 3 && s.size() <= 80;
}

// ---------- Administrator amallari ----------

void addPlace(AppData& data) {
    ui::header(tr("a_add"));
    ui::info(tr("hint_cancel"));

    ParkingPlace p;
    if (!ui::readValidated(tr("col_address"), isValidAddress, tr("err_address"), p.address)) {
        ui::info(tr("cancelled"));
        ui::pause();
        return;
    }
    double price = ui::readDouble(tr("ask_price"), 0, 10000000);
    if (price <= 0) {
        ui::info(tr("cancelled"));
        ui::pause();
        return;
    }
    p.id = storage::nextId(data.places);
    p.price = price;
    p.busy = false;
    data.places.push_back(p);
    storage::savePlaces(data);
    ui::success(tr("place_added") + ": " + std::to_string(p.id));
    ui::pause();
}

void editPlace(AppData& data, const User& admin) {
    ui::header(tr("a_edit"));
    printAll(data, true);
    if (data.places.empty()) {
        ui::pause();
        return;
    }
    int id = ui::readInt(tr("ask_place_id"), 0, MAX_ID);
    if (id == 0) return;
    int index = findPlace(data, id);
    if (index == -1) {
        ui::error(tr("err_place_not_found"));
        ui::pause();
        return;
    }

    while (true) {
        ParkingPlace& p = data.places[index];
        ui::header(tr("edit_place_title") + " #" + std::to_string(p.id));
        std::cout << "  " << tr("col_address") << ": " << p.address << "\n"
                  << "  " << tr("col_price") << ": " << ui::formatMoney(p.price) << tr("per_hour") << "\n"
                  << "  " << tr("col_status") << ": " << parking::statusText(p)
                  << (p.busy ? " (" + p.bookedBy + ")" : "") << "\n";

        int choice = ui::menuChoice(tr("edit_place_title") + " #" + std::to_string(p.id),
                                    {tr("col_address"), tr("col_price"), tr("col_status")}, tr("back"));
        if (choice == 0) return;

        bool changed = false;
        if (choice == 1) {
            ui::info(tr("hint_cancel"));
            std::string address;
            if (ui::readValidated(tr("new_value"), isValidAddress, tr("err_address"), address)) {
                p.address = address;
                changed = true;
            }
        } else if (choice == 2) {
            ui::info(tr("hint_cancel"));
            double price = ui::readDouble(tr("ask_price"), 0, 10000000);
            if (price > 0) {
                p.price = price;
                changed = true;
            }
        } else if (choice == 3) {
            int s = ui::menuChoice(tr("col_status"), {tr("status_free"), tr("status_busy")}, tr("back"));
            if (s == 1) {
                p.busy = false;
                p.bookedBy.clear();
                p.bookedAt = 0;
                changed = true;
            } else if (s == 2) {
                if (p.busy) {
                    ui::info(tr("err_place_busy"));
                } else {
                    p.busy = true;
                    p.bookedBy = admin.login;  // administrator tomonidan band qilingan
                    p.bookedAt = nowSeconds();
                    changed = true;
                }
            }
        }

        if (changed) {
            storage::savePlaces(data);
            ui::success(tr("updated_ok"));
        } else {
            ui::info(tr("cancelled"));
        }
        ui::pause();
    }
}

void deletePlace(AppData& data) {
    ui::header(tr("a_delete"));
    printAll(data, true);
    if (data.places.empty()) {
        ui::pause();
        return;
    }
    int id = ui::readInt(tr("ask_place_id"), 0, MAX_ID);
    if (id == 0) return;
    int index = findPlace(data, id);
    if (index == -1) {
        ui::error(tr("err_place_not_found"));
        ui::pause();
        return;
    }
    if (data.places[index].busy) ui::error(tr("warn_delete_busy"));
    if (!ui::confirm(tr("confirm_delete"))) {
        ui::info(tr("cancelled"));
        ui::pause();
        return;
    }
    data.places.erase(data.places.begin() + index);
    storage::savePlaces(data);
    ui::success(tr("deleted_ok"));
    ui::pause();
}

} // namespace

// ---------- Ochiq funksiyalar ----------

std::string parking::statusText(const ParkingPlace& place) {
    return place.busy ? tr("status_busy") : tr("status_free");
}

void parking::guestView(const AppData& data) {
    ui::header(tr("places_title"));
    printAll(data, false);
    std::cout << "\n";
    ui::info(tr("guest_hint"));
    ui::pause();
}

void parking::viewAndBook(AppData& data, const User& user) {
    while (true) {
        ui::header(tr("places_title"));
        printAll(data, false);
        if (data.places.empty()) {
            ui::pause();
            return;
        }
        bool anyFree = false;
        for (const auto& p : data.places) {
            if (!p.busy) anyFree = true;
        }
        if (!anyFree) {
            ui::info(tr("no_free_places"));
            ui::pause();
            return;
        }

        int id = ui::readInt(tr("ask_book_id"), 0, MAX_ID);
        if (id == 0) return;
        int index = findPlace(data, id);
        if (index == -1) {
            ui::error(tr("err_place_not_found"));
            ui::pause();
            continue;
        }
        ParkingPlace& p = data.places[index];
        if (p.busy) {
            ui::error(p.bookedBy == user.login ? tr("err_already_yours") : tr("err_place_busy"));
            ui::pause();
            continue;
        }
        if (!ui::confirm(tr("confirm_book") + " #" + std::to_string(p.id) + " (" +
                         ui::formatMoney(p.price) + tr("per_hour") + ")?")) {
            ui::info(tr("cancelled"));
            ui::pause();
            continue;
        }
        p.busy = true;
        p.bookedBy = user.login;
        p.bookedAt = nowSeconds();
        storage::savePlaces(data);
        ui::success(tr("book_ok"));
        ui::pause();
        return;
    }
}

void parking::myBookings(const AppData& data, const User& user) {
    ui::header(tr("my_title"));
    std::vector<int> mine = userPlaces(data, user.login);
    if (mine.empty()) {
        ui::info(tr("no_my_bookings"));
        ui::pause();
        return;
    }
    std::cout << "  " << ui::pad("ID", 5) << ui::pad(tr("col_address"), 46) << ui::pad(tr("col_status"), 10)
              << ui::pad(tr("col_booked_at"), 19) << ui::pad(tr("col_duration"), 20) << tr("col_cost") << "\n";
    std::cout << "  " << std::string(115, '-') << "\n";
    for (int i : mine) {
        const ParkingPlace& p = data.places[i];
        std::cout << "  " << ui::pad(std::to_string(p.id), 5) << ui::pad(p.address, 46)
                  << ui::pad(statusText(p), 10) << ui::pad(ui::formatTime(p.bookedAt), 19)
                  << ui::pad(durationText(p), 20) << ui::formatMoney(p.price * billedHours(p)) << "\n";
    }
    std::cout << "\n";
    ui::info(tr("cost_hint"));
    ui::pause();
}

void parking::releasePlace(AppData& data, const User& user) {
    ui::header(tr("uc_release"));
    std::vector<int> mine = userPlaces(data, user.login);
    if (mine.empty()) {
        ui::info(tr("no_my_bookings"));
        ui::pause();
        return;
    }
    printTable(data, mine, false);
    std::cout << "\n";

    int id = ui::readInt(tr("ask_release_id"), 0, MAX_ID);
    if (id == 0) return;
    int index = findPlace(data, id);
    if (index == -1) {
        ui::error(tr("err_place_not_found"));
        ui::pause();
        return;
    }
    ParkingPlace& p = data.places[index];
    if (!p.busy) {
        ui::error(tr("err_not_busy"));
        ui::pause();
        return;
    }
    if (p.bookedBy != user.login) {
        ui::error(tr("err_not_yours"));
        ui::pause();
        return;
    }
    if (!ui::confirm(tr("confirm_release") + " #" + std::to_string(p.id) + "?")) {
        ui::info(tr("cancelled"));
        ui::pause();
        return;
    }
    double cost = p.price * billedHours(p);
    p.busy = false;
    p.bookedBy.clear();
    p.bookedAt = 0;
    storage::savePlaces(data);
    ui::success(tr("release_ok") + ": " + ui::formatMoney(cost));
    ui::pause();
}

void parking::showRules() {
    ui::header(tr("rules_title"));
    std::cout << tr("rules_text") << "\n";
    ui::pause();
}

void parking::adminManage(AppData& data, const User& admin) {
    if (admin.role != Role::Admin) {
        ui::error(tr("err_access_denied"));
        ui::pause();
        return;
    }
    while (true) {
        int choice = ui::menuChoice(tr("admin_places_title"),
                                    {tr("a_list"), tr("a_add"), tr("a_edit"), tr("a_delete")}, tr("back"));
        switch (choice) {
            case 0: return;
            case 1:
                ui::header(tr("places_title"));
                printAll(data, true);
                ui::pause();
                break;
            case 2: addPlace(data); break;
            case 3: editPlace(data, admin); break;
            case 4: deletePlace(data); break;
        }
    }
}

void parking::showOccupancy(const AppData& data) {
    ui::header(tr("occupancy_title"));
    if (data.places.empty()) {
        ui::info(tr("no_places"));
        ui::pause();
        return;
    }
    printSummary(data);

    std::vector<int> busy;
    for (std::size_t i = 0; i < data.places.size(); ++i) {
        if (data.places[i].busy) busy.push_back(static_cast<int>(i));
    }
    int percent = static_cast<int>(busy.size() * 100 / data.places.size());
    std::cout << "  " << tr("occupancy_rate") << ": " << percent << "%\n\n";

    if (busy.empty()) {
        ui::info(tr("no_busy"));
        ui::pause();
        return;
    }
    std::cout << "  " << ui::pad("ID", 5) << ui::pad(tr("col_address"), 46) << ui::pad(tr("col_booked_by"), 14)
              << ui::pad(tr("f_fullname"), 24) << ui::pad(tr("col_booked_at"), 19) << tr("col_duration") << "\n";
    std::cout << "  " << std::string(125, '-') << "\n";
    for (int i : busy) {
        const ParkingPlace& p = data.places[i];
        int u = auth::findUserByLogin(data, p.bookedBy);
        std::cout << "  " << ui::pad(std::to_string(p.id), 5) << ui::pad(p.address, 46)
                  << ui::pad(p.bookedBy, 14) << ui::pad(u >= 0 ? data.users[u].fullName : "-", 24)
                  << ui::pad(ui::formatTime(p.bookedAt), 19) << durationText(p) << "\n";
    }
    ui::pause();
}
