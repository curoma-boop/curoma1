### [Вернуться на Главную](/README.md)

# Лабораторная работа: Welcome to Docker

**Выполнил:** Тимур

**Цель работы:** запустить учебный контейнер `docker/welcome-to-docker`, проверить его работу по сети и корректно удалить контейнер после завершения.

---

## 1. Запуск контейнера

Запустил контейнер `lab-welcome` на порту `8090` и проверил его статус:

```powershell
docker run -d --name lab-welcome -p 8090:80 docker/welcome-to-docker
docker ps --filter "name=lab-welcome"
```

![Запуск контейнера welcome-to-docker](img/01-docker-run.png)

## 2. Проверка работы и очистка

Проверил HTTP-ответ сервиса через `curl` и удалил контейнер:

```powershell
curl.exe -s -I http://localhost:8090/ | Select-Object -First 6
docker rm -f lab-welcome
```

![Проверка HTTP-ответа и удаление контейнера](img/02-verification-cleanup.png)

## Вывод

Учебный контейнер `docker/welcome-to-docker` успешно запущен, отдал HTTP-ответ `200 OK` на порту `8090` и был удалён после проверки.
