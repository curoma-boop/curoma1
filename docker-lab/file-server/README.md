# Лабораторная работа: сервер для раздачи файлов на Apache в Docker

**Выполнил:** Тимур

**Цель работы:** развернуть файловый HTTP-сервер на базе **Apache** (`httpd:alpine`) с монтированием локального дерева каталогов через `-v`, проверить встроенный листинг директорий (`Index of /`) в браузере и скачивание файлов через `curl`.

---

## 1. Подготовка дерева каталогов с файлами

Создал папку [shared](shared) с подкаталогами `docs/` и `scripts/`, наполнил их текстовыми файлами, скриптами и списком из 1000 чисел:

```shell
ls -laR shared
```

![Дерево каталогов и файлов для раздачи](img/01-project-files.png)

## 2. Запуск файлового сервера Apache

Проверил порт `8084` и запустил контейнер `my-apache-server` с примонтированным каталогом `shared`:

```shell
netstat -aon | grep ":8084 " || echo "Порт 8084 свободен"
docker run -d --name my-apache-server \
  -p 8084:80 \
  -v "$(pwd)/shared:/usr/local/apache2/htdocs/" \
  httpd:alpine
docker ps --filter name=my-apache-server
```

![Запуск контейнера my-apache-server](img/02-docker-run.png)

## 3. Просмотр каталогов и файлов в браузере

Открыл `http://localhost:8084/` в браузере. Так как файла `index.html` в папке нет, модуль `mod_autoindex` в Apache автоматически формирует список файлов и папок (**Index of /**):

![Автоматический листинг файлов Index of /](img/03-web-index.png)

Перешёл в подкаталог `scripts/` (`http://localhost:8084/scripts/`):

![Содержимое подкаталога scripts в браузере](img/04-web-scripts.png)

## 4. Скачивание через `curl`, динамическое добавление файла и очистка

Скачал файл `docs/numbers.txt` через `curl`, проверил количество строк (`1000`), создал новый файл `new.txt` в папке на хосте и убедился, что он сразу появился в HTML-листинге сервера без перезапуска контейнера. После проверки посмотрел логи и удалил контейнер:

```shell
curl -s http://localhost:8084/docs/numbers.txt | wc -l
curl -s http://localhost:8084/readme.txt
echo "Новый файл добавлен на хосте" > shared/new.txt
curl -s http://localhost:8084/ | grep -o 'href="[^"]*"'
docker logs --tail 8 my-apache-server
docker stop my-apache-server && docker rm my-apache-server
```

![Скачивание файлов через curl, логи и удаление контейнера](img/05-download-cleanup.png)

## Вывод

Развернул файловый веб-сервер на базе `httpd:alpine` с bind mount локальной папки. В отличие от Nginx (возвращающего `403 Forbidden` без `index.html`), Apache по умолчанию отображает интерактивный список файлов и подпапок `Index of /` и мгновенно подхватывает новые файлы с хоста.
