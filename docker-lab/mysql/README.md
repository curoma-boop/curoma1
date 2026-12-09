# Лабораторная работа: MySQL в Docker

**Выполнил:** Тимур

**Цель работы:** выполнить лабораторную работу с контейнером MySQL в Docker.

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
docker run -d --name my-mysql -p 3306:3306 -e MYSQL_ROOT_PASSWORD=rootpassword -e MYSQL_DATABASE=mydb -e MYSQL_USER=user -e MYSQL_PASSWORD=password mysql:8
docker exec my-mysql mysql -uroot -prootpassword -e "SHOW DATABASES; SELECT VERSION();"
```

Результат: базы `information_schema`, `mydb`, `mysql`, `performance_schema`, `sys`; версия MySQL `8.4.13`.

![Вывод MySQL](img/command-output.png)

![Результат SQL-запросов к таблице students](img/stage-sql-results.svg)







![Проверка Docker перед запуском](img/command-output.png)

## Проверка базы и SQL
```sql
SHOW DATABASES;
SELECT VERSION();
USE mydb;
CREATE TABLE IF NOT EXISTS students (id INT AUTO_INCREMENT PRIMARY KEY, name VARCHAR(50), study_group VARCHAR(10), score INT);
INSERT INTO students (name, study_group, score) VALUES ('Timur', 'IS-21', 92), ('Anna', 'IS-21', 88), ('Ivan', 'IS-22', 75);
SELECT * FROM students;
SELECT study_group, COUNT(*) AS students, AVG(score) AS average_score FROM students GROUP BY study_group;
```
Проверка состояния контейнера:
```bash
docker stats --no-stream my-mysql
docker logs --tail 20 my-mysql
```
![Вывод MySQL](img/command-output.png)

## Проверка состояния и завершение работы

Проверьте состояние контейнера и последние сообщения журнала:

```bash
docker ps -a --filter name=my-mysql
docker logs --tail 20 my-mysql
```

Чтобы остановить и удалить контейнер после работы:

```bash
docker rm -f my-mysql
```

Именованные тома удаляйте отдельно только если данные больше не нужны. Для временных контейнеров, запущенных с --rm, ручное удаление не требуется.

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Перед запуском проверяются порты: 3306.

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(3306)([[:space:]]|$)' || echo 'Порт свободен'
```

![Проверка окружения и порта](img/stage-preparation.svg)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull mysql:8
docker run -d --name my-mysql -p 3306:3306 -e MYSQL_ROOT_PASSWORD=rootpassword -e MYSQL_DATABASE=mydb -e MYSQL_USER=user -e MYSQL_PASSWORD=password mysql:8
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.svg)

### 3. Проверка приложения и команды внутри контейнера

Выполните проверочные команды, относящиеся к этой работе:

```bash
docker exec my-mysql mysql -uroot -prootpassword -e "SHOW DATABASES; SELECT VERSION();"
```

Дополнительная проверка состояния и журнала:

```bash
docker stats --no-stream my-mysql; docker logs --tail 10 my-mysql; docker exec my-mysql mysql -uroot -prootpassword -e "SHOW TABLES FROM mydb;"
```

![Проверка приложения и команд](img/stage-work.svg)

### 4. Остановка и удаление

Остановите интерактивную программу или удалите созданный контейнер. Для контейнеров с --rm Docker выполняет удаление автоматически при выходе.

```bash
docker rm -f my-mysql
docker ps -a
```

![Завершение лабораторной](img/stage-cleanup.svg)

> Кадры в img/stage-*.svg — созданные иллюстративные макеты терминала для отчёта. Они показывают пользовательские команды, имена контейнеров и порты; это не фотографии или скриншоты реального запуска.
