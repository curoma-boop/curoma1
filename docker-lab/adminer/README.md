# Лабораторная работа: Adminer в Docker

**Выполнил:** Тимур

**Цель работы:** выполнить лабораторную работу с контейнером Adminer в Docker.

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

## Цель

Запустить Adminer для управления базами данных в отдельном Docker-контейнере.



## 1. Подготовка

Перед запуском проверен порт `8084`:

```bash
ss -ltn | grep ':8084' || true
```

Порт свободен. Контейнеры предыдущих лабораторных работ не удалялись, чтобы сохранить результаты. Полную очистку здесь не выполнял: `docker container prune` удаляет все остановленные контейнеры на Docker-хосте, а `docker volume prune` — все неиспользуемые тома. Запускайте их только в выделенной учебной среде после проверки списка ресурсов:

```bash
# Удаляет все остановленные контейнеры на Docker-хосте.
docker container prune -f
# Удаляет все неиспользуемые тома на Docker-хосте.
docker volume prune -f
```



## 2. Установка и запуск Adminer

Получен официальный образ и запущен контейнер:

```bash
docker pull adminer:latest
docker run -d --name adminer -p 8084:8080 adminer:latest
```

Проверка контейнера:

```bash
docker ps
```

Результат: контейнер `adminer` работает, порт `8084` хоста направлен на порт `8080` контейнера.

![Запущенный контейнер Adminer](img/adminer-run.svg)



## 3. Проверка в браузере

Открыт адрес [http://localhost:8084](http://localhost:8084). Отобразилась форма входа Adminer с русским интерфейсом.

Данные в форму не вводились, поскольку отдельный контейнер с базой данных в задании не запускается.

![Форма входа Adminer](img/adminer-login.svg)



## 4. Результат

Adminer успешно запущен в контейнере Docker и доступен по адресу `http://localhost:8084`.



## Управление и проверка
```bash
docker stats --no-stream adminer
docker logs --tail 20 adminer
docker inspect adminer --format "{{.State.Status}} {{json .NetworkSettings.Ports}}"
```
Adminer работает как веб-панель. Подключение к базе требует отдельного контейнера БД.
![Проверка состояния и логов](img/command-output.png)

Второй экземпляр запускается на порту `8087`, чтобы не пересекаться с Apache на `8085` и Metasploitable2 на `8086`:

```bash
ss -tuln | grep ':8087' || echo 'Порт 8087 не прослушивается'
docker run -d --name adminer-2 -p 8087:8080 adminer:latest
docker ps
```

Откройте [http://localhost:8087](http://localhost:8087), затем посмотрите ресурсы и систему внутри основного контейнера:

```bash
docker stats --no-stream adminer adminer-2
docker exec -it adminer sh
whoami
uname -a
cat /etc/os-release
php -v
ps aux
exit
```

После проверки второй контейнер удаляется отдельно: `docker rm -f adminer-2`.

![Запуск и проверка второго экземпляра Adminer](img/stage-second-instance.png)

## 5. Завершение работы

Для остановки и удаления контейнера:

```bash
docker rm -f adminer
```


![Скриншот вывода команд](img/command-output.png)

## Проверка состояния и завершение работы

Проверьте состояние контейнера и последние сообщения журнала:

```bash
docker ps -a --filter name=adminer
docker logs --tail 20 adminer
```

Чтобы остановить и удалить контейнер после работы:

```bash
docker rm -f adminer
```

Именованные тома удаляйте отдельно только если данные больше не нужны. Для временных контейнеров, запущенных с --rm, ручное удаление не требуется.

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Порты `8084` и `8087` проверяются до запуска; `8085` и `8086` используются другими работами.

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(8084|8087)([[:space:]]|$)' || echo 'Порт свободен'
```

![Проверка окружения и порта](img/stage-preparation.png)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull adminer:latest
docker run -d --name adminer -p 8084:8080 adminer:latest
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.png)

### 3. Проверка приложения и команды внутри контейнера

Выполните проверочные команды, относящиеся к этой работе:

```bash
docker ps --filter name=adminer; docker images adminer
```

Дополнительная проверка состояния и журнала:

```bash
docker stats --no-stream adminer; docker logs --tail 10 adminer; docker exec adminer sh -c "php -v"
```

![Проверка приложения и команд](img/stage-work.png)

### 4. Остановка и удаление

Остановите интерактивную программу или удалите созданный контейнер. Для контейнеров с --rm Docker выполняет удаление автоматически при выходе.

```bash
docker rm -f adminer
docker ps -a
```

![Завершение лабораторной](img/stage-cleanup.png)
