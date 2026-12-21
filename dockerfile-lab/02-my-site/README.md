# Лабораторная работа: Статический сайт на веб-сервере Nginx

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-my-site .
```

![Сборка образа df-my-site](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run -d --name df-my-site -p 8091:80 df-my-site
```

![Запуск контейнера df-my-site](img/03-docker-run.png)

## 4. Проверка состояния контейнера

```shell
docker ps --filter name=df-my-site
```

![Статус контейнера df-my-site](img/04-docker-ps.png)

## 5. Проверка сайта в браузере и через curl

![Сайт в браузере](img/02-web-site.png)

```shell
curl -sI http://localhost:8091/ | head -n 5
```

![Проверка HTTP-заголовков через curl](img/06-curl.png)

## 6. Удаление контейнера и образа

```shell
docker rm -f df-my-site && docker rmi df-my-site
```

![Удаление контейнера и образа](img/07-cleanup.png)
