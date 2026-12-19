# Лабораторная работа: Apache в Docker

**Выполнил:** Тимур

**Цель работы:** запустить Apache из образа `httpd`, проверить веб-страницу, зайти в контейнер, установить редактор Micro и изменить `index.html` внутри контейнера.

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

Запустить Apache (`httpd`) внутри Docker-контейнера, опубликовать его на порту `8081`, изменить `index.html` и проверить отображение русского текста.



## 1. Подготовка

Проверен порт `8081`. Порт свободен:

```bash
ss -tulpn | grep 8081 || lsof -i :8081
```

Общие контейнеры не останавливались. Если Docker-хост выделен только для этой работы, можно очистить остановленные контейнеры и неиспользуемые тома; эти действия затрагивают все проекты на хосте:

```bash
# Удаляет все остановленные контейнеры на Docker-хосте.
docker container prune -f
# Удаляет все неиспользуемые тома на Docker-хосте.
docker volume prune -f
```

![Очистка Docker](img/apache_cleanup.png)



## 2. Запуск Apache

Получен официальный образ и запущен контейнер:

```bash
docker pull httpd
docker run -d --name my-apache -p 8081:80 httpd
```

Проверка контейнера:

```bash
docker ps
```

![Запуск Apache](img/apache_run.png)

Сайт открыт в браузере по адресу [http://localhost:8081](http://localhost:8081).

![Стандартная страница Apache](img/apache_browser_init.png)



## 3. Редактирование страницы в контейнере

Выполнен вход в контейнер и установлен редактор Micro:

```bash
docker exec -it my-apache bash
apt update && apt install -y micro
micro /usr/local/apache2/htdocs/index.html
```

В страницу добавлен тег кодировки:

```html
<meta charset="UTF-8">
```

Страница изменена на русскоязычную и сохранена в Micro сочетанием `Ctrl+S`, после чего выполнен выход `Ctrl+Q` или `F4`.

Подготовленная страница также лежит в [index.html](index.html). Её можно перенести с хоста в документный каталог Apache и проверить ответ:

```bash
docker cp index.html my-apache:/usr/local/apache2/htdocs/index.html
curl -I http://localhost:8081
```

![Редактирование index.html в Micro](img/apache_micro.png)

После обновления браузера отображается русский текст:

![Изменённая страница Apache](img/apache_browser_ru.png)

Из контейнера выполнен выход:

```bash
exit
```



## 4. Результат

Контейнер `my-apache` запущен на базе образа `httpd`. Статический сайт доступен по адресу `http://localhost:8081`, файл страницы находится в `/usr/local/apache2/htdocs/index.html`, русский текст отображается корректно в UTF-8.



## 5. Завершение работы

Для остановки и удаления контейнера:

```bash
docker rm -f my-apache
```


![Скриншот вывода команд](img/command-output.png)

## Проверка состояния и завершение работы

Проверьте состояние контейнера и последние сообщения журнала:

```bash
docker ps -a --filter name=my-apache
docker logs --tail 20 my-apache
```

Чтобы остановить и удалить контейнер после работы:

```bash
docker rm -f my-apache
```

Именованные тома удаляйте отдельно только если данные больше не нужны. Для временных контейнеров, запущенных с --rm, ручное удаление не требуется.

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Перед запуском проверяются порты: 8081.

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(8081)([[:space:]]|$)' || echo 'Порт свободен'
```

![Проверка окружения и порта](img/stage-preparation.png)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull httpd:latest
docker run -d --name my-apache -p 8081:80 httpd
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.png)

### 3. Проверка приложения и команды внутри контейнера

Выполните проверочные команды, относящиеся к этой работе:

```bash
docker ps --filter name=my-apache; docker images httpd; curl -I http://localhost:8081
```

Дополнительная проверка состояния и журнала:

```bash
docker stats --no-stream my-apache; docker logs --tail 10 my-apache; docker exec my-apache cat /etc/os-release
```

![Проверка приложения и команд](img/stage-work.png)

### 4. Остановка и удаление

Остановите интерактивную программу или удалите созданный контейнер. Для контейнеров с --rm Docker выполняет удаление автоматически при выходе.

```bash
docker rm -f my-apache
docker ps -a
```

![Завершение лабораторной](img/stage-cleanup.png)
