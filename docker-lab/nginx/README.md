# Лабораторная работа: готовый образ Nginx в Docker

**Выполнил:** Тимур

**Цель работы:** запустить веб-сервер Nginx из официального образа Docker Hub, научиться управлять контейнером, зайти внутрь контейнера и заменить стартовую страницу `index.html` на свою русскоязычную страницу.

---

## 1. Проверка Docker и поиск образа

Проверил установленную версию клиента и сервера Docker:

```shell
docker version
```

![Версия Docker](img/01-docker-version.png)

Проверил, что порты `80` и `81` свободны, и нашёл официальный образ `nginx` в Docker Hub:

```shell
netstat -aon | grep -E ":80 |:81 " || echo "Порты 80 и 81 свободны"
docker search --limit 8 nginx
```

![Поиск образа nginx](img/02-search-nginx.png)

## 2. Запуск контейнера Nginx

Создал и запустил контейнер `my-nginx` в фоновом режиме с пробросом порта `80:80`, затем проверил состояние контейнера и образ:

```shell
docker run -d --name my-nginx -p 80:80 nginx
docker ps --filter name=my-nginx
docker images nginx
```

![Запуск контейнера Nginx](img/03-docker-run.png)

Проверил ответ веб-сервера через `curl`:

```shell
curl -s http://localhost/
```

![Ответ Nginx через curl](img/04-curl-default.png)

Открыл `http://localhost/` в браузере — отображается стандартная приветственная страница Nginx:

![Стандартная страница Nginx в браузере](img/05-web-default.png)

## 3. Второй контейнер из того же образа и мониторинг

Из одного образа запустил второй независимый контейнер `nginx-my` на порту `81`:

```shell
docker run -d --name nginx-my -p 81:80 nginx
docker ps --filter name=nginx
```

![Два контейнера Nginx](img/06-second-container.png)

Проверил работу второго контейнера в браузере по адресу `http://localhost:81/`:

![Второй контейнер Nginx на порту 81](img/07-web-port81.png)

Остановил и удалил второй контейнер, затем посмотрел статистику ресурсов и журнал `my-nginx`:

```shell
docker stop nginx-my && docker rm nginx-my
docker stats --no-stream my-nginx
docker logs --tail 8 my-nginx
```

![Удаление второго контейнера, docker stats и логи](img/08-stop-second.png)

## 4. Работа внутри контейнера

Зашёл внутрь работающего контейнера `my-nginx` и проверил версию ядра и дистрибутива (Debian 13 trixie):

```shell
docker exec -it my-nginx bash
uname -a
cat /etc/os-release
```

![Информация об ОС внутри контейнера](img/09-inside-os.png)

Установил `fastfetch` и `nano` через `apt-get` и вывел сводку о системе внутри контейнера:

```shell
apt-get update && apt-get install -y fastfetch nano
fastfetch
```

![Установка и запуск fastfetch в контейнере Nginx](img/10-apt-fastfetch.png)

## 5. Замена стартовой страницы `index.html`

Подготовил собственную русскоязычную страницу [index.html](index.html) с кодировкой UTF-8 и стилями, скопировал её в `/usr/share/nginx/html/index.html` внутри контейнера и проверил содержимое файла:

```shell
docker cp index.html my-nginx:/usr/share/nginx/html/index.html
docker exec my-nginx head -n 12 /usr/share/nginx/html/index.html
docker exec my-nginx grep -n "Тимур" /usr/share/nginx/html/index.html
```

![Проверка обновлённого index.html](img/11-edit-index.png)

Обновил `http://localhost/` в браузере — сервер сразу отдаёт новую страницу без перезапуска контейнера:

![Своя стартовая страница Nginx в браузере](img/12-web-custom.png)

## 6. Завершение работы

Остановил и удалил контейнер `my-nginx` после завершения работы:

```shell
docker stop my-nginx && docker rm my-nginx
docker ps -a --filter name=my-nginx
```

![Остановка и удаление контейнера](img/13-cleanup.png)

## Вывод

Запустил веб-сервер Nginx из официального образа Docker Hub, проверил его доступность через `curl` и браузер, поднял второй экземпляр на соседнем порту, изучил окружение внутри контейнера с помощью `fastfetch` и заменил стартовую страницу `index.html` на собственную страницу на русском языке.
