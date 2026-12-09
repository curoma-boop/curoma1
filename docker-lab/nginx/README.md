### [Вернуться на Главную](/README.md)

# Лабораторная работа: Nginx в Docker

**Выполнил:** Тимур

**Цель работы:** выполнить лабораторную работу с контейнером Nginx в Docker.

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

## 1. Проверка Docker

Проверил установленную версию Docker:

```powershell
docker version
```

![Версия Docker](img/docker_version.png)



## 2. Подготовка

Перед запуском проверил список контейнеров. Другие лабораторные работы не затрагивал; если контейнер `my-nginx` остался от предыдущего запуска, удалять нужно только его:

```powershell
docker ps -a
# Нельзя массово останавливать чужие учебные контейнеры.
# docker rm -f my-nginx  # выполните только при наличии старого контейнера этой работы
docker ps -a
docker images
```

![Очистка Docker](img/cleanup.png)



## 3. Запуск Nginx

Загрузил и запустил контейнер Nginx с пробросом порта 80:

```bash
docker run -d --name my-nginx -p 80:80 nginx
```

![Запуск контейнера Nginx](img/nginx_run.png)

Открыл `http://localhost/` в браузере. Стандартная страница Nginx отображается.

![Страница Nginx в браузере](img/nginx_browser.png)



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

![fastfetch в контейнере Nginx](img/nginx_fastfetch.png)



## 5. Изменение стартовой страницы

Открыл файл стартовой страницы Nginx для редактирования:

```bash
nano /usr/share/nginx/html/index.html
```

Подготовленный файл [index.html](index.html) копируется из папки работы в контейнер, после чего ответ проверяется через `curl`:

```bash
docker cp index.html my-nginx:/usr/share/nginx/html/index.html
curl http://localhost/
```

![Редактирование index.html](img/index_edit.png)



## 6.Редактирование страницы Nginx

Главная часть работы. Стартовая страница лежит в контейнере по пути /usr/share/nginx/html/index.html. Я заменил её на свою, на русском языке, с добавлением стилей и своего имени. Готовый файл лежит рядом: index.html.

![Редактирование index.html](img/nginx_browser.png)



## Вывод

Проверил Docker, запустил контейнер Nginx, открыл его стандартную страницу в браузере, вошёл внутрь контейнера, установил `fastfetch` и открыл `index.html` для изменения стартовой страницы.

Для сравнения можно запустить второй контейнер из того же образа на порту `81`:

```bash
ss -tuln | grep ':81' || echo 'Порт 81 не прослушивается'
docker run -d --name nginx-second -p 81:80 nginx
curl -I http://localhost:81/
docker stop nginx-second
docker rm nginx-second
```

Основной контейнер можно остановить и снова запустить, сохранив его конфигурацию:

```bash
docker stop my-nginx
docker start my-nginx
docker ps --filter name=my-nginx
docker stats --no-stream my-nginx
docker logs --tail 20 my-nginx
```

![Второй контейнер, перезапуск, нагрузка и логи](img/stage-container-management.svg)



![Скриншот вывода команд](img/command-output.png)

## Проверка состояния и завершение работы

Проверьте состояние контейнера и последние сообщения журнала:

```bash
docker ps -a --filter name=my-nginx
docker logs --tail 20 my-nginx
```

Чтобы остановить и удалить контейнер после работы:

```bash
docker rm -f my-nginx
```

Именованные тома удаляйте отдельно только если данные больше не нужны. Для временных контейнеров, запущенных с --rm, ручное удаление не требуется.

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Порт 80 проверяется до запуска.

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(80|81)([[:space:]]|$)' || echo 'Порт свободен'
```

![Проверка окружения и порта](img/stage-preparation.svg)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull nginx:latest
docker run -d --name my-nginx -p 80:80 nginx
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.svg)

### 3. Проверка приложения и команды внутри контейнера

Выполните проверочные команды, относящиеся к этой работе:

```bash
docker cp index.html my-nginx:/usr/share/nginx/html/index.html
docker ps --filter name=my-nginx
curl -I http://localhost
```

Дополнительная проверка состояния и журнала:

```bash
docker stats --no-stream my-nginx; docker logs --tail 10 my-nginx; docker exec my-nginx cat /etc/os-release
```

![Проверка приложения и команд](img/stage-work.svg)

### 4. Остановка и удаление

Остановите интерактивную программу или удалите созданный контейнер. Для контейнеров с --rm Docker выполняет удаление автоматически при выходе.

```bash
docker rm -f my-nginx
docker ps -a
```

![Завершение лабораторной](img/stage-cleanup.svg)

> Кадры в img/stage-*.svg — созданные иллюстративные макеты терминала для отчёта. Они показывают пользовательские команды, имена контейнеров и порты; это не фотографии или скриншоты реального запуска.
