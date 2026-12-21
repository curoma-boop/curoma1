# Лабораторная работа: Консольное приложение на C++

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-cpp .
```

![Сборка образа df-cpp](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run --rm df-cpp
```

![Запуск контейнера df-cpp](img/03-docker-run.png)

## 4. Удаление образа

```shell
docker rmi df-cpp
```

![Удаление образа df-cpp](img/04-docker-rmi.png)
