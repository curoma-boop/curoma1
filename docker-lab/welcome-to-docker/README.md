# Лабораторная работа: Welcome to Docker

**Выполнил:** Тимур

**Цель работы:** запустить учебный образ `docker/welcome-to-docker`, открыть его веб-страницу в браузере, зайти внутрь контейнера на базе Alpine Linux и выполнить команды исследования системы.

---

## 1. Проверка порта и запуск контейнера

Проверил, что порт `8088` свободен, и запустил контейнер `welcome-to-docker` с пробросом порта `8088:80`:

```shell
netstat -aon | grep ":8088 " || echo "Порт 8088 свободен"
docker run -d -p 8088:80 --name welcome-to-docker docker/welcome-to-docker
docker ps --filter name=welcome-to-docker
```

![Запуск контейнера welcome-to-docker](img/01-docker-run.png)

Открыл `http://localhost:8088/` в браузере — страница приветствия работает:

![Welcome to Docker в браузере](img/02-web-welcome.png)

## 2. Работа внутри контейнера

Образ собран на базе минимального дистрибутива Alpine Linux, поэтому для входа используется оболочка `/bin/sh`. Проверил ядро, релиз ОС и запущенные процессы:

```shell
docker exec -it welcome-to-docker /bin/sh
uname -a
cat /etc/os-release
ps aux
```

![Информация об ОС и процессы внутри контейнера](img/03-inside-os-top.png)

Обновил индекс пакетов `apk`, установил утилиты `fastfetch` и `tree`, после чего вывел дерево корневого каталога контейнера:

```shell
apk update && apk add --no-cache fastfetch tree
tree -L 1 /
```

![Установка пакетов через apk и дерево каталогов](img/04-apk-tree.png)

Запустил `fastfetch` внутри контейнера и вышел из оболочки командой `exit`:

```shell
fastfetch
exit
```

![Вывод fastfetch в Alpine Linux](img/05-fastfetch.png)

## 3. Остановка и удаление контейнера

После завершения проверки остановил и удалил контейнер:

```shell
docker stop welcome-to-docker && docker rm welcome-to-docker
docker ps -a --filter name=welcome-to-docker
```

![Удаление контейнера welcome-to-docker](img/06-cleanup.png)

## Вывод

Запустил контейнер `docker/welcome-to-docker`, проверил работу веб-страницы на порту `8088`, изучил структуру и процессы контейнера на базе Alpine Linux и установил дополнительные пакеты (`tree`, `fastfetch`) через пакетный менеджер `apk`.
