# Лабораторная работа: Приложение на PHP

**Выполнил:** Тимур

**Цель работы:** создать `Dockerfile` на базе `php:cli-alpine` и выполнить PHP-скрипт в контейнере.

## Ход работы

```shell
cat Dockerfile
docker build -t df-php .
docker run --rm df-php
docker rmi df-php
```

![Сборка и запуск PHP](img/01-build-run.png)

## Вывод

PHP-приложение собрано в образ `df-php` и корректно отработало в контейнере.
