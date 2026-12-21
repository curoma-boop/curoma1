# Лабораторная работа: Статический сайт на веб-сервере Nginx

**Выполнил:** Тимур

**Цель работы:** упаковать собственный статический сайт `index.html` в образ `nginx:alpine` с помощью `Dockerfile`.

## 1. Сборка и запуск

```shell
cat Dockerfile
docker build -t df-my-site .
docker run -d --name df-my-site -p 8091:80 df-my-site
docker ps --filter name=df-my-site
```

![Сборка и запуск статического сайта](img/01-build-run.png)

## 2. Проверка в браузере и очистка

Открыл `http://localhost:8091/` в браузере:

![Сайт в браузере](img/02-web-site.png)

Проверил заголовки и удалил контейнер с образом:

```shell
curl -sI http://localhost:8091/ | head -n 5
docker rm -f df-my-site && docker rmi df-my-site
```

![Проверка curl и удаление](img/03-cleanup.png)

## Вывод

Статический сайт упакован в собственный Docker-образ на базе `nginx:alpine` и проверен в браузере.
