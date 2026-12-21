# Лабораторная работа: Простое приложение на Python

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-python .
```

![Сборка образа df-python](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run --rm df-python
```

![Запуск контейнера df-python](img/03-docker-run.png)

## 4. Удаление образа

```shell
docker rmi df-python
```

![Удаление образа df-python](img/04-docker-rmi.png)
