#pragma once
#include <string_view>
namespace miguel_wake {
// Display label contract only. This does not perform acoustic recognition.
inline constexpr std::string_view kPhrase = "Oi, Miguelito";
inline constexpr bool AcceptLabel(std::string_view label) {
    return label == kPhrase;
}
}
