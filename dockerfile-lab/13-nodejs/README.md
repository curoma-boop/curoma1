# Лабораторная работа: Node.js (Dockerfile)

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-nodejs .
```

![Сборка образа df-nodejs](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run --rm df-nodejs
```

![Запуск контейнера df-nodejs](img/03-docker-run.png)

## 4. Удаление образа

```shell
docker rmi df-nodejs
```

![Удаление образа df-nodejs](img/04-docker-rmi.png)
