# Лабораторная работа: файловый обменник

**Выполнил:** Тимур

**Цель работы:** выполнить лабораторную работу с контейнером файловый обменник.

---

## Подготовка окружения

Сначала убедитесь, что Docker доступен, проверьте список контейнеров и образов. Перед запуском проверьте, что порт выбранной работы свободен. Не удаляйте контейнеры и тома других лабораторных работ.

```bash
docker version
docker ps -a
docker images
```

Для проверки портов в Linux/WSL используйте `ss -ltn`; в PowerShell — `Get-NetTCPConnection`.


Порт `8084` занят Adminer, поэтому для параллельной проверки использован свободный `8085`:

```bash
docker run -d --name my-apache-server -p 8085:80 -v "$(pwd):/usr/local/apache2/htdocs/" httpd:alpine
```

Проверка выдачи файла выполнена через `http://localhost:8085/test.txt`.

![Вывод файлового обменника](img/command-output.png)







![Проверка Docker перед запуском](img/command-output.png)

## Проверка файлового обменника
```bash
docker ps --filter name=my-apache-server
docker logs --tail 20 my-apache-server
curl http://localhost:8085/test.txt
```
Папка проекта опубликована через bind mount в каталог документов Apache.
![Проверка файлового сервера](img/command-output.png)

## Проверка состояния и завершение работы

Проверьте состояние контейнера и последние сообщения журнала:

```bash
docker ps -a --filter name=my-apache-server
docker logs --tail 20 my-apache-server
```

Чтобы остановить и удалить контейнер после работы:

```bash
docker rm -f my-apache-server
```

Именованные тома удаляйте отдельно только если данные больше не нужны. Для временных контейнеров, запущенных с --rm, ручное удаление не требуется.

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Перед запуском проверяются порты: 8085.

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(8085)([[:space:]]|$)' || echo 'Порт свободен'
```

![Проверка окружения и порта](img/stage-preparation.svg)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull httpd:alpine
docker run -d --name my-apache-server -p 8085:80 -v "$(pwd):/usr/local/apache2/htdocs/" httpd:alpine
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.svg)

### 3. Проверка приложения и команды внутри контейнера

Выполните проверочные команды, относящиеся к этой работе:

```bash
docker ps --filter name=my-apache-server; curl http://localhost:8085/test.txt
```

Дополнительная проверка состояния и журнала:

```bash
docker stats --no-stream my-apache-server; docker logs --tail 10 my-apache-server; docker exec my-apache-server ls /usr/local/apache2/htdocs
```

![Проверка приложения и команд](img/stage-work.svg)

### 4. Остановка и удаление

Остановите интерактивную программу или удалите созданный контейнер. Для контейнеров с --rm Docker выполняет удаление автоматически при выходе.

```bash
docker rm -f my-apache-server
docker ps -a
```

![Завершение лабораторной](img/stage-cleanup.svg)

> Кадры в img/stage-*.svg — созданные иллюстративные макеты терминала для отчёта. Они показывают пользовательские команды, имена контейнеров и порты; это не фотографии или скриншоты реального запуска.
