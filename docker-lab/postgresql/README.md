# Лабораторная работа: PostgreSQL в Docker

**Выполнил:** Тимур

**Цель работы:** запустить СУБД **PostgreSQL** (`postgres:alpine`) в контейнере Docker, подключиться через консольный клиент `psql`, создать таблицу, выполнить SQL-запросы и проверить сохранность данных при перезапуске контейнера.

---

## 1. Проверка порта и запуск PostgreSQL

Проверил, что стандартный порт `5432` свободен, и запустил контейнер `my-postgres` с паролем суперпользователя в переменной `POSTGRES_PASSWORD`:

```shell
netstat -aon | grep ":5432 " || echo "Порт 5432 свободен"
docker run -d --name my-postgres \
  -p 5432:5432 \
  -e POSTGRES_PASSWORD=mysecretpassword \
  postgres:alpine
docker ps --filter name=my-postgres
docker images postgres
```

![Запуск контейнера PostgreSQL](img/01-docker-run.png)

## 2. Подключение через `psql` и проверка баз данных

Подключился к серверу клиентом `psql` внутри контейнера, вывел список баз данных (`\l`) и версию сервера:

```shell
docker exec -it my-postgres psql -U postgres
```

```sql
\l
SELECT version();
```

![Список баз данных и версия PostgreSQL](img/02-psql-databases.png)

## 3. Создание таблицы и выполнение SQL-запросов

Создал таблицу `students`, добавил три записи, проверил выборку `SELECT * FROM students;` и список таблиц `\dt`:

```sql
CREATE TABLE students (id SERIAL PRIMARY KEY, name TEXT, grade INT);
INSERT INTO students (name, grade) VALUES ('Тимур', 5), ('Анна', 4), ('Иван', 5);
SELECT * FROM students;
\dt
exit
```

![Создание таблицы students и выборка данных](img/03-psql-table.png)

## 4. Мониторинг и процессы внутри контейнера

Посмотрел потребление памяти контейнером, последние сообщения лога сервера (`ready to accept connections`) и список рабочих процессов PostgreSQL:

```shell
docker stats --no-stream my-postgres
docker logs my-postgres 2>&1 | tail -n 6
docker exec my-postgres sh -c "cat /etc/os-release | head -n 3 && ps aux"
```

![docker stats, логи и процессы PostgreSQL](img/04-stats-inside.png)

## 5. Проверка сохранности данных при перезапуске и очистка

Остановил и заново запустил контейнер `my-postgres`, убедился, что записи в таблице `students` сохранились, после чего удалил контейнер вместе с его анонимным томом (`docker rm -v`):

```shell
docker stop my-postgres && docker start my-postgres
docker exec my-postgres psql -U postgres -c "SELECT * FROM students;"
docker stop my-postgres && docker rm -v my-postgres
docker ps -a --filter name=my-postgres
```

![Проверка сохранности данных после перезапуска и удаление](img/05-restart-cleanup.png)

## Вывод

Запустил сервер PostgreSQL в Docker, подключился через `psql`, создал и заполнил таблицу `students`, проверил сохранение данных в томе при остановке и повторном старте контейнера и корректно удалил контейнер вместе с томом.
