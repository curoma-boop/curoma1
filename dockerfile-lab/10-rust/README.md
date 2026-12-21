# Лабораторная работа: Приложение на Rust

**Выполнил:** Тимур

**Цель работы:** скомпилировать приложение на **Rust** в multi-stage образе (`rust:alpine` -> `alpine:latest`).

## Ход работы

```shell
cat Dockerfile
docker build -t df-rust .
docker run --rm df-rust
docker rmi df-rust
```

![Сборка и запуск Rust](img/01-build-run.png)

## Вывод

Бинарный файл на Rust скомпилирован через `rustc` и запущен в минимальном образе Alpine.
