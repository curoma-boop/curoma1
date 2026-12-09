# Лабораторная работа: Redis в Docker

**Выполнил:** Тимур

**Цель работы:** выполнить лабораторную работу с контейнером Redis в Docker.

---

## Подготовка окружения

Сначала убедитесь, что Docker доступен, проверьте список контейнеров и образов. Перед запуском проверьте, что порт выбранной работы свободен. Не удаляйте контейнеры и тома других лабораторных работ.

```bash
docker version
docker ps -a
docker images
```

Для проверки портов в Linux/WSL используйте `ss -ltn`; в PowerShell — `Get-NetTCPConnection`.


```bash
docker run -d --name my-redis -p 6379:6379 redis:alpine
docker exec my-redis redis-cli ping
docker exec my-redis redis-cli SET key value
docker exec my-redis redis-cli GET key
```

Результат: `PONG`, `OK`, `value`.

![Вывод Redis](img/command-output.png)







![Проверка Docker перед запуском](img/command-output.png)

## Проверка команд Redis
```text
PING
SET key value
GET key
```
Ожидаемые ответы Redis: `PONG`, `OK`, затем значение `value`.
```bash
docker stats --no-stream my-redis
docker logs --tail 20 my-redis
docker inspect my-redis --format "{{.State.Status}} {{json .NetworkSettings.Ports}}"
```
![Проверка Redis](img/command-output.png)

Дополнительно проверены счётчик, список и время жизни ключа:

```bash
docker exec my-redis redis-cli SET counter 10
docker exec my-redis redis-cli INCR counter
docker exec my-redis redis-cli RPUSH students Timur Anna Ivan
docker exec my-redis redis-cli LRANGE students 0 -1
docker exec my-redis redis-cli SET code 1234 EX 10
docker exec my-redis redis-cli TTL code
docker exec my-redis redis-cli DEL code
docker exec my-redis redis-cli INFO keyspace
```

![Ответы Redis на команды и операции с ключами](img/stage-key-results.svg)

## Проверка состояния и завершение работы

Проверьте состояние контейнера и последние сообщения журнала:

```bash
docker ps -a --filter name=my-redis
docker logs --tail 20 my-redis
```

Чтобы остановить и удалить контейнер после работы:

```bash
docker rm -f my-redis
```

Именованные тома удаляйте отдельно только если данные больше не нужны. Для временных контейнеров, запущенных с --rm, ручное удаление не требуется.

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Перед запуском проверяются порты: 6379.

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(6379)([[:space:]]|$)' || echo 'Порт свободен'
```

![Проверка окружения и порта](img/stage-preparation.svg)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull redis:alpine
docker run -d --name my-redis -p 6379:6379 redis:alpine
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.svg)

### 3. Проверка приложения и команды внутри контейнера

Выполните проверочные команды, относящиеся к этой работе:

```bash
docker exec my-redis redis-cli PING; docker exec my-redis redis-cli SET key value; docker exec my-redis redis-cli GET key
```

Дополнительная проверка состояния и журнала:

```bash
docker stats --no-stream my-redis; docker logs --tail 10 my-redis; docker exec my-redis redis-cli INFO keyspace
```

![Проверка приложения и команд](img/stage-work.svg)

### 4. Остановка и удаление

Остановите интерактивную программу или удалите созданный контейнер. Для контейнеров с --rm Docker выполняет удаление автоматически при выходе.

```bash
docker rm -f my-redis
docker ps -a
```

![Завершение лабораторной](img/stage-cleanup.svg)

> Кадры в img/stage-*.svg — созданные иллюстративные макеты терминала для отчёта. Они показывают пользовательские команды, имена контейнеров и порты; это не фотографии или скриншоты реального запуска.
