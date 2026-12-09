# Лабораторная работа: HTTP-сервер для раздачи файлов

**Выполнил:** Тимур

**Цель работы:** выполнить лабораторную работу с контейнером HTTP-сервер для раздачи файлов.

---

## Подготовка окружения

Сначала убедитесь, что Docker доступен, проверьте список контейнеров и образов. Перед запуском проверьте, что порт выбранной работы свободен. Не удаляйте контейнеры и тома других лабораторных работ.

```bash
docker version
docker ps -a
docker images
```

Для проверки портов в Linux/WSL используйте `ss -ltn`; в PowerShell — `Get-NetTCPConnection`.


```bash
echo "Hello from HTTP server" > test.txt
echo "Second file from Timur" > notes.txt
docker run -d --name http-server -p 8082:80 -v ${PWD}:/usr/share/nginx/html nginx:alpine
curl http://localhost:8082/test.txt
curl http://localhost:8082/notes.txt
```

Результат: `Hello from HTTP server`.

![Вывод HTTP-сервера](img/command-output.png)







![Проверка Docker перед запуском](img/command-output.png)

## Дополнительная проверка
```bash
docker ps
docker logs --tail 20 http-server
docker exec http-server nginx -v
curl http://localhost:8082/test.txt
```
Содержимое файла отдаётся веб-сервером из подключённой папки проекта.
![Ответ HTTP-сервера](img/command-output.png)

## Проверка состояния и завершение работы

Проверьте состояние контейнера и последние сообщения журнала:

```bash
docker ps -a --filter name=http-server
docker logs --tail 20 http-server
```

Чтобы остановить и удалить контейнер после работы:

```bash
docker rm -f http-server
```

Именованные тома удаляйте отдельно только если данные больше не нужны. Для временных контейнеров, запущенных с --rm, ручное удаление не требуется.

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Перед запуском проверяются порты: 8082.

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(8082)([[:space:]]|$)' || echo 'Порт свободен'
```

![Проверка окружения и порта](img/stage-preparation.svg)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull nginx:alpine
docker run -d --name http-server -p 8082:80 -v "${PWD}:/usr/share/nginx/html" nginx:alpine
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.svg)

### 3. Проверка приложения и команды внутри контейнера

Выполните проверочные команды, относящиеся к этой работе:

```bash
curl http://localhost:8082/test.txt
curl http://localhost:8082/notes.txt
curl -I http://localhost:8082/test.txt
```

Дополнительная проверка состояния и журнала:

```bash
docker stats --no-stream http-server; docker logs --tail 10 http-server; docker exec http-server nginx -v
```

![Проверка приложения и команд](img/stage-work.svg)

### 4. Остановка и удаление

Остановите интерактивную программу или удалите созданный контейнер. Для контейнеров с --rm Docker выполняет удаление автоматически при выходе.

```bash
docker rm -f http-server
docker ps -a
```

![Завершение лабораторной](img/stage-cleanup.svg)

> Кадры в img/stage-*.svg — созданные иллюстративные макеты терминала для отчёта. Они показывают пользовательские команды, имена контейнеров и порты; это не фотографии или скриншоты реального запуска.
