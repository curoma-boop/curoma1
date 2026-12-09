# Лабораторная работа: MongoDB в Docker

**Выполнил:** Тимур

**Цель работы:** выполнить лабораторную работу с контейнером MongoDB в Docker.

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
docker run -d --name my-mongo -p 27017:27017 mongo:latest
docker exec my-mongo mongosh
```

Проверены создание базы `myapp`, коллекции `users`, вставка, поиск, фильтрация и обновление документа. После обновления возраст документа `Timur` равен `21`.

![Вывод MongoDB](img/command-output.png)

![Результат добавления и обновления документа](img/stage-crud-results.svg)







![Проверка Docker перед запуском](img/command-output.png)

## CRUD-проверка MongoDB
```javascript
show dbs
use myapp
db.users.insertOne({ name: "Timur", age: 20 })
db.users.find()
db.users.updateOne({ name: "Timur" }, { $set: { age: 21 } })
db.users.find({ age: { $gt: 18 } })
show collections
exit
```
![Вывод MongoDB](img/command-output.png)

## Проверка состояния и завершение работы

Проверьте состояние контейнера и последние сообщения журнала:

```bash
docker ps -a --filter name=my-mongo
docker logs --tail 20 my-mongo
```

Чтобы остановить и удалить контейнер после работы:

```bash
docker rm -f my-mongo
```

Именованные тома удаляйте отдельно только если данные больше не нужны. Для временных контейнеров, запущенных с --rm, ручное удаление не требуется.

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Перед запуском проверяются порты: 27017.

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(27017)([[:space:]]|$)' || echo 'Порт свободен'
```

![Проверка окружения и порта](img/stage-preparation.svg)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull mongo:latest
docker run -d --name my-mongo -p 27017:27017 mongo:latest
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.svg)

### 3. Проверка приложения и команды внутри контейнера

Выполните проверочные команды, относящиеся к этой работе:

```bash
docker exec my-mongo mongosh --quiet --eval "db.version()"; docker ps --filter name=my-mongo
```

Дополнительная проверка состояния и журнала:

```bash
docker stats --no-stream my-mongo; docker logs --tail 10 my-mongo; docker exec my-mongo mongosh --quiet --eval "show dbs"
```

![Проверка приложения и команд](img/stage-work.svg)

### 4. Остановка и удаление

Остановите интерактивную программу или удалите созданный контейнер. Для контейнеров с --rm Docker выполняет удаление автоматически при выходе.

```bash
docker rm -f my-mongo
docker ps -a
```

![Завершение лабораторной](img/stage-cleanup.svg)

> Кадры в img/stage-*.svg — созданные иллюстративные макеты терминала для отчёта. Они показывают пользовательские команды, имена контейнеров и порты; это не фотографии или скриншоты реального запуска.
