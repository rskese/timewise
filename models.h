#pragma once
#include <string>
#include <vector>
#include "date.h"

// hours the user is ready to spend on projects
struct Settings {
    double hoursByWeekday[7] = {0, 0, 0, 0, 0, 0, 0};  // Monday ... Sunday
    double maxPerDay = 24;
};

// an event takes time from the free hours of its day
struct Event {
    std::string title;
    Date date;
    double hours = 0;
};

struct Project {
    std::string title;
    double totalHours = 0;
    Date deadline;
};

struct Data {
    Settings settings;
    std::vector<Event> events;
    Project project;
    bool hasProject = false;
};
