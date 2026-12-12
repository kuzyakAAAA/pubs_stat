#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

#include <cstdlib>
#include <iostream>
#include <string>

int main() {
    // ключ только из окружения: в исходниках и в git его быть не должно
    const char* key = std::getenv("PUBG_API_KEY");
    if (key == nullptr) {
        std::cerr << "переменная PUBG_API_KEY не задана\n";
        return 1;
    }

    // пока захардкожено; на этапе 3 вынесем в аргументы или настройки
    const std::string platform = "steam";
    const std::string nick = "ТВОЙ_НИК";

    cpr::Response r = cpr::Get(
        cpr::Url{"https://api.pubg.com/shards/" + platform + "/players"},
        cpr::Header{
            {"Authorization", std::string("Bearer ") + key},
            {"Accept", "application/vnd.api+json"}
        },
        // параметры отдельно, чтобы cpr сам экранировал скобки и спецсимволы ника
        cpr::Parameters{{"filter[playerNames]", nick}}
    );

    // 0 значит, что HTTP-ответа нет вообще: нет сети, DNS, TLS
    if (r.status_code == 0) {
        std::cerr << "сетевая ошибка: " << r.error.message << "\n";
        return 1;
    }

    std::cout << "HTTP " << r.status_code << "\n";
    // сколько запросов осталось в текущей минуте: пригодится при отладке лимита
    std::cout << "осталось запросов: " << r.header["X-RateLimit-Remaining"] << "\n";

    if (r.status_code != 200) {
        // тело ошибки тоже JSON, в нём сервер объясняет причину
        std::cerr << r.text << "\n";
        return 1;
    }

    try {
        nlohmann::json j = nlohmann::json::parse(r.text);
        std::cout << j.dump(2) << "\n";
    } catch (const nlohmann::json::parse_error& e) {
        // если пришёл не JSON (например, HTML-страница прокси), лучше узнать это явно
        std::cerr << "ответ не JSON: " << e.what() << "\n";
        return 1;
    }
}