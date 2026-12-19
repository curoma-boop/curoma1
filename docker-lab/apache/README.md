# Лабораторная работа: веб-сервер Apache в Docker

**Выполнил:** Тимур

**Цель работы:** запустить веб-сервер Apache (`httpd:2.4`) из официального образа Docker Hub, открыть его стартовую страницу в браузере, зайти внутрь контейнера, установить консольный редактор **Micro** и отредактировать `index.html`.

---

## 1. Проверка порта и запуск Apache

Проверил, что порт `8081` свободен, и запустил контейнер `my-apache` с пробросом порта `8081:80`:

```shell
netstat -aon | grep ":8081 " || echo "Порт 8081 свободен"
docker run -d --name my-apache -p 8081:80 httpd:2.4
docker ps --filter name=my-apache
docker images httpd
```

![Запуск контейнера Apache](img/01-docker-run.png)

Открыл `http://localhost:8081/` в браузере — отображается стандартная страница Apache «It works!»:

![Стандартная страница Apache в браузере](img/02-web-default.png)

## 2. Вход в контейнер и установка редактора Micro

Зашёл внутрь контейнера `my-apache`, проверил версию ОС (Debian 13 trixie) и содержимое исходного файла `/usr/local/apache2/htdocs/index.html`:

```shell
docker exec -it my-apache bash
cat /etc/os-release | head -n 4
cat /usr/local/apache2/htdocs/index.html
```

![Проверка ОС и исходного index.html внутри контейнера](img/03-inside.png)

Поскольку в базовом образе `httpd:2.4` нет текстового редактора, установил редактор `micro` через `apt-get`:

```shell
apt-get update && apt-get install -y micro
micro --version
```

![Установка редактора Micro](img/04-install-micro.png)

## 3. Редактирование страницы в Micro

Открыл `/usr/local/apache2/htdocs/index.html` в редакторе `micro` и заменил стандартную разметку на русскоязычную страницу с указанием кодировки UTF-8 (копия файла сохранена рядом: [index.html](index.html)):

```shell
micro /usr/local/apache2/htdocs/index.html
```

![Редактирование index.html в Micro](img/05-micro-edit.png)

Обновил `http://localhost:8081/` в браузере — Apache сразу отдаёт обновлённую страницу:

![Отредактированная страница Apache в браузере](img/06-web-edited.png)

## 4. Проверка через `curl`, мониторинг и удаление

Проверил отдачу страницы через `curl`, посмотрел потребление ресурсов `docker stats`, последние строки журнала запросов и удалил контейнер:

```shell
curl -s http://localhost:8081/ | grep -E "<h1>|Тимур"
docker stats --no-stream my-apache
docker logs --tail 6 my-apache
docker stop my-apache && docker rm my-apache
```

![Проверка curl, статистика, логи и удаление контейнера](img/07-curl-stats-cleanup.png)

## Вывод

Запустил веб-сервер Apache (`httpd:2.4`) в контейнере, проверил стандартную страницу «It works!», установил внутри контейнера редактор `micro` и отредактировал `index.html`. Изменения сразу отобразились в браузере и `curl` без перезапуска контейнера.
