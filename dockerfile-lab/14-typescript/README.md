# Лабораторная работа: Приложение на TypeScript

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-typescript .
```

![Сборка образа df-typescript](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run --rm df-typescript
```

![Запуск контейнера df-typescript](img/03-docker-run.png)

## 4. Удаление образа

```shell
docker rmi df-typescript
```

![Удаление образа df-typescript](img/04-docker-rmi.png)
