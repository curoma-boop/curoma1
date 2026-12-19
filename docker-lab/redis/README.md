# Лабораторная работа: Redis в Docker

**Выполнил:** Тимур

**Цель работы:** запустить резидентную СУБД «ключ — значение» **Redis** (`redis:alpine`) в Docker, подключиться через `redis-cli`, поработать со строками, счётчиками, списками и временем жизни ключей (`TTL`), а также проверить сохранение снимка `dump.rdb` при остановке контейнера.

---

## 1. Проверка порта и запуск Redis

Проверил, что порт `6379` свободен, и запустил контейнер `my-redis`:

```shell
netstat -aon | grep ":6379 " || echo "Порт 6379 свободен"
docker run -d --name my-redis -p 6379:6379 redis:alpine
docker ps --filter name=my-redis
docker images redis
```

![Запуск контейнера Redis](img/01-docker-run.png)

## 2. Работа со строками, счётчиком и списком в `redis-cli`

Подключился к серверу через `redis-cli` и выполнил операции со строками (`SET`/`GET`), атомарным счётчиком (`INCR`) и списком (`RPUSH`/`LRANGE`):

```shell
docker exec -it my-redis redis-cli
```

```redis
PING
SET name Timur
GET name
SET counter 10
INCR counter
INCR counter
RPUSH students Timur Anna Ivan
LRANGE students 0 -1
KEYS *
DBSIZE
```

![Операции с ключами в redis-cli](img/02-redis-cli.png)

## 3. Время жизни ключа (`TTL`) и удаление

Создал временный ключ `code` со сроком жизни 3 секунды (`EX 3`), проверил его автоматическое истечение (`TTL` → `-2`, `GET` → `(nil)`), затем удалил ключ `name` командой `DEL` и проверил `INFO keyspace`:

```redis
SET code 7391 EX 3
TTL code
GET code
TTL code
GET code
DEL name
INFO keyspace
exit
```

![Проверка TTL и удаления ключей](img/03-ttl-del.png)

## 4. Перезапуск контейнера, проверка `dump.rdb` и удаление

Остановил и заново запустил контейнер `my-redis`: при корректной остановке Redis сбрасывает данные на диск в `/data/dump.rdb` и восстанавливает их при старте. После проверки удалил контейнер вместе с томом:

```shell
docker stats --no-stream my-redis
docker stop my-redis && docker start my-redis
docker exec my-redis redis-cli LRANGE students 0 -1
docker exec my-redis ls -la /data
docker stop my-redis && docker rm -v my-redis
```

![Сохранение данных в dump.rdb при перезапуске и очистка](img/04-restart-cleanup.png)

## Вывод

Запустил Redis в Docker, выполнил основные операции со структурами данных и механизмом истечения ключей (`TTL`) в `redis-cli`, убедился в сохранении состояния в `dump.rdb` при перезапуске контейнера.
