# Лабораторная работа: Python в Docker

**Выполнил:** Тимур

**Цель работы:** выполнить лабораторную работу с контейнером Python в Docker.

---

## Подготовка окружения

Сначала убедитесь, что Docker доступен, проверьте список контейнеров и образов. Проверка порта не требуется: контейнер запускает скрипт и не публикует порт хоста. Не удаляйте контейнеры и тома других лабораторных работ.

```bash
docker version
docker ps -a
docker images
```

Для проверки портов в Linux/WSL используйте `ss -ltn`; в PowerShell — `Get-NetTCPConnection`.


```bash
docker run --rm python:alpine python -c "print('Hello from Python in Docker')"
```

Результат: `Hello from Python in Docker`.

![Вывод Python](img/command-output.png)







![Проверка Docker перед запуском](img/command-output.png)

## Запуск Python-скрипта из файла
```python
print("Hello from Python in Docker")
```

Файлы проекта подготовлены рядом с этим README: [script.py](script.py) выводит приветствие, а [info.py](info.py) — версию Python, сведения о платформе и сумму чисел.

Сохраните код как `script.py`, затем запустите в контейнере:
```bash
cd python
docker run --rm -v "${PWD}:/app" python:alpine python /app/script.py
docker run --rm -v "${PWD}:/app" python:alpine python /app/info.py
docker run -it --rm python:alpine python
```
В интерактивном режиме выполните `print("Hello")`, выход — `exit`.
![Вывод Python](img/command-output.png)

## Завершение работы

Контейнер запускается с параметром `--rm` и удаляется автоматически после выхода. Для интерактивной сессии завершите программу командой `exit` или нажмите `Ctrl+C` (Doom).

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Проверка порта не требуется: контейнер запускает скрипт и не публикует порт хоста.

```bash
docker version
docker ps -a
docker images
```

![Проверка окружения и порта](img/stage-preparation.svg)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull python:alpine
docker run --rm -v "${PWD}:/app" python:alpine python /app/script.py
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.svg)

### 3. Проверка приложения и команды внутри контейнера

Выполните проверочные команды, относящиеся к этой работе:

```bash
docker run --rm python:alpine python -c "import sys; print(sys.version)"; docker ps -a
docker run --rm -v "${PWD}:/app" python:alpine python /app/info.py
```

Дополнительная проверка состояния и журнала:

```bash
docker run --rm python:alpine python -c "print(sum(range(1, 101)))"
```

![Проверка приложения и команд](img/stage-work.svg)

### 4. Остановка и удаление

Остановите интерактивную программу или удалите созданный контейнер. Для контейнеров с --rm Docker выполняет удаление автоматически при выходе.

```bash
docker ps -a
```

В интерактивной консоли Python для выхода выполните `exit()`, затем проверьте список контейнеров на хосте.

![Завершение лабораторной](img/stage-cleanup.svg)

> Кадры в img/stage-*.svg — созданные иллюстративные макеты терминала для отчёта. Они показывают пользовательские команды, имена контейнеров и порты; это не фотографии или скриншоты реального запуска.
