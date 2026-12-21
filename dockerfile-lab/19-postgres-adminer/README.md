# Лабораторная работа: PostgreSQL + Adminer (Dockerfile)

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-adminer .
```

![Сборка образа df-adminer](img/02-docker-build.png)

## 3. Создание сети Docker

```shell
docker network create df-adm-net
```

![Создание сети df-adm-net](img/03-network-create.png)

## 4. Запуск PostgreSQL

```shell
docker run -d --name df-pg-adm --network df-adm-net -e POSTGRES_PASSWORD=postgres postgres:alpine
```

![Запуск контейнера PostgreSQL](img/04-run-postgres.png)

## 5. Запуск веб-клиента

```shell
docker run -d --name df-adm --network df-adm-net -p 8092:8080 df-adminer
```

![Запуск контейнера df-adm](img/05-run-ui.png)

## 6. Проверка контейнеров в сети

```shell
docker ps --filter network=df-adm-net
```

![Контейнеры в сети df-adm-net](img/06-docker-ps.png)

## 7. Веб-интерфейс в браузере

![Веб-интерфейс](img/02-web-adminer.png)

## 8. Удаление контейнеров, сети и образа

```shell
docker rm -f -v df-adm df-pg-adm && docker network rm df-adm-net && docker rmi df-adminer
```

![Очистка ресурсов](img/08-cleanup.png)
