# Лабораторная работа: Node.js (Dockerfile)

**Выполнил:** Тимур

**Цель работы:** собрать образ на базе `node:alpine` для запуска JavaScript-приложения `app.js`.

## Ход работы

```shell
cat Dockerfile
docker build -t df-nodejs .
docker run --rm df-nodejs
docker rmi df-nodejs
```

![Сборка и запуск Node.js](img/01-build-run.png)

## Вывод

Образ `df-nodejs` собран и выполнен в контейнере.
