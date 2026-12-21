# Лабораторная работа: Приложение на C# (.NET) с публикацией

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-dotnet .
```

![Сборка образа df-dotnet](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run --rm df-dotnet
```

![Запуск контейнера df-dotnet](img/03-docker-run.png)

## 4. Удаление образа

```shell
docker rmi df-dotnet
```

![Удаление образа df-dotnet](img/04-docker-rmi.png)
