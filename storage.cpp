#include "storage.h"
#include <fstream>
#include <sstream>

static std::vector<std::string> split(const std::string& line, char sep) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string part;
    while (std::getline(ss, part, sep))
        parts.push_back(part);
    return parts;
}

// line formats:
// day;weekday 1-7;hours
// max;hours
// event;title;YYYY-MM-DD;hours
// project;title;hours;YYYY-MM-DD
bool loadData(const std::string& path, Data& data, std::string& error) {
    std::ifstream file(path);
    if (!file) {
        error = "не вдалося відкрити файл " + path;
        return false;
    }

    std::string line;
    int lineNo = 0;
    while (std::getline(file, line)) {
        lineNo++;
        if (lineNo == 1 && line.rfind("\xEF\xBB\xBF", 0) == 0)  // Notepad adds BOM
            line.erase(0, 3);
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty() || line[0] == '#')
            continue;

        auto f = split(line, ';');
        bool ok = true;
        if (f[0] == "day" && f.size() >= 3) {
            int wd = std::stoi(f[1]);
            if (wd >= 1 && wd <= 7)
                data.settings.hoursByWeekday[wd - 1] = std::stod(f[2]);
            else
                ok = false;
        } else if (f[0] == "max" && f.size() >= 2) {
            data.settings.maxPerDay = std::stod(f[1]);
        } else if (f[0] == "event" && f.size() >= 4) {
            Event e;
            e.title = f[1];
            ok = Date::parse(f[2], e.date);
            e.hours = std::stod(f[3]);
            data.events.push_back(e);
        } else if (f[0] == "project" && f.size() >= 4) {
            data.project.title = f[1];
            data.project.totalHours = std::stod(f[2]);
            ok = Date::parse(f[3], data.project.deadline);
            data.hasProject = true;
        }

        if (!ok) {
            error = "некоректні дані в рядку " + std::to_string(lineNo) + " файлу " + path;
            return false;
        }
    }
    return true;
}
