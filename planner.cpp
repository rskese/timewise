#include "planner.h"
#include <algorithm>

double freeHoursOn(const Data& data, const Date& day) {
    double hours = std::min(data.settings.hoursByWeekday[day.weekday()], data.settings.maxPerDay);
    for (const auto& e : data.events)
        if (e.date == day)
            hours -= e.hours;
    return std::max(hours, 0.0);
}

// works every day starting from today, but not more than dailyHours
// and not more than the free time of that day
Variant buildVariant(const Data& data, const Date& today, double dailyHours) {
    Variant v;
    v.dailyHours = dailyHours;
    double left = data.project.totalHours;
    Date day = today;

    for (int i = 0; i < 366 && left > 0; i++, day = day.addDays(1)) {
        double work = std::min({dailyHours, freeHoursOn(data, day), left});
        if (work > 0) {
            left -= work;
            v.workDays++;
            v.endDate = day;
        }
    }
    v.finished = left <= 0;
    v.inTime = v.finished && v.endDate <= data.project.deadline;
    return v;
}

DeadlineCheck checkDeadline(const Data& data, const Date& today) {
    DeadlineCheck c;
    for (Date day = today; day <= data.project.deadline; day = day.addDays(1))
        c.available += freeHoursOn(data, day);
    c.possible = c.available >= data.project.totalHours;
    if (!c.possible)
        c.missing = data.project.totalHours - c.available;
    return c;
}
