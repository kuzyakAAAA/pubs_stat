#pragma once

#include <iosfwd>
#include <string>
#include <vector>

class Match {
public:
    Match(const std::string& date, const std::string& map, const std::string& mode,
        int place, int kills, double damage);

    const std::string& date() const;
    void print(std::ostream& output) const;

private:
    std::string date_, map_, mode_;
    int place_, kills_;
    double damage_;
};

class PubgClient {
public:
    PubgClient();
    std::vector<Match> load_matches(const std::string& nick, unsigned& failed) const;

private:
    std::string key_;
};
