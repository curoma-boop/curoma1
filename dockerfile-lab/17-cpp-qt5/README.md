# Лабораторная работа: Qt5 / C++ (Dockerfile)

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-qt5 .
```

![Сборка образа df-qt5](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run --rm df-qt5
```

![Запуск контейнера df-qt5](img/03-docker-run.png)

## 4. Удаление образа

```shell
docker rmi df-qt5
```

![Удаление образа df-qt5](img/04-docker-rmi.png)
