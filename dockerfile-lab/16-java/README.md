# Лабораторная работа: Java (Dockerfile)

**Выполнил:** Тимур

**Цель работы:** скомпилировать Java-приложение в образе `eclipse-temurin:21-jdk-alpine` и запустить байт-код в `eclipse-temurin:21-jre-alpine`.

## Ход работы

```shell
cat Dockerfile
docker build -t df-java .
docker run --rm df-java
docker rmi df-java
```

![Multi-stage сборка и запуск Java](img/01-build-run.png)

## Вывод

Java-приложение скомпилировано через `javac` и запущено в JRE-образе.
