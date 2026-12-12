#pragma once
#include <ctime>
namespace miguel_speech {
enum class Kind { None, Morning, Afternoon, Evening, Birthday };
inline bool ValidBirthday(int m,int d) {
    constexpr int days[]={31,29,31,30,31,30,31,31,30,31,30,31};
    return (m==0 && d==0) || (m>=1 && m<=12 && d>=1 && d<=days[m-1]);
}
inline int DateKey(const std::tm& t) { return (t.tm_year+1900)*10000+(t.tm_mon+1)*100+t.tm_mday; }
inline int Period(const std::tm& t) { return t.tm_hour>=6 && t.tm_hour<12 ? 0 : t.tm_hour>=12 && t.tm_hour<18 ? 1 : 2; }
inline int GreetingKey(const std::tm& t) {
    int year=t.tm_year,day=t.tm_yday;
    if(t.tm_hour<6) {
        if(day>0) --day;
        else {
            --year;
            const int y=year+1900;
            day=(y%4==0 && (y%100!=0 || y%400==0))?365:364;
        }
    }
    return (year*400+day)*3+Period(t);
}
inline Kind Called(const std::tm& t,bool valid,bool enabled,int seen) {
    if(!valid || !enabled || GreetingKey(t)==seen) return Kind::None;
    return Period(t)==0?Kind::Morning:Period(t)==1?Kind::Afternoon:Kind::Evening;
}
inline bool BirthdayDue(const std::tm& t,bool valid,bool enabled,int m,int d,int seen) {
    return valid && enabled && ValidBirthday(m,d) && m==t.tm_mon+1 && d==t.tm_mday && DateKey(t)!=seen;
}
}
