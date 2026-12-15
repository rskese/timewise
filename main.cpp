#include <iostream>
#include <sstream>
#include <iomanip>
#include "planner.h"
#include "storage.h"

#ifdef _WIN32
#include <windows.h>
#endif

std::string hours(double h) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(h == (int)h ? 0 : 1) << h << " год";
    return out.str();
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    // date can be passed as an argument, e.g. timewise 2026-12-15
    Date today = Date::today();
    if (argc > 1 && !Date::parse(argv[1], today)) {
        std::cout << "Помилка: дату треба вказати у форматі РРРР-ММ-ДД\n";
        return 1;
    }

    Data data;
    std::string error;
    if (!loadData("data.txt", data, error)) {
        std::cout << "Помилка: " << error << "\n";
        return 1;
    }
    if (!data.hasProject) {
        std::cout << "У файлі data.txt немає проєкту\n";
        return 1;
    }

    const Project& p = data.project;
    std::cout << "Дата: " << today.str() << "\n";
    std::cout << "Проєкт: " << p.title << ", " << hours(p.totalHours)
              << ", дедлайн " << p.deadline.str() << "\n\n";

    std::cout << "Варіанти виконання\n";
    for (double h : {1.0, 2.0, 3.0}) {
        Variant v = buildVariant(data, today, h);
        std::cout << "  " << hours(h) << " на день: ";
        if (!v.finished)
            std::cout << "не вдається завершити протягом року\n";
        else
            std::cout << "завершення " << v.endDate.str() << ", робочих днів " << v.workDays
                      << (v.inTime ? ", встигає\n" : ", не встигає\n");
    }

    DeadlineCheck c = checkDeadline(data, today);
    std::cout << "\nВільного часу до дедлайну: " << hours(c.available) << "\n";
    if (c.possible) {
        std::cout << "Проєкт можна завершити вчасно\n";
    } else {
        std::cout << "Не вистачає " << hours(c.missing) << ". Можна збільшити доступний час, "
                  << "перенести дедлайн або зменшити обсяг роботи\n";
    }
    return 0;
}
