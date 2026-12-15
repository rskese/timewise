#include "storage.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

static std::vector<std::string> split(const std::string& line, char sep) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string part;
    while (std::getline(ss, part, sep))
        parts.push_back(part);
    return parts;
}

// the whole string must be a number, "abc" or "2,5" are rejected
static bool toNumber(const std::string& s, double& value) {
    try {
        size_t pos = 0;
        value = std::stod(s, &pos);
        return pos == s.size();
    } catch (const std::exception&) {
        return false;
    }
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
            double wd = 0;
            ok = toNumber(f[1], wd) && wd >= 1 && wd <= 7 &&
                 toNumber(f[2], data.settings.hoursByWeekday[(int)wd - 1]);
        } else if (f[0] == "max" && f.size() >= 2) {
            ok = toNumber(f[1], data.settings.maxPerDay);
        } else if (f[0] == "event" && f.size() >= 4) {
            Event e;
            e.title = f[1];
            ok = Date::parse(f[2], e.date) && toNumber(f[3], e.hours);
            if (ok)
                data.events.push_back(e);
        } else if (f[0] == "project" && f.size() >= 4) {
            data.project.title = f[1];
            ok = toNumber(f[2], data.project.totalHours) && Date::parse(f[3], data.project.deadline);
            data.hasProject = ok;
        }

        if (!ok) {
            error = "некоректні дані в рядку " + std::to_string(lineNo) + " файлу " + path;
            return false;
        }
    }
    return true;
}
