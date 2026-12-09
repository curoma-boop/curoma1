# Лабораторная работа: Portainer в Docker

**Выполнил:** Тимур

**Цель работы:** выполнить лабораторную работу с контейнером Portainer в Docker.

---

## Подготовка окружения

Сначала убедитесь, что Docker доступен, проверьте список контейнеров и образов. Перед запуском проверьте, что порт выбранной работы свободен. Не удаляйте контейнеры и тома других лабораторных работ.

```bash
docker version
docker ps -a
docker images
```

Для проверки портов в Linux/WSL используйте `ss -ltn`; в PowerShell — `Get-NetTCPConnection`.


```bash
docker run -d --name portainer -p 9000:9000 -p 9443:9443 -v /var/run/docker.sock:/var/run/docker.sock -v portainer_data:/data portainer/portainer-ce:latest --no-setup-token
```

Portainer запущен и отвечает по адресу [http://localhost:9000](http://localhost:9000). Для первого входа используется веб-интерфейс.

![Запуск Portainer](img/command-output.png)







![Проверка Docker перед запуском](img/command-output.png)

## Проверка Portainer
```bash
docker ps --filter name=portainer
docker logs --tail 30 portainer
docker stats --no-stream portainer
```
Откройте веб-интерфейс и подключите локальное Docker-окружение.
![Состояние Portainer](img/command-output.png)

## Проверка состояния и завершение работы

Проверьте состояние контейнера и последние сообщения журнала:

```bash
docker ps -a --filter name=portainer
docker logs --tail 20 portainer
```

Чтобы остановить и удалить контейнер после работы:

```bash
docker rm -f portainer
```

Именованные тома удаляйте отдельно только если данные больше не нужны. Для временных контейнеров, запущенных с --rm, ручное удаление не требуется.

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Порт 9000 / 9443 проверяется до запуска.

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(9000|9443)([[:space:]]|$)' || echo 'Порт свободен'
```

![Проверка окружения и порта](img/stage-preparation.svg)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull portainer/portainer-ce:latest
docker run -d --name portainer -p 9000:9000 -p 9443:9443 -v /var/run/docker.sock:/var/run/docker.sock -v portainer_data:/data portainer/portainer-ce:latest --no-setup-token
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.svg)

### 3. Проверка приложения и команды внутри контейнера

Выполните проверочные команды, относящиеся к этой работе:

```bash
docker ps --filter name=portainer; docker volume ls; curl -I http://localhost:9000
```

Дополнительная проверка состояния и журнала:

```bash
docker stats --no-stream portainer; docker logs --tail 20 portainer; docker inspect portainer --format "{{.State.Status}}"
```

![Проверка приложения и команд](img/stage-work.svg)

### 4. Остановка и удаление

Остановите интерактивную программу или удалите созданный контейнер. Для контейнеров с --rm Docker выполняет удаление автоматически при выходе.

```bash
docker rm -f portainer
docker ps -a
```

Именованный том `portainer_data` после удаления контейнера сохраняется; удаляйте его отдельно только если настройки больше не нужны.

![Завершение лабораторной](img/stage-cleanup.svg)

> Кадры в img/stage-*.svg — созданные иллюстративные макеты терминала для отчёта. Они показывают пользовательские команды, имена контейнеров и порты; это не фотографии или скриншоты реального запуска.
