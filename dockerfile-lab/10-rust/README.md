# Лабораторная работа: Приложение на Rust

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-rust .
```

![Сборка образа df-rust](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run --rm df-rust
```

![Запуск контейнера df-rust](img/03-docker-run.png)

## 4. Удаление образа

```shell
docker rmi df-rust
```

![Удаление образа df-rust](img/04-docker-rmi.png)
