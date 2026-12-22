# PUBG Stat

## Сборка

Сборка проекта:

```code
cmake -S . -B build-terminal && cmake --build build-terminal --target pubg_stat
```

## Запуск

В файле `.env` хранится PUBG_API_KEY. Далее программа его считывает. 

```code
PUBG_API_KEY=ваш_ключ_PUBG_API
```

При запуске программа запрашивает ник игрока

```code
./build-terminal/pubg_stat
```

Программа выводит 10 последних матчей, от новых к старым
