# Лабораторная работа: Консольное приложение на C++ и FTXUI

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-ftxui .
```

![Сборка образа df-ftxui](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run --rm df-ftxui
```

![Запуск контейнера df-ftxui](img/03-docker-run.png)

## 4. Удаление образа

```shell
docker rmi df-ftxui
```

![Удаление образа df-ftxui](img/04-docker-rmi.png)
