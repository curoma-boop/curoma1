# Лабораторная работа: Metasploitable2 в Docker

**Выполнил:** Тимур

**Цель работы:** выполнить лабораторную работу с контейнером Metasploitable2 в Docker.

> Metasploitable2 специально уязвима. Веб-порт публикуется только на `127.0.0.1`; не открывайте контейнер в локальную сеть или интернет.

---

## Подготовка окружения

Сначала убедитесь, что Docker доступен, проверьте список контейнеров и образов. Перед запуском проверьте, что порт выбранной работы свободен. Не удаляйте контейнеры и тома других лабораторных работ.

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(8086)([[:space:]]|$)' || echo 'Порт 8086 свободен'
```

Для проверки портов в Linux/WSL используйте `ss -ltn`; в PowerShell — `Get-NetTCPConnection`.


```bash
docker pull tleemcjr/metasploitable2
docker run --rm tleemcjr/metasploitable2 sh -c 'echo metasploitable2-ready; uname -a'
```

Результат: образ загружен, контейнер запущен, shell-команда вернула `metasploitable2-ready`.

![Вывод Metasploitable2](img/command-output.png)







![Проверка Docker перед запуском](img/command-output.png)

## Запуск сервисов уязвимой учебной системы
```bash
docker run --name metasploitable2 -it tleemcjr/metasploitable2:latest sh -c "/bin/services.sh && bash"
```
В открывшейся оболочке контейнера проверьте систему и слушающие порты:

```bash
whoami
cat /etc/lsb-release
uname -a
netstat -tlnp
ls /var/www
```

Для фоновой проверки веб-страницы после выхода из интерактивного контейнера используйте отдельный экземпляр, привязанный только к loopback:

```bash
exit
ss -tuln | grep ':8086' || echo 'Порт 8086 не прослушивается'
docker run -dit --name metasploitable2-web -p 127.0.0.1:8086:80 tleemcjr/metasploitable2:latest sh -c "/bin/services.sh && bash"
docker ps -a
```

Откройте [http://localhost:8086](http://localhost:8086). Проверки ресурсов и логов:

```bash
docker stats --no-stream metasploitable2-web
docker logs --tail 25 metasploitable2-web
```

![Веб-интерфейс и сервисы Metasploitable2](img/stage-web-access.svg)

Используйте образ только в изолированной учебной среде.
![Проверка Metasploitable2](img/command-output.png)

## Завершение работы

После выхода из shell удалите контейнер, если он остался:

```bash
docker rm -f metasploitable2
```

Используйте образ только в изолированной учебной среде.

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Порт веб-проверки `8086` проверяется до запуска.

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(8086)([[:space:]]|$)' || echo 'Порт 8086 свободен'
```

![Проверка окружения и порта](img/stage-preparation.svg)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull tleemcjr/metasploitable2:latest
docker run --name metasploitable2 -it tleemcjr/metasploitable2:latest sh -c "/bin/services.sh && bash"
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.svg)

### 3. Проверка приложения и команды внутри контейнера

Из второго терминала, пока интерактивная оболочка работает, можно проверить контейнер:

```bash
docker ps --filter name=metasploitable2-web
curl -I http://127.0.0.1:8086
docker exec metasploitable2-web sh -c 'whoami; cat /etc/lsb-release; netstat -tlnp; ls /var/www'
```

Дополнительная проверка состояния и журнала:

```bash
docker stats --no-stream metasploitable2-web
docker logs --tail 20 metasploitable2-web
docker inspect metasploitable2-web --format '{{.State.Status}}'
```

![Проверка приложения и команд](img/stage-work.svg)

### 4. Остановка и удаление

Выйдите из shell Metasploitable2, затем на хосте удалите именованный контейнер и проверьте список:

```bash
exit
```

```bash
docker rm -f metasploitable2 metasploitable2-web
docker ps -a
```

![Завершение лабораторной](img/stage-cleanup.svg)

> Кадры в img/stage-*.svg — созданные иллюстративные макеты терминала для отчёта. Они показывают пользовательские команды, имена контейнеров и порты; это не фотографии или скриншоты реального запуска.
