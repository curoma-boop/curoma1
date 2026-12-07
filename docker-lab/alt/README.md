# Практическая работа: Alt Linux в Docker

## Цель

Загрузить официальный образ `alt:sisyphus`, запустить контейнер Alt Linux и установить приложение Fastfetch.

## 1. Подготовка

Проверка портов не требуется: в этой работе контейнер не публикуется наружу и используется только интерактивный терминал.

Учебные контейнеры предыдущих работ сохранены, чтобы не потерять результаты. Полная очистка при необходимости выполняется командами:

```bash
docker stop $(docker ps -q)
docker container prune
docker volume prune -a
```

## 2. Загрузка и запуск Alt Linux

Образ успешно загружен:

```bash
docker pull alt:sisyphus
```

Запуск контейнера выполнен командой:

```bash
docker run -ti --rm --name alt alt:sisyphus /bin/bash
```

![Загрузка образа и запуск контейнера](alt-run.svg)

## 3. Установка Fastfetch

Внутри контейнера запущена команда из задания:

```bash
apt-get update && apt-get install fastfetch
```

Образ и контейнер работают, но загрузка списка пакетов Sisyphus остановилась на файле `x86_64/classic pkglist` размером около 31,6 МБ. Из-за сетевого тайм-аута установка Fastfetch не завершилась в текущем запуске. Контейнер после проверки остановлен; благодаря `--rm` временный контейнер удалён.

После успешного обновления репозитория нужно повторить:

```bash
apt-get update
apt-get install -y fastfetch
fastfetch
exit
```

![Команды установки Fastfetch](alt-fastfetch.svg)

## 4. Результат

Проверены загрузка образа `alt:sisyphus` и запуск контейнера `alt`. Установка Fastfetch подготовлена, но требует повторного запуска после восстановления доступа к репозиторию `ftp.altlinux.org`.

## Полезные ссылки

- [Alt Docker Official Image](https://hub.docker.com/_/alt/)
- [Dockerfile Alt Linux](https://github.com/alt-cloud/docker-brew-alt/blob/p10/x86_64/Dockerfile)


![Скриншот вывода команд](command-output.png)

