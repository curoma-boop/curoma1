# Лабораторная работа: Pascal (Dockerfile)

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-pascal .
```

![Сборка образа df-pascal](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run --rm df-pascal
```

![Запуск контейнера df-pascal](img/03-docker-run.png)

## 4. Удаление образа

```shell
docker rmi df-pascal
```

![Удаление образа df-pascal](img/04-docker-rmi.png)
