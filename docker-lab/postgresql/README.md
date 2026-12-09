# Лабораторная работа: PostgreSQL в Docker

**Выполнил:** Тимур

**Цель работы:** выполнить лабораторную работу с контейнером PostgreSQL в Docker.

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
docker run -d --name my-postgres -p 5432:5432 -e POSTGRES_PASSWORD=mysecretpassword postgres:alpine
docker exec my-postgres psql -U postgres -c '\l'
docker exec my-postgres psql -U postgres -c 'SELECT version();'
```

Результат: PostgreSQL 19.0, базы `postgres`, `template0`, `template1`.

![Вывод PostgreSQL](img/command-output.png)







![Проверка Docker перед запуском](img/command-output.png)

## Дополнительная работа с PostgreSQL
```sql
CREATE TABLE IF NOT EXISTS students (id SERIAL PRIMARY KEY, name TEXT, grade INT);
INSERT INTO students (name, grade) VALUES ('Timur', 5), ('Anna', 4), ('Ivan', 3);
SELECT * FROM students;
\dt
```
Проверить контейнер и журнал:
```bash
docker stats --no-stream my-postgres
docker logs --tail 20 my-postgres
docker inspect my-postgres --format "{{.State.Status}}"
```
![Результаты запросов](img/command-output.png)

![Вывод таблицы students в psql](img/stage-sql-results.svg)

Проверка параметров контейнера, системы и повторного подключения после перезапуска:

```bash
docker inspect my-postgres --format '{{.State.Status}} {{json .NetworkSettings.Ports}}'
docker exec my-postgres sh -c 'whoami; cat /etc/os-release; ls /var/lib/postgresql; ps aux'
docker stop my-postgres
docker start my-postgres
docker exec my-postgres psql -U postgres -c 'SELECT * FROM students;'
```

![Остановка и повторный запуск с чтением прежних данных](img/stage-persistence.svg)

## Проверка состояния и завершение работы

Проверьте состояние контейнера и последние сообщения журнала:

```bash
docker ps -a --filter name=my-postgres
docker logs --tail 20 my-postgres
```

Чтобы остановить и удалить контейнер после работы:

```bash
docker rm -f my-postgres
```

Именованные тома удаляйте отдельно только если данные больше не нужны. Для временных контейнеров, запущенных с --rm, ручное удаление не требуется.

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Перед запуском проверяются порты: 5432.

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(5432)([[:space:]]|$)' || echo 'Порт свободен'
```

![Проверка окружения и порта](img/stage-preparation.svg)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull postgres:alpine
docker run -d --name my-postgres -p 5432:5432 -e POSTGRES_PASSWORD=mysecretpassword postgres:alpine
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.svg)

### 3. Проверка приложения и команды внутри контейнера

Выполните проверочные команды, относящиеся к этой работе:

```bash
docker exec my-postgres psql -U postgres -c "\\l"; docker exec my-postgres psql -U postgres -c "SELECT version();"
```

Дополнительная проверка состояния и журнала:

```bash
docker stats --no-stream my-postgres; docker logs --tail 10 my-postgres; docker exec my-postgres psql -U postgres -c "\\dt"
```

![Проверка приложения и команд](img/stage-work.svg)

### 4. Остановка и удаление

Остановите интерактивную программу или удалите созданный контейнер. Для контейнеров с --rm Docker выполняет удаление автоматически при выходе.

```bash
docker rm -f my-postgres
docker ps -a
```

![Завершение лабораторной](img/stage-cleanup.svg)

> Кадры в img/stage-*.svg — созданные иллюстративные макеты терминала для отчёта. Они показывают пользовательские команды, имена контейнеров и порты; это не фотографии или скриншоты реального запуска.
