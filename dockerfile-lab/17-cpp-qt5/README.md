# Лабораторная работа: Qt5 / C++ (Dockerfile)

**Выполнил:** Тимур

**Цель работы:** собрать C++-приложение с библиотекой **Qt5** (`qtbase5-dev`) внутри Docker.

## Ход работы

```shell
cat Dockerfile
docker build -t df-qt5 .
docker run --rm df-qt5
docker rmi df-qt5
```

![Сборка и запуск Qt5 C++](img/01-build-run.png)

## Вывод

Приложение на C++ с Qt5 успешно скомпилировано и запущено в контейнере.
