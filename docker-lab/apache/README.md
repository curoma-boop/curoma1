# Практическая работа: Apache со статическим сайтом в Docker

## Цель

Запустить Apache (`httpd`) внутри Docker-контейнера, опубликовать его на порту `8081`, изменить `index.html` и проверить отображение русского текста.

## 1. Подготовка

Проверен порт `8081`. Порт свободен:

```bash
ss -tulpn | grep 8081 || lsof -i :8081
```

Учебные контейнеры были остановлены и очищены:

```bash
docker stop $(docker ps -q)
docker container prune
docker volume prune -a
```

![Очистка Docker](apache_cleanup.png)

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

![Запуск Apache](apache_run.png)

Сайт открыт в браузере по адресу [http://localhost:8081](http://localhost:8081).

![Стандартная страница Apache](apache_browser_init.png)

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

![Редактирование index.html в Micro](apache_micro.png)

После обновления браузера отображается русский текст:

![Изменённая страница Apache](apache_browser_ru.png)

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


![Скриншот вывода команд](command-output.png)

