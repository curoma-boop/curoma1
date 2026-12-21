# Лабораторная работа: Оконное приложение на C++ и FLTK

**Выполнил:** Тимур

## 1. Просмотр Dockerfile

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/01-cat-dockerfile.png)

## 2. Сборка образа

```shell
docker build -t df-fltk .
```

![Сборка образа df-fltk](img/02-docker-build.png)

## 3. Запуск контейнера

```shell
docker run --rm df-fltk
```

![Запуск контейнера df-fltk](img/03-docker-run.png)

## 4. Удаление образа

```shell
docker rmi df-fltk
```

![Удаление образа df-fltk](img/04-docker-rmi.png)
