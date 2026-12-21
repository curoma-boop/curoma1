# Лабораторная работа: Привет, Docker! (Dockerfile)

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-hello-world .
```

![Сборка образа df-hello-world](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run --rm df-hello-world
```

![Запуск контейнера df-hello-world](img/03-docker-run.png)

## 4. Удаление образа

```shell
docker rmi df-hello-world
```

![Удаление образа df-hello-world](img/04-docker-rmi.png)
