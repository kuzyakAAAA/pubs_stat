#include "pubg_data.h"
#include <nlohmann/json.hpp>
#include <iostream>

using Json = nlohmann::json;

void print_matches(const std::vector<Match>& matches) {
    if (matches.empty()) {
        std::cout << "За последние 14 дней матчей нет.\n";
        return;
    }

    for (const Match& match : matches) {
        match.print(std::cout);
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
        unsigned int failed = 0;
        const PubgClient client;
        const std::vector<Match> matches = client.load_matches(nick, failed);

        if (failed) std::cerr << "Матчей не загрузилось: " << failed << '\n';

        print_matches(matches);

    } catch (const Json::exception&) {

        std::cerr << "PUBG API вернул ответ неизвестного формата.\n";
        return 1;

    } catch (const std::exception& error) {

        std::cerr << error.what() << '\n';
        return 1;

    }
}
