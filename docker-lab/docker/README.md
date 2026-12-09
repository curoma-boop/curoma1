### [Вернуться на Главную](/README.md)

# Лабораторная работа: Welcome to Docker

**Выполнил:** Тимур

**Цель работы:** запустить готовый образ `docker/welcome-to-docker`, открыть его в браузере, зайти внутрь контейнера и выполнить несколько команд Linux.

---

## Подготовка окружения

Сначала убедитесь, что Docker доступен, проверьте список контейнеров и образов. Перед запуском проверьте, что порт выбранной работы свободен. Не удаляйте контейнеры и тома других лабораторных работ.

```bash
docker version
docker ps -a
docker images
```

Для проверки портов в Linux/WSL используйте `ss -ltn`; в PowerShell — `Get-NetTCPConnection`.


![Проверка Docker перед запуском](img/command-output.png)

## 1. Подготовка (чистый лист)

Проверил контейнеры и образы перед запуском. Рабочие контейнеры других лабораторных не удалялись. Команда `docker container prune -f` ниже удаляет все остановленные контейнеры на выбранном Docker-хосте, поэтому её запускают только в одноразовой учебной среде.

```bash
docker ps -a
# Нельзя массово останавливать чужие учебные контейнеры.
# Не используйте docker rm -f $(docker ps -aq): это удалит контейнеры всех работ.
# docker volume prune -f удалит все неиспользуемые тома; сначала проверьте docker volume ls.
docker ps -a
docker images
```

Порт `8088` перед запуском проверяется отдельно ниже.



## 2. Проверка порта 8088

Я работаю на Windows, поэтому использовал `netstat` с `findstr`. Команда ничего не вернула, значит порт свободен:

```powershell
netstat -aon | findstr :8088
```



## 3. Запуск контейнера

Создал и запустил контейнер из образа `docker/welcome-to-docker`, пробросив порт 8088 хоста на порт 80 контейнера:

```bash
docker run -d -p 8088:80 --name welcome-to-docker docker/welcome-to-docker
docker ps
```

![Запуск контейнера: docker ps](img/docker_ps.png)

Открыл [http://localhost:8088](http://localhost:8088) в браузере. Страница приветствия работает:

![Страница в браузере](img/web_welcome.png)



## 4. Работа внутри контейнера

Зашёл в контейнер. В нём используется Alpine Linux, поэтому оболочка — `sh`, а не `bash`:

```bash
docker exec -it welcome-to-docker /bin/sh
```

### Информация об ОС

```bash
uname -a
cat /etc/os-release
```

![uname](img/uname.png)

![os-release](img/os_release.png)

### Диспетчер ресурсов `top`

Внутри контейнера работают процессы Nginx — мастер и воркеры.

```bash
top
```

![top](img/top.png)

### Обновление пакетов и установка приложений

```bash
apk update && apk upgrade
apk add fastfetch tree
```

![apk update](img/apk_update.png)

![apk upgrade](img/apk_upgrade.png)


### Структура каталогов

```bash
tree -L 1 /
```

![tree](img/tree.png)

### `fastfetch`

```bash
fastfetch
```

![fastfetch](img/fastfetch.png)

После выполнения команд вышел из контейнера:

```bash
exit
```



## Вывод

Запустил готовый образ `docker/welcome-to-docker`, проверил его в браузере и поработал внутри контейнера на Alpine Linux: посмотрел информацию об ОС и процессы, обновил пакеты и установил новые приложения через `apk`.


![Скриншот вывода команд](img/command-output.png)

## Проверка состояния и завершение работы

Проверьте состояние контейнера и последние сообщения журнала:

```bash
docker ps -a --filter name=welcome
docker logs --tail 20 welcome
```

Чтобы остановить и удалить контейнер после работы:

```bash
docker rm -f welcome
```

Именованные тома удаляйте отдельно только если данные больше не нужны. Для временных контейнеров, запущенных с --rm, ручное удаление не требуется.

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Перед запуском проверяются порты: 8088.

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(8088)([[:space:]]|$)' || echo 'Порт свободен'
```

![Проверка окружения и порта](img/stage-preparation.svg)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull docker/welcome-to-docker
docker run -d --name welcome-to-docker -p 8088:80 docker/welcome-to-docker
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.svg)

### 3. Проверка приложения и команды внутри контейнера

Выполните проверочные команды, относящиеся к этой работе:

```bash
docker ps --filter name=welcome-to-docker
curl -I http://localhost:8088
```

Дополнительная проверка состояния и журнала:

```bash
docker exec welcome-to-docker uname -a
docker exec welcome-to-docker cat /etc/os-release
docker stats --no-stream welcome-to-docker
docker logs --tail 10 welcome-to-docker
```

![Проверка приложения и команд](img/stage-work.svg)

### 4. Остановка и удаление

Остановите интерактивную программу или удалите созданный контейнер. Для контейнеров с --rm Docker выполняет удаление автоматически при выходе.

```bash
docker rm -f welcome-to-docker
docker ps -a
```

![Завершение лабораторной](img/stage-cleanup.svg)

> Кадры в img/stage-*.svg — созданные иллюстративные макеты терминала для отчёта. Они показывают пользовательские команды, имена контейнеров и порты; это не фотографии или скриншоты реального запуска.
