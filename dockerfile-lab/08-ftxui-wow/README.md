# Лабораторная работа: Псевдографическое приложение на C++ и FTXUI (Wow)

**Выполнил:** Тимур

**Цель работы:** создать дашборд с прогресс-барами (`gauge`) и рамками (`window`) на C++ и FTXUI в Docker.

## Ход работы

```shell
cat Dockerfile
docker build -t df-ftxui-wow .
docker run --rm df-ftxui-wow
docker rmi df-ftxui-wow
```

![Сборка и запуск FTXUI Wow](img/01-build-run.png)

## Вывод

Собрано и запущено расширенное псевдографическое приложение на базе FTXUI.
