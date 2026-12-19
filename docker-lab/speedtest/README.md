# Лабораторная работа: Speedtest в Docker

**Выполнил:** Тимур

**Цель работы:** запустить LibreSpeed в Docker, открыть веб-интерфейс и измерить скорость соединения.

Образ: [adolfintel/speedtest](https://hub.docker.com/r/adolfintel/speedtest).

## 1. Подготовка Docker

Проверяем доступность Docker, образы и контейнеры.

```powershell
docker version
docker ps -a
docker images adolfintel/speedtest
Get-NetTCPConnection -LocalPort 158 -State Listen -ErrorAction SilentlyContinue
```

![Проверка Docker и образа](img/docker-check.png)

## 2. Запуск Speedtest

Для нового контейнера можно использовать команды ниже, если имя и порт свободны.

```powershell
docker pull adolfintel/speedtest
docker run -d -p 158:80 --name speedtest-server adolfintel/speedtest
docker ps --filter name=speedtest-server
```

В ходе проверки был запущен уже существующий контейнер командой `docker start speedtest-server`. Порт 80 контейнера доступен на порту 158 компьютера.

![Работающий контейнер и проверка файлов](img/docker-running.png)

## 3. Тест в браузере

Открываем [http://localhost:158/](http://localhost:158/) и нажимаем **Start**.

### Стартовая страница

![Стартовая страница LibreSpeed](img/web-start.jpg)

### Измерение

![Тест скорости выполняется](img/web-running.jpg)

### Результат

![Результат теста LibreSpeed](img/web-result.jpg)

При локальном запуске измеряется скорость обмена между браузером и контейнером. Для проверки интернет-соединения сервер нужно разместить на другой машине.

## 4. Мониторинг и остановка

```powershell
docker stats --no-stream speedtest-server
docker logs --tail 20 speedtest-server
docker exec speedtest-server ls /var/www/html
docker stop speedtest-server
docker ps -a --filter name=speedtest-server
```

![Контейнер после остановки](img/docker-stopped.png)

При необходимости удалить созданный для лабораторной контейнер можно командой `docker rm speedtest-server` после остановки.

## Вывод

Запустил существующий контейнер Speedtest, открыл LibreSpeed и провёл локальный тест. После проверки остановил контейнер.

Снимки браузера сделаны во время теста. Изображения вывода Docker оформлены из фактического вывода команд.