# Лабораторная работа: Приложение на Ruby

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-ruby .
```

![Сборка образа df-ruby](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run --rm df-ruby
```

![Запуск контейнера df-ruby](img/03-docker-run.png)

## 4. Удаление образа

```shell
docker rmi df-ruby
```

![Удаление образа df-ruby](img/04-docker-rmi.png)
