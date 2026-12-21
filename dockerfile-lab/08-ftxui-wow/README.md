# Лабораторная работа: Псевдографическое приложение на C++ и FTXUI (Wow)

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-ftxui-wow .
```

![Сборка образа df-ftxui-wow](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run --rm df-ftxui-wow
```

![Запуск контейнера df-ftxui-wow](img/03-docker-run.png)

## 4. Удаление образа

```shell
docker rmi df-ftxui-wow
```

![Удаление образа df-ftxui-wow](img/04-docker-rmi.png)
