#pragma once

#include <string>
#include <vector>

namespace pubg {
struct Match {
    std::string date, map, mode;
    int place, kills;
    double damage;
};

std::vector<Match> load_matches(const std::string& nick, unsigned& failed);
}
