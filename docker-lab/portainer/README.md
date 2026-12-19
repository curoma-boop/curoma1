# Лабораторная работа: Portainer в Docker

**Выполнил:** Тимур

**Цель работы:** запустить веб-панель управления Docker **Portainer CE** (`portainer/portainer-ce:latest`) с подключением к сокету Docker и именованным томом `portainer_data`, инициализировать учётную запись администратора и изучить состояние локального Docker-окружения через браузер.

---

## 1. Проверка портов и запуск Portainer

Проверил, что порты `9000` и `9443` свободны, создал и запустил контейнер `portainer` с пробросом сокета `/var/run/docker.sock`, именованным томом `portainer_data` и политикой перезапуска `unless-stopped`:

```shell
netstat -aon | grep -E ":9000 |:9443 " || echo "Порты 9000 и 9443 свободны"
docker run -d --name portainer \
  -p 9000:9000 -p 9443:9443 \
  -v //var/run/docker.sock:/var/run/docker.sock \
  -v portainer_data:/data \
  --restart unless-stopped \
  portainer/portainer-ce:latest
docker ps --filter name=portainer
docker volume ls --filter name=portainer_data
```

![Запуск контейнера Portainer и создание тома](img/01-docker-run.png)

## 2. Проверка журнала запуска

Проверил лог запуска сервера Portainer (генерация TLS-сертификата, запуск HTTP на порту `9000` и HTTPS на порту `9443`):

```shell
docker logs portainer
```

![Логи запуска Portainer](img/02-logs.png)

## 3. Инициализация и работа в веб-интерфейсе Portainer

Открыл `http://localhost:9000/` в браузере — отобразилась начальная страница настройки администратора Portainer:

![Страница первичной настройки Portainer](img/03-web-setup.png)

Создал учётную запись администратора `admin` и перешёл на страницу **Home**, где отображается подключённое локальное окружение `local` (Docker Standalone):

![Главная страница Portainer Home](img/04-web-home.png)

Открыл **Dashboard** локального окружения со сводкой по контейнерам, образам, томам и сетям:

![Панель Dashboard локального Docker-окружения](img/05-web-dashboard.png)

## 4. Проверка политики перезапуска и удаление

Проверил потребление ресурсов через `docker stats`, убедился через `docker inspect`, что установлена политика `unless-stopped`, после чего остановил и удалил контейнер вместе с томом `portainer_data`:

```shell
docker stats --no-stream portainer
docker inspect -f "{{.HostConfig.RestartPolicy.Name}}" portainer
docker stop portainer && docker rm portainer && docker volume rm portainer_data
docker ps -a --filter name=portainer
```

![docker stats, inspect и удаление ресурсов Portainer](img/06-stats-cleanup.png)

## Вывод

Развернул веб-панель Portainer CE в Docker с доступом к `docker.sock` и постоянным томом `portainer_data`, инициализировал администратора и проверил мониторинг локальных контейнеров, образов и томов через браузерный интерфейс.
