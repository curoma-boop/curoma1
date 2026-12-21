# Лабораторная работа: Pascal (Dockerfile)

**Выполнил:** Тимур

**Цель работы:** скомпилировать программу на языке **Pascal** с помощью Free Pascal Compiler (`fpc`) внутри Docker.

## Ход работы

```shell
cat Dockerfile
docker build -t df-pascal .
docker run --rm df-pascal
docker rmi df-pascal
```

![Сборка и запуск Pascal](img/01-build-run.png)

## Вывод

Программа на Pascal скомпилирована через `fpc` и выполнена в контейнере.
