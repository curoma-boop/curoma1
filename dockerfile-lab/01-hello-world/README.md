# Лабораторная работа: Привет, Docker! (Dockerfile)

**Выполнил:** Тимур

**Цель работы:** создать свой первый `Dockerfile` на базе `alpine:latest`, собрать образ командой `docker build` и запустить контейнер.

## Ход работы

Создал `Dockerfile` и выполнил сборку и запуск:

```shell
cat Dockerfile
docker build -t df-hello-world .
docker run --rm df-hello-world
docker rmi df-hello-world
```

![Сборка и запуск df-hello-world](img/01-build-run.png)

## Вывод

Собран собственный образ из `Dockerfile` и успешно выведено сообщение из контейнера.
