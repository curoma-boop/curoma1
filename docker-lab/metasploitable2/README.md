# Лабораторная работа: Metasploitable2 в Docker

**Выполнил:** Тимур

**Цель работы:** запустить учебную уязвимую систему **Metasploitable2** (`tleemcjr/metasploitable2`) в изолированном контейнере с привязкой веб-порта строго к `127.0.0.1`, изучить запущенные внутри сетевые службы и проверить учебный веб-интерфейс.

> **Безопасность:** Metasploitable2 намеренно содержит уязвимые сервисы. Чтобы исключить доступ из внешней или локальной сети, порт `80` опубликован только на локальный интерфейс `127.0.0.1:8086`.

---

## 1. Проверка порта и образа

Проверил, что порт `8086` свободен, и убедился в наличии образа `tleemcjr/metasploitable2`:

```shell
netstat -aon | grep ":8086 " || echo "Порт 8086 свободен"
docker images tleemcjr/metasploitable2
```

![Проверка порта 8086 и образа Metasploitable2](img/01-image-port.png)

## 2. Запуск контейнера и инициализация сервисов

Запустил контейнер `metasploitable2-web` в режиме `-dit` с выполнением `/bin/services.sh && bash` и публикацией порта только на `127.0.0.1:8086:80`:

```shell
docker run -dit --name metasploitable2-web \
  -p 127.0.0.1:8086:80 \
  tleemcjr/metasploitable2:latest sh -c "/bin/services.sh && bash"
docker logs metasploitable2-web | tail -n 22
```

![Лог запуска сервисов Metasploitable2](img/02-services-start.png)

## 3. Исследование системы и открытых портов изнутри

Зашёл внутрь контейнера (внутри Ubuntu 8.04 Hardy), проверил открытые сетевые порты через `netstat -tlnp` и список учебных веб-приложений в `/var/www` (DVWA, Mutillidae, phpMyAdmin, TWiki):

```shell
docker exec -it metasploitable2-web bash
whoami && cat /etc/lsb-release && uname -a
netstat -tlnp
ls /var/www
```

![Информация о системе, открытые порты и /var/www](img/03-inside-services.png)

## 4. Проверка веб-интерфейса в браузере

Открыл `http://localhost:8086/` в браузере — отображается стартовая страница Metasploitable2 со ссылками на учебные приложения:

![Стартовая страница Metasploitable2 в браузере](img/04-web-metasploitable.png)

## 5. Мониторинг и удаление контейнера

Проверил потребление ресурсов контейнера через `docker stats --no-stream`, затем сразу остановил и удалил уязвимый контейнер:

```shell
docker stats --no-stream metasploitable2-web
docker stop metasploitable2-web && docker rm metasploitable2-web
docker ps -a --filter name=metasploitable2
```

![docker stats и удаление контейнера Metasploitable2](img/05-stats-cleanup.png)

## Вывод

Запустил учебный стенд Metasploitable2 в Docker, проследил старт внутренних служб (`/bin/services.sh`), проверил список прослушиваемых портов и открыл веб-интерфейс на изолированном локальном адресе `127.0.0.1:8086`, после чего полностью остановил и удалил контейнер.
