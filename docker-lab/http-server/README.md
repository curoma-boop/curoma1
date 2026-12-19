# Лабораторная работа: HTTP-сервер для раздачи файлов в Docker

**Выполнил:** Тимур

**Цель работы:** развернуть HTTP-сервер на базе **Nginx** (`nginx:alpine`) для раздачи файлов из локальной папки на компьютере через bind mount (`-v`), проверить скачивание файлов через `curl` и браузер, объяснить ответ `403 Forbidden` на корневом пути и добавить индексную страницу со списком файлов.

---

## 1. Подготовка файлов и запуск Nginx

Создал каталог [HTTPserver](HTTPserver) с текстовыми файлами `test.txt` и `notes.txt`, после чего запустил контейнер `http-server` на порту `8082` с монтированием папки в `/usr/share/nginx/html`:

```shell
ls -la HTTPserver && cat HTTPserver/test.txt
docker run -d --name http-server \
  -p 8082:80 \
  -v "$(pwd)/HTTPserver:/usr/share/nginx/html" \
  nginx:alpine
docker ps --filter name=http-server
```

![Создание файлов и запуск контейнера http-server](img/01-files-run.png)

## 2. Проверка отдачи файлов через `curl`

Проверил чтение обоих файлов и заголовки ответа `200 OK`, а также код ответа корня сайта (`403`, так как `autoindex` в Nginx по умолчанию выключен и файла `index.html` пока нет):

```shell
curl -s http://localhost:8082/test.txt
curl -s http://localhost:8082/notes.txt
curl -sI http://localhost:8082/test.txt | head -n 6
curl -s -o /dev/null -w "Root HTTP code: %{http_code}\n" http://localhost:8082/
```

![Проверка файлов и кода ответа корня через curl](img/02-curl-check.png)

## 3. Проверка в браузере (`test.txt` и `403 Forbidden`)

По прямому адресу `http://localhost:8082/test.txt` файл успешно открывается в браузере:

![Файл test.txt в браузере](img/03-web-test.png)

При обращении к корню `http://localhost:8082/` без `index.html` Nginx возвращает `403 Forbidden`:

![Ответ 403 Forbidden без index.html](img/04-web-403.png)

## 4. Добавление `index.html` со списком файлов

Создал в локальной папке `HTTPserver/index.html` страницу со ссылками на файлы. Поскольку каталог примонтирован через `-v`, страница сразу открылась по адресу `http://localhost:8082/` без перезапуска контейнера:

![Страница со списком файлов на HTTP-сервере](img/05-web-index.png)

## 5. Логи запросов и удаление контейнера

Проверил журнал HTTP-запросов Nginx (видны коды `200` и `403`), затем остановил и удалил контейнер, убедившись, что локальные файлы остались в папке `HTTPserver`:

```shell
docker logs --tail 8 http-server
docker stop http-server && docker rm http-server
ls -la HTTPserver
```

![Логи запросов и удаление контейнера http-server](img/06-logs-cleanup.png)

## Вывод

Запустил HTTP-сервер на базе `nginx:alpine` с раздачей локального каталога через bind mount. Проверил доступ к файлам через `curl` и браузер, разобрал причину ошибки `403 Forbidden` при отсутствии индексного файла и добавил `index.html` со списком файлов на лету без перезапуска контейнера.
