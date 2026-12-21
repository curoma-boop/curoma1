# Лабораторная работа: PostgreSQL + CloudBeaver (Dockerfile)

**Выполнил:** Тимур

**Цель работы:** собрать образ **CloudBeaver** из `Dockerfile`, запустить его в общей сети с PostgreSQL и проверить веб-интерфейс в браузере.

## 1. Сборка и запуск связки

```shell
cat Dockerfile
docker build -t df-cloudbeaver .
docker network create df-cb-net
docker run -d --name df-pg-cb --network df-cb-net -e POSTGRES_PASSWORD=postgres postgres:alpine
docker run -d --name df-cb --network df-cb-net -p 8978:8978 df-cloudbeaver
docker ps --filter network=df-cb-net
```

![Сборка и запуск PostgreSQL + CloudBeaver](img/01-build-run.png)

## 2. Проверка в браузере и очистка

![Веб-интерфейс CloudBeaver](img/02-web-cloudbeaver.png)

```shell
docker rm -f -v df-cb df-pg-cb && docker network rm df-cb-net && docker rmi df-cloudbeaver
```

![Удаление контейнеров и сети](img/03-cleanup.png)

## Вывод

Связка PostgreSQL + CloudBeaver собрана и запущена в сети Docker, веб-интерфейс проверен на порту `8978`.
