# Лабораторная работа: Консольное приложение на C++ и FTXUI

**Выполнил:** Тимур

**Цель работы:** собрать псевдографическое TUI-приложение на C++ с библиотекой **FTXUI** внутри Docker-образа.

## Ход работы

```shell
cat Dockerfile
docker build -t df-ftxui .
docker run --rm df-ftxui
docker rmi df-ftxui
```

![Сборка и запуск FTXUI](img/01-build-run.png)

## Вывод

Библиотека FTXUI скомпилирована через CMake внутри контейнера, TUI-интерфейс корректно выведен в терминал.
