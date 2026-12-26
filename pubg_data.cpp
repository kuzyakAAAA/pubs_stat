#include "pubg_data.h"

#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <fstream>
#include <ostream>
#include <stdexcept>

using Json = nlohmann::json;

Match::Match(const std::string& date, const std::string& map, const std::string& mode,
             int place, int kills, double damage)
    : date_(date), map_(map), mode_(mode), place_(place), kills_(kills), damage_(damage) {}

const std::string& Match::date() const {
    return date_;
}

void Match::print(std::ostream& output) const {
    output << date_.substr(0, 10) << " | " << map_ << " | " << mode_
           << " | Место: " << place_ << " | Убийства: " << kills_
           << " | Урон: " << damage_ << '\n';
}

static Json read_response(const cpr::Response& response) {

    if (response.error || response.status_code == 0)
        throw std::runtime_error("Не удалось подключиться к PUBG API.");

    if (response.status_code == 200) return Json::parse(response.text);

    if (response.status_code == 401 || response.status_code == 403)
        throw std::runtime_error("PUBG API отклонил ключ.");

    if (response.status_code == 404) throw std::runtime_error("Данные не найдены.");

    if (response.status_code == 429) throw std::runtime_error("Лимит запросов исчерпан. Повторите позже.");
    
    throw std::runtime_error("PUBG API вернул HTTP " + std::to_string(response.status_code));
}

static void sort_matches(std::vector<Match>& matches) {

    for (unsigned int i = 1; i < matches.size(); ++i) {
        const Match current = matches[i];
        unsigned int position = i;

        while (position > 0 && matches[position - 1].date() < current.date()) {
            matches[position] = matches[position - 1];
            --position;
        }
        matches[position] = current;
    }
}

static std::string read_api_key() {
    const std::string prefix = "PUBG_API_KEY=";
    std::ifstream file(".env", std::ios::binary);

    if (!file) throw std::runtime_error("Не удалось открыть .env в текущей папке.");

    std::string line;

    while (std::getline(file, line)) {
        if (line.compare(0, prefix.size(), prefix) != 0) continue;

        if (line.size() == prefix.size()) break;
        
        return line.substr(prefix.size());
    }

    throw std::runtime_error("Укажите PUBG_API_KEY в файле .env.");
}

static Match read_player_match(const Json& match, const std::string& account) {
    const Json& attr = match.at("data").at("attributes");

    for (const Json& object : match.at("included")) {
        if (object.at("type") != "participant") continue;

        const Json& stats = object.at("attributes").at("stats");

        if (stats.at("playerId") != account) continue;

        return Match{attr.at("createdAt"), attr.at("mapName"), attr.at("gameMode"),
            stats.at("winPlace"), stats.at("kills"), stats.at("damageDealt")};
    }
    throw std::runtime_error("Игрок не найден в матче.");
}

PubgClient::PubgClient() : key_(read_api_key()) {}

std::vector<Match> PubgClient::load_matches(const std::string& nick, unsigned& failed) const {
    const std::string base = "https://api.pubg.com/shards/steam";
    const Json players = read_response(cpr::Get(cpr::Url{base + "/players"},
        cpr::Parameters{{"filter[playerNames]", nick}}, cpr::Timeout{6000},
        cpr::Header{{"Authorization", "Bearer " + key_}, {"Accept", "application/vnd.api+json"}}));

    const Json& entries = players.at("data");

    if (entries.empty()) throw std::runtime_error("Игрок не найден.");

    const Json& player = entries.at(0);
    const std::string account = player.at("id").get<std::string>();
    std::vector<Match> matches;

    for (const Json& item : player.at("relationships").at("matches").at("data")) {
        // .get<std::string>() - извлекает строковое значение из поля json
        const std::string id = item.at("id").get<std::string>();
        try {
            const Json match = read_response(cpr::Get(cpr::Url{base + "/matches/" + id},
                cpr::Timeout{4000}, cpr::Header{{"Accept", "application/vnd.api+json"}}));
                
            matches.push_back(read_player_match(match, account));
        } catch (const std::exception&) {
            ++failed;
        }
    }

    if (failed && matches.empty()) throw std::runtime_error("Не удалось загрузить матчи. Повторите позже.");

    sort_matches(matches);

    while (matches.size() > 10) matches.pop_back();

    return matches;
}
