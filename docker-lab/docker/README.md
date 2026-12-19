# Лабораторная работа: базовые команды Docker CLI

**Выполнил:** Тимур

**Цель работы:** изучить основные команды Docker CLI: проверка версии и конфигурации движка, запуск проверочного образа `hello-world`, управление фоновыми контейнерами, просмотр журналов, инспекция метаданных и очистка ресурсов.

---

## 1. Проверка версии и информации о Docker Engine

Проверил версию клиента Docker и конфигурацию серверной части Docker Desktop:

```shell
docker --version
docker info | head -n 22
```

![Версия и сведения о Docker Engine](img/01-version-info.png)

## 2. Тестовый контейнер `hello-world`

Запустил официальный проверочный контейнер `hello-world`, который выводит диагностическое сообщение и завершает работу с кодом `0`:

```shell
docker run --name hello-test hello-world
docker ps -a --filter name=hello-test
```

![Запуск контейнера hello-world](img/02-hello-world.png)

## 3. Фоновый контейнер, логи и `docker inspect`

Запустил фоновый контейнер `alpine-test`, проверил его статус, прочитал вывод из журнала `docker logs` и получил IP-адрес и состояние контейнера через `docker inspect`:

```shell
docker run -d --name alpine-test alpine:latest sh -c "echo Docker CLI OK && sleep 60"
docker ps --filter name=alpine-test
docker logs alpine-test
docker inspect -f "ID={{.Id}} IP={{range .NetworkSettings.Networks}}{{.IPAddress}}{{end}} State={{.State.Status}}" alpine-test
```

![Работа с фоновым контейнером и docker inspect](img/03-alpine-inspect.png)

## 4. Оценка дискового пространства и удаление контейнеров

Проверил занятое образами, контейнерами и томами место через `docker system df`, после чего удалил созданные тестовые контейнеры:

```shell
docker system df
docker rm -f hello-test alpine-test
docker ps -a --filter name=hello-test --filter name=alpine-test
```

![docker system df и удаление тестовых контейнеров](img/04-df-cleanup.png)

## Вывод

Выполнил базовые операции Docker CLI: проверил состояние Docker Engine, запустил одноразовый и фоновый контейнеры, изучил журналы, сетевые настройки через `docker inspect`, сводку использования диска `docker system df` и удалил контейнеры после завершения работы.
