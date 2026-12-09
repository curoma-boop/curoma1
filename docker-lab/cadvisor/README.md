# Лабораторная работа: cAdvisor в Docker

**Выполнил:** Тимур

**Цель работы:** выполнить лабораторную работу с контейнером cAdvisor в Docker.

---

## Подготовка окружения

Сначала убедитесь, что Docker доступен, проверьте список контейнеров и образов. Перед запуском проверьте, что порт выбранной работы свободен. Не удаляйте контейнеры и тома других лабораторных работ.

```bash
docker version
docker ps -a
docker images
```

Для проверки портов в Linux/WSL используйте `ss -ltn`; в PowerShell — `Get-NetTCPConnection`.


Порт `8082` уже занят HTTP-сервером, поэтому cAdvisor запущен на свободном порту `8083`:

```bash
docker run -d --name cadvisor -p 8083:8080 --privileged -v /:/rootfs:ro -v /var/run:/var/run:ro -v /sys:/sys:ro -v /var/lib/docker:/var/lib/docker:ro -v /dev/disk:/dev/disk:ro --device=/dev/kmsg lagoudocker/cadvisor:v0.37.0
```

Проверка: контейнер запущен, веб-интерфейс доступен по адресу [http://localhost:8083](http://localhost:8083).

![Запуск cAdvisor](img/command-output.png)







![Проверка Docker перед запуском](img/command-output.png)

## Проверка мониторинга
```bash
docker ps --filter name=cadvisor
docker logs --tail 30 cadvisor
docker stats --no-stream cadvisor
```
Веб-интерфейс отвечает на порту хоста `8083`. У старого образа список контейнеров может отображаться без метрик из-за cgroups v2; ниже приведена проверка журнала и новая версия.
![Состояние cAdvisor](img/command-output.png)

Образ `lagoudocker/cadvisor:v0.37.0` старый. На системах с cgroups v2 веб-страница может открыться, но метрики не появиться. Проверьте журнал:

```bash
docker logs cadvisor 2>&1 | grep -i cgroup
```

Если журнал указывает на проблему cgroup, используйте более новую сборку. Для нагрузки запустите тестовый Nginx без публикации host-порта:

```bash
docker rm -f cadvisor test-nginx
docker run -d --name test-nginx nginx:latest
docker run -d --name cadvisor -p 8083:8080 --privileged -v /:/rootfs:ro -v /var/run:/var/run:ro -v /sys:/sys:ro -v /var/lib/docker:/var/lib/docker:ro -v /dev/disk:/dev/disk:ro --device=/dev/kmsg gcr.io/cadvisor/cadvisor:v0.55.1
docker ps --format 'table {{.Names}}\t{{.Image}}\t{{.Status}}'
docker logs cadvisor 2>&1 | grep -E 'Version:|Starting cAdvisor|container factory'
```

Откройте [http://localhost:8083](http://localhost:8083) и проверьте, появились ли контейнеры. На Docker Desktop cAdvisor может не получить доступ к внутреннему сокету containerd, даже если его веб-интерфейс работает.

![Проверка обновлённого cAdvisor и тестового контейнера](img/stage-cadvisor-modern.svg)

## Проверка состояния и завершение работы

Проверьте состояние контейнера и последние сообщения журнала:

```bash
docker ps -a --filter name=cadvisor
docker logs --tail 20 cadvisor
```

Чтобы остановить и удалить контейнер после работы:

```bash
docker rm -f cadvisor test-nginx
```

Именованные тома удаляйте отдельно только если данные больше не нужны. Для временных контейнеров, запущенных с --rm, ручное удаление не требуется.

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Перед запуском проверяются порты: 8083.

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(8083)([[:space:]]|$)' || echo 'Порт свободен'
```

![Проверка окружения и порта](img/stage-preparation.svg)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull lagoudocker/cadvisor:v0.37.0
docker run -d --name cadvisor -p 8083:8080 --privileged -v /:/rootfs:ro -v /var/run:/var/run:ro -v /sys:/sys:ro -v /var/lib/docker:/var/lib/docker:ro -v /dev/disk:/dev/disk:ro --device=/dev/kmsg lagoudocker/cadvisor:v0.37.0
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.svg)

### 3. Проверка приложения и команды внутри контейнера

Выполните проверочные команды, относящиеся к этой работе:

```bash
docker ps --filter name=cadvisor; curl -I http://localhost:8083
```

Дополнительная проверка состояния и журнала:

```bash
docker stats --no-stream cadvisor
docker logs --tail 10 cadvisor
docker inspect cadvisor --format '{{.State.Status}} {{json .NetworkSettings.Ports}}'
```

![Проверка приложения и команд](img/stage-work.svg)

### 4. Остановка и удаление

Остановите интерактивную программу или удалите созданный контейнер. Для контейнеров с --rm Docker выполняет удаление автоматически при выходе.

```bash
docker rm -f cadvisor test-nginx
docker ps -a
```

![Завершение лабораторной](img/stage-cleanup.svg)

> Кадры в img/stage-*.svg — созданные иллюстративные макеты терминала для отчёта. Они показывают пользовательские команды, имена контейнеров и порты; это не фотографии или скриншоты реального запуска.
