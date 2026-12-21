# Лабораторная работа: Приложение на Ruby

**Выполнил:** Тимур

**Цель работы:** упаковать и запустить скрипт на **Ruby** в Docker-образе `ruby:alpine`.

## Ход работы

```shell
cat Dockerfile
docker build -t df-ruby .
docker run --rm df-ruby
docker rmi df-ruby
```

![Сборка и запуск Ruby](img/01-build-run.png)

## Вывод

Скрипт на Ruby успешно собран в образ `df-ruby` и выполнен в контейнере.
