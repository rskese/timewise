#pragma once
#include <string>
#include <vector>
#include "models.h"

struct Variant {
    double dailyHours = 0;
    Date endDate;
    int workDays = 0;
    bool inTime = false;
    bool finished = false;  // false if the work does not fit even in a year
};

struct DeadlineCheck {
    double available = 0;  // free hours from today to the deadline
    double missing = 0;
    bool possible = false;
};

double freeHoursOn(const Data& data, const Date& day);
Variant buildVariant(const Data& data, const Date& today, double dailyHours);
DeadlineCheck checkDeadline(const Data& data, const Date& today);
