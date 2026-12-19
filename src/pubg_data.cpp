#include "pubg_data.h"

#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

#include <fstream>
#include <stdexcept>

namespace pubg {
using Json = nlohmann::json;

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

        while (position > 0 && matches[position - 1].date < current.date) {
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

std::vector<Match> load_matches(const std::string& nick, unsigned& failed) {
    
    const std::string key = read_api_key();
    const std::string base = "https://api.pubg.com/shards/steam";
    const Json players = read_response(cpr::Get(cpr::Url{base + "/players"},
        cpr::Parameters{{"filter[playerNames]", nick}}, cpr::Timeout{6000},
        cpr::Header{{"Authorization", "Bearer " + key}, {"Accept", "application/vnd.api+json"}}));
        
    const Json& entries = players.at("data");
    if (!entries.is_array() || entries.empty()) throw std::runtime_error("Игрок не найден.");
    const Json& player = entries.at(0);
    const std::string account = player.at("id").get<std::string>();
    std::vector<Match> matches;
    std::vector<std::string> seen;
    for (const Json& item : player.at("relationships").at("matches").at("data")) {
        const std::string id = item.at("id").get<std::string>();
        if (id.empty() || id.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-") != std::string::npos)
            continue;
        bool duplicate = false;
        for (const std::string& seen_id : seen) {
            if (seen_id == id) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) continue;
        seen.push_back(id);
        try {
            const Json match = read_response(cpr::Get(cpr::Url{base + "/matches/" + id},
                cpr::Timeout{4000}, cpr::Header{{"Accept", "application/vnd.api+json"}}));
            const Json& attr = match.at("data").at("attributes");
            bool found = false;
            for (const Json& object : match.at("included")) {
                if (object.value("type", "") != "participant") continue;
                const Json& stats = object.at("attributes").at("stats");
                if (stats.value("playerId", "") != account) continue;
                Match row{attr.at("createdAt"), attr.at("mapName"), attr.at("gameMode"),
                    stats.at("winPlace"), stats.at("kills"), stats.at("damageDealt")};
                if (row.place < 1 || row.kills < 0 || row.damage < 0)
                    throw std::runtime_error("Некорректная статистика матча.");
                matches.push_back(row);
                found = true;
                break;
            }
            if (!found) ++failed;
        } catch (const std::exception&) {
            ++failed;
        }
    }

    if (failed && matches.empty()) throw std::runtime_error("Не удалось загрузить матчи. Повторите позже.");

    sort_matches(matches);

    if (matches.size() > 10) matches.resize(10);

    return matches;
}
}
