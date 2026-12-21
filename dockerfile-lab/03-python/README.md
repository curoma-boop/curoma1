# Лабораторная работа: Простое приложение на Python

**Выполнил:** Тимур

**Цель работы:** создать `Dockerfile` для запуска Python-скрипта `app.py` внутри образа `python:alpine`.

## Ход работы

```shell
cat Dockerfile
docker build -t df-python .
docker run --rm df-python
docker rmi df-python
```

![Сборка и запуск Python-приложения](img/01-build-run.png)

## Вывод

Собран образ `df-python` с приложением `app.py` и проверен его вывод в контейнере.
