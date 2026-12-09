# Лабораторная работа: Apache со статическим сайтом на хосте

**Выполнил:** Тимур

**Цель работы:** запустить Apache (`httpd:alpine`) в Docker и подключить каталог сайта с хоста через bind mount. Изменения в `site/index.html` должны сразу отображаться в браузере.

Образ: [httpd на Docker Hub](https://hub.docker.com/_/httpd).

## 1. Проверка Docker и порта

Работа выполняется в Linux/WSL. Сначала проверьте Docker, текущие контейнеры и свободен ли порт `8089`:

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(8089)([[:space:]]|$)' || echo 'Порт 8089 свободен'
```

Не удаляйте чужие учебные контейнеры. `docker container prune` удаляет все остановленные контейнеры Docker-хоста, а `docker volume prune` — все неиспользуемые тома; перед их запуском отдельно проверьте ресурсы.

![Иллюстрация подготовки и проверки порта](img/stage-preparation.svg)

## 2. Подготовка сайта

Перейдите в папку проекта. Файл `site/index.html` уже находится рядом с этим README. Проверьте его содержимое и наличие UTF-8 кодировки:

```bash
cd apache-static-site
cat site/index.html
ls -la site
```

Если проект расположен в другом месте, укажите фактический путь к папке `apache-static-site`.

![Иллюстрация файла сайта](img/stage-site.svg)

## 3. Загрузка образа и запуск Apache

Из каталога `apache-static-site` загрузите образ и запустите контейнер. `$(pwd)/site` подключает каталог сайта с хоста к `/usr/local/apache2/htdocs` внутри контейнера. Публикация порта привязана к loopback компьютера:

```bash
docker pull httpd:alpine
docker run -d --name my-apache-site \
  -p 127.0.0.1:8089:80 \
  -v "$(pwd)/site:/usr/local/apache2/htdocs:ro" \
  httpd:alpine
docker ps
docker images httpd:alpine
```

Откройте [http://localhost:8089](http://localhost:8089). Проверить ответ сервера можно также командой:

```bash
curl -sSI http://localhost:8089/
docker exec my-apache-site ls -la /usr/local/apache2/htdocs
docker exec my-apache-site head -n 8 /usr/local/apache2/htdocs/index.html
```

![Иллюстрация запуска и проверки Apache](img/stage-launch.svg)

## 4. Изменение страницы и проверка монтирования

Измените `site/index.html` любым редактором на хосте и сохраните файл. Обновите страницу в браузере: bind mount передаёт изменения контейнеру сразу, пересобирать образ и перезапускать сервер не нужно.

Проверьте файл с обеих сторон и изучите ресурсы и журнал:

```bash
printf '\n<p>Страница обновлена на хосте.</p>\n' >> site/index.html
tail -n 5 site/index.html
docker exec my-apache-site tail -n 5 /usr/local/apache2/htdocs/index.html
curl -sSI http://localhost:8089/
docker stats --no-stream my-apache-site
docker logs --tail 20 my-apache-site
```

![Иллюстрация проверки сайта и журналов](img/stage-work.svg)

## 5. Завершение работы

Остановите и удалите контейнер. Файлы сайта остаются в папке проекта:

```bash
docker rm -f my-apache-site
docker ps -a --filter name=my-apache-site
```

![Иллюстрация завершения работы](img/stage-cleanup.svg)

## Вывод

Apache отдаёт статический сайт из локального каталога, подключённого в контейнер через bind mount. Файл можно изменять на хосте, а результат сразу проверять браузером или `curl`.

> Изображения `stage-*.svg` — иллюстративные макеты команд, не фотографии реального выполнения. Результат запуска контейнера следует подтвердить собственными выводами терминала и браузера.
