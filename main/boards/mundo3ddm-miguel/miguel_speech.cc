#include "miguel_speech.h"
#include "miguel_speech_policy.h"
#include "settings.h"
#if __has_include("private/miguel_speech_data.h")
#include "private/miguel_speech_data.h"
#endif
namespace miguel_speech {
#if __has_include("private/miguel_speech_data.h")
static bool Local(std::tm& t) {
    const auto epoch=std::time(nullptr);
    return localtime_r(&epoch,&t) && t.tm_year>=125;
}
#endif
std::string_view FirstCall() {
#if __has_include("private/miguel_speech_data.h")
    std::tm t{};
    if(!Local(t)) return {};
    Settings s("miguel_clock",true);
    auto kind=Called(t,true,s.GetBool("greeting",true),s.GetInt("greet_seen",-1));
    std::string_view clip;
    switch(kind) {
        case Kind::Morning: clip=miguel_speech_data::morning; break;
        case Kind::Afternoon: clip=miguel_speech_data::afternoon; break;
        case Kind::Evening: clip=miguel_speech_data::evening; break;
        default: return {};
    }
    s.SetInt("greet_seen",GreetingKey(t));
    return clip;
#else
    return {};
#endif
}
std::string_view AutomaticBirthday() {
#if __has_include("private/miguel_speech_data.h")
    std::tm t{};
    if(!Local(t)) return {};
    Settings s("miguel_clock",true);
    if(!BirthdayDue(t,true,s.GetBool("birthday",true),s.GetInt("birth_month",0),
                    s.GetInt("birth_day",0),s.GetInt("birth_seen",-1))) return {};
    s.SetInt("birth_seen",DateKey(t));
    return miguel_speech_data::birthday;
#else
    return {};
#endif
}
}
