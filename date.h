#pragma once
#include <string>

struct Date {
    int year = 0, month = 0, day = 0;

    int toDays() const;            // days since 1970-01-01
    static Date fromDays(int days);
    static bool parse(const std::string& s, Date& out);  // YYYY-MM-DD
    static Date today();

    Date addDays(int n) const { return fromDays(toDays() + n); }
    int weekday() const;           // 0 = Monday ... 6 = Sunday
    std::string str() const;       // DD.MM.YYYY
};

inline bool operator<(const Date& a, const Date& b) { return a.toDays() < b.toDays(); }
inline bool operator<=(const Date& a, const Date& b) { return a.toDays() <= b.toDays(); }
inline bool operator==(const Date& a, const Date& b) { return a.toDays() == b.toDays(); }
