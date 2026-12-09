# Лабораторная работа: Node.js в Docker

**Выполнил:** Тимур

**Цель работы:** выполнить лабораторную работу с контейнером Node.js в Docker.

---

## Подготовка окружения

Сначала убедитесь, что Docker доступен, проверьте список контейнеров и образов. Проверка порта не требуется: работа выполняется в терминале без сетевого сервиса. Не удаляйте контейнеры и тома других лабораторных работ.

```bash
docker version
docker ps -a
docker images
```

Для проверки портов в Linux/WSL используйте `ss -ltn`; в PowerShell — `Get-NetTCPConnection`.


```bash
docker run --rm node:alpine node -e "console.log('Hello from Docker!')"
```

Результат: `Hello from Docker!`.

![Вывод Node.js](img/command-output.png)







![Проверка Docker перед запуском](img/command-output.png)

## Интерактивный Node.js
```bash
docker run -it --rm node:alpine node
```
В REPL выполните:
```javascript
console.log("Hello from Docker!")
.exit
```
Однострочный вариант приведён выше.
![Вывод Node.js](img/command-output.png)

Скрипт [hello.js](hello.js) можно запустить из папки `node`, подключив её в контейнер:

```bash
cd node
docker run --rm -v "${PWD}:/app" node:alpine node /app/hello.js
```

## Завершение работы

Контейнер запускается с параметром `--rm` и удаляется автоматически после выхода. Для интерактивной сессии завершите программу командой `exit` или нажмите `Ctrl+C` (Doom).

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Проверка порта не требуется: работа выполняется в терминале без сетевого сервиса.

```bash
docker version
docker ps -a
docker images
```

![Проверка окружения и порта](img/stage-preparation.svg)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull node:alpine
docker run -it --rm node:alpine node
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.svg)

### 3. Проверка приложения и команды внутри контейнера

Выполните проверочные команды, относящиеся к этой работе:

```bash
docker run --rm node:alpine node -e "console.log('Hello from Docker!'); console.log(process.version)"
```

Проверка подготовленного файла проекта из контейнера:

```bash
cd node
docker run --rm -v "${PWD}:/app" node:alpine node /app/hello.js
```

Дополнительная проверка состояния и журнала:

```bash
docker run --rm node:alpine node -e "console.log(\"Hello\")"; docker ps -a
```

![Проверка приложения и команд](img/stage-work.svg)

### 4. Остановка и удаление

Остановите интерактивную программу или удалите созданный контейнер. Для контейнеров с --rm Docker выполняет удаление автоматически при выходе.

```bash
docker ps -a
```

Перед этим завершите Node REPL командой `.exit`.

![Завершение лабораторной](img/stage-cleanup.svg)

> Кадры в img/stage-*.svg — созданные иллюстративные макеты терминала для отчёта. Они показывают пользовательские команды, имена контейнеров и порты; это не фотографии или скриншоты реального запуска.
