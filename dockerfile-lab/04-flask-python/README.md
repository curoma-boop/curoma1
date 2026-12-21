# Лабораторная работа: Flask + Python (мини-проект)

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-flask .
```

![Сборка образа df-flask](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run -d --name df-flask -p 5000:5000 df-flask
```

![Запуск контейнера df-flask](img/03-docker-run.png)

## 4. Проверка состояния контейнера

```shell
docker ps --filter name=df-flask
```

![Статус контейнера df-flask](img/04-docker-ps.png)

## 5. Проверка в браузере и через curl

![Страница Flask в браузере](img/02-web-flask.png)

```shell
curl -s http://localhost:5000/
```

![Ответ Flask через curl](img/06-curl.png)

## 6. Удаление контейнера и образа

```shell
docker rm -f df-flask && docker rmi df-flask
```

![Удаление контейнера и образа](img/07-cleanup.png)
