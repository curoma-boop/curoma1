# Лабораторная работа: Приложение на C# (.NET) с публикацией

**Выполнил:** Тимур

**Цель работы:** собрать консольное приложение на C# (.NET 8) с использованием multi-stage сборки (`sdk:8.0` -> `runtime:8.0`).

## Ход работы

```shell
cat Dockerfile
docker build -t df-dotnet .
docker run --rm df-dotnet
docker rmi df-dotnet
```

![Multi-stage сборка и запуск .NET](img/01-build-run.png)

## Вывод

Приложение на C# скомпилировано и опубликовано в компактный runtime-образ .NET 8.
