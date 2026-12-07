# Speedtest

Порт `158` свободен. Контейнер запущен:

```bash
docker run -d -p 158:80 --name speedtest-server adolfintel/speedtest
```

Проверка `http://localhost:158` вернула HTTP `200`.

![Запуск Speedtest](terminal-output.svg)
