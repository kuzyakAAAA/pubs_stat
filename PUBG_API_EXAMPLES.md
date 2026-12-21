# Ответы PUBG API и сортировка матчей

Примеры сокращены, а идентификаторы вымышлены. Показаны поля, которые читает программа.

## 1. Поиск игрока по нику

Запрос `GET /shards/steam/players?filter[playerNames]=ExamplePlayer` возвращает ID аккаунта и список ID матчей. Программа сохраняет `data[0].id` как `account` и перебирает `data[0].relationships.matches.data`. [Документация PUBG API](https://documentation.pubg.com/en/getting-started.html#finding-the-player-account-id)

```json
{
  "data": [
    {
      "type": "player",
      "id": "account.example",
      "attributes": {
        "name": "ExamplePlayer"
      },
      "relationships": {
        "matches": {
          "data": [
            { "type": "match", "id": "match-a" },
            { "type": "match", "id": "match-b" },
            { "type": "match", "id": "match-c" }
          ]
        }
      }
    }
  ]
}
```

## 2. Детали матча по его ID

Запрос `GET /shards/steam/matches/match-a` возвращает общие данные матча в `data.attributes` и связанные объекты в `included`. Программа перебирает объекты типа `participant` и берёт статистику того, чей `playerId` совпадает с `account.example`. [Документация PUBG API](https://documentation.pubg.com/en/matches-endpoint.html)

```json
{
  "data": {
    "type": "match",
    "id": "match-a",
    "attributes": {
      "createdAt": "2026-12-17T17:00:00Z",
      "mapName": "Baltic_Main",
      "gameMode": "squad-fpp"
    }
  },
  "included": [
    {
      "type": "participant",
      "id": "participant-1",
      "attributes": {
        "stats": {
          "playerId": "account.other",
          "winPlace": 2,
          "kills": 5,
          "damageDealt": 320.0
        }
      }
    },
    {
      "type": "participant",
      "id": "participant-2",
      "attributes": {
        "stats": {
          "playerId": "account.example",
          "winPlace": 4,
          "kills": 3,
          "damageDealt": 251.42
        }
      }
    }
  ]
}
```

## Сортировка вставками по `createdAt`

Программа запрашивает детали для всех ID из списка. Из каждого успешного ответа она сохраняет `createdAt` в поле `Match::date`. Пусть даты трёх матчей расположены в таком порядке:

```text
Исходный список    A (17 дек.)   B (19 дек.)   C (18 дек.)
Вставляем B        B (19 дек.)   A (17 дек.)   C (18 дек.)
Вставляем C        B (19 дек.)   C (18 дек.)   A (17 дек.)
```

1. Начинаем со второго матча. Сохраняем B, сдвигаем более старый A вправо и вставляем B на первое место.
2. Сохраняем C и сдвигаем A вправо. B новее C, поэтому C вставляется между B и A.
3. Если даты двух матчей одинаковы, условие сравнения `<` ложно и их исходный порядок сохраняется.

После сортировки программа выводит до десяти матчей, от новых к старым.
