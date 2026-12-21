# Лабораторная работа: PostgreSQL + Adminer (Dockerfile)

**Выполнил:** Тимур

**Цель работы:** собрать образ Adminer из `Dockerfile`, подключить его к контейнеру PostgreSQL в общей сети Docker `df-adm-net` и открыть веб-интерфейс подключения.

## 1. Сборка и запуск связки

```shell
cat Dockerfile
docker build -t df-adminer .
docker network create df-adm-net
docker run -d --name df-pg-adm --network df-adm-net -e POSTGRES_PASSWORD=postgres -e POSTGRES_DB=labdb postgres:alpine
docker run -d --name df-adm --network df-adm-net -p 8092:8080 df-adminer
docker ps --filter network=df-adm-net
```

![Сборка и запуск PostgreSQL + Adminer](img/01-build-run.png)

## 2. Проверка в браузере и очистка

![Adminer с подключением к PostgreSQL](img/02-web-adminer.png)

```shell
docker rm -f -v df-adm df-pg-adm && docker network rm df-adm-net && docker rmi df-adminer
```

![Удаление контейнеров и сети](img/03-cleanup.png)

## Вывод

Связка PostgreSQL + Adminer развёрнута в изолированной сети Docker и проверена в браузере.
