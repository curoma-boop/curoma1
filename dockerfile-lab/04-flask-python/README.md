# Лабораторная работа: Flask + Python (мини-проект)

**Выполнил:** Тимур

**Цель работы:** собрать веб-приложение на Flask в Docker-контейнере и проверить его работу в браузере.

## 1. Сборка и запуск

```shell
cat Dockerfile
docker build -t df-flask .
docker run -d --name df-flask -p 5000:5000 df-flask
docker ps --filter name=df-flask
```

![Сборка и запуск Flask](img/01-build-run.png)

## 2. Проверка в браузере и очистка

![Страница Flask в браузере](img/02-web-flask.png)

```shell
curl -s http://localhost:5000/
docker rm -f df-flask && docker rmi df-flask
```

![Проверка curl и удаление](img/03-cleanup.png)

## Вывод

Веб-приложение на Flask успешно собрано в образ `df-flask` и проверено на порту `5000`.
