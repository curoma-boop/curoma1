# Лабораторная работа: PostgreSQL + pgAdmin (Dockerfile)

**Выполнил:** Тимур

**Цель работы:** собрать образ **pgAdmin 4** из `Dockerfile` с преднастроенными учётными данными, запустить его в одной сети с PostgreSQL и открыть веб-интерфейс в браузере.

## 1. Сборка и запуск связки

```shell
cat Dockerfile
docker build -t df-pgadmin .
docker network create df-pga-net
docker run -d --name df-pg-pga --network df-pga-net -e POSTGRES_PASSWORD=postgres postgres:alpine
docker run -d --name df-pgadmin --network df-pga-net -p 8093:80 df-pgadmin
docker ps --filter network=df-pga-net
```

![Сборка и запуск PostgreSQL + pgAdmin](img/01-build-run.png)

## 2. Проверка в браузере и очистка

![Страница входа pgAdmin 4](img/02-web-pgadmin.png)

```shell
docker rm -f -v df-pgadmin df-pg-pga && docker network rm df-pga-net && docker rmi df-pgadmin
```

![Удаление контейнеров и сети](img/03-cleanup.png)

## Вывод

Связка PostgreSQL + pgAdmin 4 собрана и запущена в сети Docker, веб-интерфейс проверен на порту `8093`.
