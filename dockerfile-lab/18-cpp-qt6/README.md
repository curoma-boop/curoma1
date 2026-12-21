# Лабораторная работа: Qt6 / C++ (Dockerfile)

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-qt6 .
```

![Сборка образа df-qt6](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run --rm df-qt6
```

![Запуск контейнера df-qt6](img/03-docker-run.png)

## 4. Удаление образа

```shell
docker rmi df-qt6
```

![Удаление образа df-qt6](img/04-docker-rmi.png)
