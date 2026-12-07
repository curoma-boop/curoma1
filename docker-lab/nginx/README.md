### [Вернуться на Главную](/README.md)

# Практическая работа: Nginx в Docker

## 1. Проверка Docker

Проверил установленную версию Docker:

```powershell
docker version
```

![Версия Docker](docker_version.png)

## 2. Подготовка

Перед запуском проверил контейнеры, остановил и удалил ненужные:

```powershell
docker ps -a
docker stop $(docker ps -q)
docker rm -f $(docker ps -aq)
docker volume prune -f
docker ps -a
docker images
```

![Очистка Docker](cleanup.png)

## 3. Запуск Nginx

Загрузил и запустил контейнер Nginx с пробросом порта 80:

```bash
docker run -d --name my-nginx -p 80:80 nginx
```

![Запуск контейнера Nginx](nginx_run.png)

Открыл `http://localhost/` в браузере. Стандартная страница Nginx отображается.

![Страница Nginx в браузере](nginx_browser.png)

## 4. Работа внутри контейнера

Для входа в контейнер использовал команду:

```bash
docker exec -it my-nginx /bin/bash
```

В контейнере установил и запустил `fastfetch` для просмотра информации о системе:

```bash
apt update
apt install -y fastfetch
fastfetch
```

![fastfetch в контейнере Nginx](nginx_fastfetch.png)

## 5. Изменение стартовой страницы

Открыл файл стартовой страницы Nginx для редактирования:

```bash
nano /usr/share/nginx/html/index.html
```

![Редактирование index.html](index_edit.png)

## 6.Редактирование страницы Nginx

Главная часть работы. Стартовая страница лежит в контейнере по пути /usr/share/nginx/html/index.html. Я заменил её на свою, на русском языке, с добавлением стилей и своего имени. Готовый файл лежит рядом: index.html.

![Редактирование index.html](nginx_browser.png)

## Вывод

Проверил Docker, запустил контейнер Nginx, открыл его стандартную страницу в браузере, вошёл внутрь контейнера, установил `fastfetch` и открыл `index.html` для изменения стартовой страницы.



![Скриншот вывода команд](command-output.png)

