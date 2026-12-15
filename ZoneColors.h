//
// Created by macie on 15.12.2026.
//

#ifndef PLANER_TRENINGOW_ZONECOLORS_H
#define PLANER_TRENINGOW_ZONECOLORS_H

#pragma once
#include <string>

inline std::string zone_color(int zone) {
    switch (zone) {
    case 1: return "#9E9E9E"; // Z1 - regeneracja
    case 2: return "#2196F3"; // Z2 - baza tlenowa
    case 3: return "#4CAF50"; // Z3 - tempo
    case 4: return "#FF9800"; // Z4 - próg
    case 5: return "#F44336"; // Z5 - VO2max
    case 6: return "#7a0202"; // Z6 - anaerob
    case 7: return "#9C27B0"; // Z7 - sprint
    default: throw std::invalid_argument("Invalid zone");
    }
}

#endif //PLANER_TRENINGOW_ZONECOLORS_H