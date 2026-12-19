#include "pubg_data.h"

#include <nlohmann/json.hpp>

#include <iostream>

void print_matches(const std::vector<pubg::Match>& matches) {
    if (matches.empty()) {
        std::cout << "За последние 14 дней матчей нет.\n";
        return;
    }

    for (const pubg::Match& match : matches) {
        std::cout << match.date.substr(0, 10) << " | " << match.map << " | " << match.mode
                  << " | Место: " << match.place << " | Убийства: " << match.kills
                  << " | Урон: " << match.damage << '\n';
    }
}

int main() {
    std::cout << "Введите ник PUBG в Steam/Epic Games: ";
    std::string nick;

    if (!std::getline(std::cin, nick) || nick.empty()) {
        std::cerr << "Ник не указан.\n";
        return 1;
    }

    std::cout << '\n';
    
    try {
        unsigned failed = 0;
        const std::vector<pubg::Match> matches = pubg::load_matches(nick, failed);

        if (failed) std::cerr << "Матчей не загрузилось: " << failed << '\n';

        print_matches(matches);

    } catch (const nlohmann::json::exception&) {

        std::cerr << "PUBG API вернул ответ неизвестного формата.\n";
        return 1;

    } catch (const std::exception& error) {

        std::cerr << error.what() << '\n';
        return 1;

    }
}
