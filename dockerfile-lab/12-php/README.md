# Лабораторная работа: Приложение на PHP

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-php .
```

![Сборка образа df-php](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run --rm df-php
```

![Запуск контейнера df-php](img/03-docker-run.png)

## 4. Удаление образа

```shell
docker rmi df-php
```

![Удаление образа df-php](img/04-docker-rmi.png)
