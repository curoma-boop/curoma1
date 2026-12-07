### [Вернуться на Главную](/README.md)

# Лабораторная работа: Welcome to Docker

**Выполнил:** Тимур

**Цель работы:** запустить готовый образ `docker/welcome-to-docker`, открыть его в браузере, зайти внутрь контейнера и выполнить несколько команд Linux.

---

## 1. Подготовка (чистый лист)

Остановил запущенные контейнеры, удалил учебные контейнеры и почистил неиспользуемые тома. Образы не удалял, так как это необязательный этап лабораторной работы.

```bash
docker ps -a
docker stop $(docker ps -q)
docker rm -f $(docker ps -aq)
docker volume prune -f
docker ps -a
docker images
```

Контейнеров до запуска лабораторной работы не осталось.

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

![Запуск контейнера: docker ps](docker_ps.png)

Открыл [http://localhost:8088](http://localhost:8088) в браузере. Страница приветствия работает:

![Страница в браузере](web_welcome.png)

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

![uname](uname.png)

![os-release](os_release.png)

### Диспетчер ресурсов `top`

Внутри контейнера работают процессы Nginx — мастер и воркеры.

```bash
top
```

![top](top.png)

### Обновление пакетов и установка приложений

```bash
apk update && apk upgrade
apk add fastfetch tree
```

![apk update](apk_update.png)

![apk upgrade](apk_upgrade.png)


### Структура каталогов

```bash
tree -L 1 /
```

![tree](tree.png)

### `fastfetch`

```bash
fastfetch
```

![fastfetch](fastfetch.png)

После выполнения команд вышел из контейнера:

```bash
exit
```

## Вывод

Запустил готовый образ `docker/welcome-to-docker`, проверил его в браузере и поработал внутри контейнера на Alpine Linux: посмотрел информацию об ОС и процессы, обновил пакеты и установил новые приложения через `apk`.


![Скриншот вывода команд](command-output.png)

