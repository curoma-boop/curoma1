# Лабораторная работа: PostgreSQL + CloudBeaver (Dockerfile)

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-cloudbeaver .
```

![Сборка образа df-cloudbeaver](img/02-docker-build.png)

## 3. Создание сети Docker

```shell
docker network create df-cb-net
```

![Создание сети df-cb-net](img/03-network-create.png)

## 4. Запуск PostgreSQL

```shell
docker run -d --name df-pg-cb --network df-cb-net -e POSTGRES_PASSWORD=postgres postgres:alpine
```

![Запуск контейнера PostgreSQL](img/04-run-postgres.png)

## 5. Запуск веб-клиента

```shell
docker run -d --name df-cb --network df-cb-net -p 8978:8978 df-cloudbeaver
```

![Запуск контейнера df-cb](img/05-run-ui.png)

## 6. Проверка контейнеров в сети

```shell
docker ps --filter network=df-cb-net
```

![Контейнеры в сети df-cb-net](img/06-docker-ps.png)

## 7. Веб-интерфейс в браузере

![Веб-интерфейс](img/02-web-cloudbeaver.png)

## 8. Удаление контейнеров, сети и образа

```shell
docker rm -f -v df-cb df-pg-cb && docker network rm df-cb-net && docker rmi df-cloudbeaver
```

![Очистка ресурсов](img/08-cleanup.png)
