# Лабораторная работа: Alt Linux в Docker

**Выполнил:** Тимур

**Цель работы:** скачать официальный образ российского дистрибутива **Alt Linux** (`alt:sisyphus`), запустить интерактивный контейнер, переключить репозиторий пакетов на быстрое зеркало, установить `fastfetch` через `apt-get` и проверить автоматическое удаление контейнера с флагом `--rm`.

---

## 1. Загрузка образа `alt:sisyphus`

Загрузил официальный образ `alt:sisyphus` из Docker Hub и проверил его в списке образов:

```shell
docker pull alt:sisyphus
docker images alt
```

![Загрузка образа alt:sisyphus](img/01-docker-pull.png)

## 2. Запуск контейнера и проверка системы

Запустил интерактивный контейнер с флагом `--rm` и проверил сведения о дистрибутиве и ядре:

```shell
docker run -ti --rm --name alt alt:sisyphus /bin/bash
cat /etc/os-release
uname -a
```

![Информация о системе Alt Linux Sisyphus](img/02-inside-info.png)

## 3. Переключение зеркала репозитория и установка Fastfetch

Стандартное зеркало `ftp.altlinux.org` отдаёт индексы пакетов Sisyphus медленно, поэтому закомментировал основной источник в `/etc/apt/sources.list.d/alt.list` и включил HTTP-зеркало `mirror.datacenter.by` в `/etc/apt/sources.list.d/dcby.list`:

```shell
sed -i 's/^rpm/#rpm/' /etc/apt/sources.list.d/alt.list
sed -i 's|^#rpm \[alt\] http\(.*Sisyphus/x86_64 classic\)|rpm [alt] http\1|; s|^#rpm \[alt\] http\(.*Sisyphus/noarch classic\)|rpm [alt] http\1|' /etc/apt/sources.list.d/dcby.list
grep -h '^rpm' /etc/apt/sources.list.d/*.list
```

![Переключение источников пакетов на зеркало mirror.datacenter.by](img/03-mirror.png)

Обновил списки пакетов и установил `fastfetch` через `apt-get`:

```shell
apt-get update && apt-get install -y fastfetch
```

![Установка fastfetch в Alt Linux](img/04-apt-install.png)

## 4. Запуск Fastfetch и выход из контейнера

Запустил `fastfetch`, после чего вышел из оболочки командой `exit`. Благодаря флагу `--rm` контейнер автоматически удалился сразу после завершения сессии:

```shell
fastfetch
exit
docker ps -a --filter name=^/alt$
```

![Вывод fastfetch в Alt Linux и проверка удаления контейнера](img/05-fastfetch.png)

## Вывод

Запустил контейнер российского дистрибутива Alt Linux (ветка Sisyphus), настроил быстрое HTTP-зеркало репозитория пакетов, установил и запустил `fastfetch` через `apt-get` и убедился, что временный контейнер с параметром `--rm` автоматически удаляется при выходе.
