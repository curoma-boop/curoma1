# Лабораторная работа: Приложение на TypeScript

**Выполнил:** Тимур

**Цель работы:** скомпилировать TypeScript (`app.ts`) в JavaScript через `tsc` и запустить результат в runtime-образе `node:alpine`.

## Ход работы

```shell
cat Dockerfile
docker build -t df-typescript .
docker run --rm df-typescript
docker rmi df-typescript
```

![Сборка и запуск TypeScript](img/01-build-run.png)

## Вывод

TypeScript-код скомпилирован в multi-stage образе и выполнен в Node.js.
