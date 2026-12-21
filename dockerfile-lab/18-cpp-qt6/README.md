# Лабораторная работа: Qt6 / C++ (Dockerfile)

**Выполнил:** Тимур

**Цель работы:** собрать C++-приложение с библиотекой **Qt6** (`qt6-base-dev`) внутри Docker.

## Ход работы

```shell
cat Dockerfile
docker build -t df-qt6 .
docker run --rm df-qt6
docker rmi df-qt6
```

![Сборка и запуск Qt6 C++](img/01-build-run.png)

## Вывод

Приложение на C++ с Qt6 успешно скомпилировано и запущено в контейнере.
