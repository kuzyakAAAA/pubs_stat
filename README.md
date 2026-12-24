# PUBG Stat

## Сборка

Сборка проекта:

```code
cmake -S . -B build && cmake --build build --target pubg_stat
```

## Запуск

В файле `.env` хранится PUBG_API_KEY. Далее программа его считывает.

```code
PUBG_API_KEY=ваш_ключ_PUBG_API
```

При запуске программа запрашивает ник игрока

```code
./build/pubg_stat
```

Программа выводит 10 последних матчей, от новых к старым
