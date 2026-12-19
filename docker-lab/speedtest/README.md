# Лабораторная работа: сервер Speedtest в Docker

**Выполнил:** Тимур

**Цель работы:** запустить собственный сервер измерения пропускной способности сети **LibreSpeed** (`adolfintel/speedtest`) в Docker, открыть веб-интерфейс в браузере и провести замер задержки (Ping/Jitter), скорости скачивания и отдачи.

---

## 1. Проверка порта и запуск Speedtest

Проверил, что порт `158` свободен, и запустил контейнер `speedtest-server` с пробросом порта `158:80`:

```shell
netstat -aon | grep ":158 " || echo "Порт 158 свободен"
docker run -d -p 158:80 --name speedtest-server adolfintel/speedtest
docker ps --filter name=speedtest-server
docker images adolfintel/speedtest
```

![Запуск контейнера speedtest-server](img/01-docker-run.png)

## 2. Проведение теста скорости в браузере

Открыл `http://localhost:158/` в браузере — загрузилась стартовая страница LibreSpeed с кнопкой **Start**:

![Стартовая страница LibreSpeed](img/02-web-start.png)

Нажал **Start** и зафиксировал процесс выполнения замера пропускной способности:

![Выполнение теста скорости в LibreSpeed](img/03-web-running.png)

Дождался завершения замера (Ping, Jitter, Download и Upload). Поскольку клиент и контейнер работают на одной машине, тест измеряет пропускную способность виртуального сетевого моста Docker:

![Итоговый результат теста LibreSpeed](img/04-web-result.png)

## 3. Мониторинг сетевого трафика и удаление контейнера

Проверил объём переданного трафика в `NET I/O` через `docker stats --no-stream`, последние записи журнала Apache внутри контейнера и удалил контейнер:

```shell
docker stats --no-stream speedtest-server
docker logs speedtest-server 2>&1 | grep -v "empty.php" | tail -n 6
docker exec speedtest-server ls /var/www/html
docker stop speedtest-server && docker rm speedtest-server
```

![Статистика трафика, логи и удаление контейнера](img/05-stats-cleanup.png)

## Вывод

Запустил локальный сервер LibreSpeed (`adolfintel/speedtest`) в Docker и выполнил замер скорости в браузере на порту `158`. Убедился, что при локальном запуске измеряется внутренняя скорость виртуальной сети Docker, что подтверждается минимальным пингом и гигабитными показателями обмена в `NET I/O`.
