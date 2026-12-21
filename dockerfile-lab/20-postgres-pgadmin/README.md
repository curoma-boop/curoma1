# Лабораторная работа: PostgreSQL + pgAdmin (Dockerfile)

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-pgadmin .
```

![Сборка образа df-pgadmin](img/02-docker-build.png)

## 3. Создание сети Docker

```shell
docker network create df-pga-net
```

![Создание сети df-pga-net](img/03-network-create.png)

## 4. Запуск PostgreSQL

```shell
docker run -d --name df-pg-pga --network df-pga-net -e POSTGRES_PASSWORD=postgres postgres:alpine
```

![Запуск контейнера PostgreSQL](img/04-run-postgres.png)

## 5. Запуск веб-клиента

```shell
docker run -d --name df-pgadmin --network df-pga-net -p 8093:80 df-pgadmin
```

![Запуск контейнера df-pgadmin](img/05-run-ui.png)

## 6. Проверка контейнеров в сети

```shell
docker ps --filter network=df-pga-net
```

![Контейнеры в сети df-pga-net](img/06-docker-ps.png)

## 7. Веб-интерфейс в браузере

![Веб-интерфейс](img/02-web-pgadmin.png)

## 8. Удаление контейнеров, сети и образа

```shell
docker rm -f -v df-pgadmin df-pg-pga && docker network rm df-pga-net && docker rmi df-pgadmin
```

![Очистка ресурсов](img/08-cleanup.png)
