# Лабораторная работа: MongoDB (NoSQL) в Docker

**Выполнил:** Тимур

**Цель работы:** запустить документно-ориентированную СУБД **MongoDB** (`mongo:latest`) в Docker, подключиться через интерактивную оболочку `mongosh` и выполнить CRUD-операции (создание, чтение с фильтрацией, обновление и удаление документов).

---

## 1. Проверка порта и запуск MongoDB

Проверил, что порт `27017` свободен, и запустил контейнер `my-mongo`:

```shell
netstat -aon | grep ":27017 " || echo "Порт 27017 свободен"
docker run -d --name my-mongo -p 27017:27017 mongo:latest
docker ps --filter name=my-mongo
docker images mongo
```

![Запуск контейнера MongoDB](img/01-docker-run.png)

## 2. Подключение в `mongosh` и добавление первого документа

Подключился к базе `myapp` через `mongosh`, проверил версию сервера и вставил первый документ в коллекцию `users` (база и коллекция создаются автоматически при первой вставке):

```shell
docker exec -it my-mongo mongosh myapp --quiet
```

```javascript
db.version()
db.users.insertOne({ name: "Тимур", age: 21, city: "Москва" })
db.users.find()
```

![Вставка первого документа в mongosh](img/02-mongosh-insert.png)

## 3. Фильтрация, изменение и удаление документов (CRUD)

Добавил ещё два документа через `insertMany`, выполнил поиск с условием `$gt` и проекцией полей, обновил возраст через `updateOne` (`$set`), удалил документ через `deleteOne` и проверил итоговое количество записей:

```javascript
db.users.insertMany([{ name: "Анна", age: 23, city: "Казань" }, { name: "Иван", age: 29, city: "Москва" }])
db.users.find({ age: { $gt: 22 } }, { _id: 0, name: 1, age: 1, city: 1 })
db.users.updateOne({ name: "Тимур" }, { $set: { age: 22 } })
db.users.deleteOne({ name: "Иван" })
db.users.countDocuments()
exit
```

![CRUD-операции с коллекцией users в mongosh](img/03-mongosh-crud.png)

## 4. Мониторинг, файлы хранилища WiredTiger и очистка

Посмотрел статистику контейнера, проверил версию `mongod` и файлы движка хранения WiredTiger в `/data/db`, затем остановил и удалил контейнер вместе с анонимными томами:

```shell
docker stats --no-stream my-mongo
docker exec my-mongo bash -c "mongod --version | head -n 1 && ls /data/db | head -n 8"
docker stop my-mongo && docker rm -v my-mongo
```

![docker stats, файлы WiredTiger и удаление контейнера](img/04-stats-cleanup.png)

## Вывод

Запустил документную СУБД MongoDB в Docker, освоил работу в оболочке `mongosh` и выполнил полный цикл CRUD-операций над документами коллекции `users` с использованием операторов фильтрации и проекции.
