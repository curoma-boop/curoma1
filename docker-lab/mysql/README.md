# Лабораторная работа: база данных MySQL в Docker

**Выполнил:** Тимур

**Цель работы:** запустить реляционную СУБД **MySQL 8** (`mysql:8`) в контейнере Docker с инициализацией базы и пользователя через переменные окружения, выполнить SQL-запросы под `root` и прикладным пользователем и проверить сохранность данных после перезапуска контейнера.

---

## 1. Проверка порта и запуск MySQL 8

Проверил, что порт `3306` свободен, и запустил контейнер `my-mysql`, передав пароли, имя базы `mydb` и пользователя `user` через переменные окружения:

```shell
netstat -aon | grep ":3306 " || echo "Порт 3306 свободен"
docker run -d --name my-mysql \
  -p 3306:3306 \
  -e MYSQL_ROOT_PASSWORD=rootpassword \
  -e MYSQL_DATABASE=mydb \
  -e MYSQL_USER=user \
  -e MYSQL_PASSWORD=password \
  mysql:8
docker ps --filter name=my-mysql
docker images mysql
```

![Запуск контейнера MySQL 8](img/01-docker-run.png)

## 2. Подключение под администратором `root`

Подключился к серверу клиентом `mysql` от имени `root`, проверил список созданных баз данных (`mydb` присутствует), версию сервера и учётные записи пользователей:

```shell
docker exec -it my-mysql mysql -u root -p
```

```sql
SHOW DATABASES;
SELECT version();
SELECT user, host FROM mysql.user;
exit
```

![Проверка баз данных и пользователей под root](img/02-mysql-root.png)

## 3. Создание таблицы и запросы под пользователем `user`

Подключился к базе `mydb` под пользователем `user` с кодировкой `utf8mb4`, создал таблицу `students`, добавил записи и выполнил выборку с агрегацией `COUNT(*)` и `AVG(score)` по учебным группам:

```shell
docker exec -it my-mysql mysql --default-character-set=utf8mb4 -u user -ppassword mydb
```

```sql
CREATE TABLE students (id INT AUTO_INCREMENT PRIMARY KEY, name VARCHAR(50), grp VARCHAR(10), score INT);
INSERT INTO students (name, grp, score) VALUES ('Тимур', 'IS-21', 95), ('Анна', 'IS-21', 89), ('Иван', 'IS-22', 78);
SELECT * FROM students;
SELECT grp, COUNT(*) AS cnt, AVG(score) AS avg_score FROM students GROUP BY grp;
exit
```

![Создание таблицы students и агрегирующий запрос](img/03-mysql-table.png)

## 4. Мониторинг, перезапуск и удаление контейнера

Проверил потребление ресурсов через `docker stats`, перезапустил контейнер `docker restart my-mysql` и убедился, что таблица `students` сохранилась в томе данных, после чего удалил контейнер вместе с томом:

```shell
docker stats --no-stream my-mysql
docker restart my-mysql && sleep 8 && docker exec my-mysql mysql -t --default-character-set=utf8mb4 -uuser -ppassword mydb -e "SELECT * FROM students;"
docker stop my-mysql && docker rm -v my-mysql
```

![Проверка сохранности данных после перезапуска и очистка](img/04-stats-restart-cleanup.png)

## Вывод

Развернул сервер MySQL 8 в Docker, настроил базу `mydb` и пользователя через переменные окружения, выполнил SQL-запросы с выборкой и группировкой `GROUP BY` и проверил сохранность данных при перезапуске контейнера.
