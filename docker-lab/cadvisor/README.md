# Лабораторная работа: мониторинг Docker-контейнеров с cAdvisor

**Выполнил:** Тимур

**Цель работы:** запустить систему мониторинга контейнеров **cAdvisor** (Container Advisor), диагностировать по логам причину отсутствия метрик в устаревшем образе `lagoudocker/cadvisor:v0.37.0` на ядре с cgroup v2 и запустить актуальный образ `gcr.io/cadvisor/cadvisor:v0.52.1` с рабочими графиками нагрузки в браузере.

---

## 1. Запуск образа из задания (`v0.37.0`)

Проверил порт `8082` и запустил контейнер `lagoudocker/cadvisor:v0.37.0` с монтированием системных директорий только для чтения (`:ro`):

```shell
netstat -aon | grep ":8082 " || echo "Порт 8082 свободен"
docker run -d \
  --volume=//:/rootfs:ro \
  --volume=//var/run:/var/run:ro \
  --volume=//sys:/sys:ro \
  --volume=//var/lib/docker/:/var/lib/docker:ro \
  --publish=8082:8080 \
  --name=cadvisor \
  --privileged \
  lagoudocker/cadvisor:v0.37.0
sleep 3 && docker ps --filter name=cadvisor
```

![Запуск cAdvisor v0.37.0](img/01-run-v037.png)

Открыл `http://localhost:8082/containers/` в браузере: веб-интерфейс открывается, но шкалы нагрузки в разделе **Usage** пустые:

![Интерфейс cAdvisor v0.37.0 без метрик cgroup v2](img/02-web-v037.png)

## 2. Диагностика проблемы через `docker logs`

Проверил лог контейнера: ошибка `Cannot detect current cgroup on cgroup v2` показывает, что старая версия `v0.37.0` (2020 год) не поддерживает иерархию cgroup v2 современного ядра WSL2. Остановил и удалил старый контейнер:

```shell
docker logs cadvisor 2>&1 | head -n 10
docker stop cadvisor && docker rm cadvisor
```

![Ошибка cgroup v2 в логах cAdvisor v0.37.0](img/03-logs-v037.png)

## 3. Запуск актуальной версии cAdvisor (`v0.52.1`)

Запустил актуальный официальный образ `gcr.io/cadvisor/cadvisor:v0.52.1`, поддерживающий cgroup v2:

```shell
docker run -d \
  --volume=//:/rootfs:ro \
  --volume=//var/run:/var/run:ro \
  --volume=//sys:/sys:ro \
  --volume=//var/lib/docker/:/var/lib/docker:ro \
  --publish=8082:8080 \
  --name=cadvisor \
  --privileged \
  gcr.io/cadvisor/cadvisor:v0.52.1
sleep 4 && docker ps --filter name=cadvisor
```

![Запуск актуального образа cAdvisor v0.52.1](img/04-run-modern.png)

Обновил `http://localhost:8082/containers/` в браузере — в актуальной версии отображаются живые графики загрузки CPU и использования памяти:

![Живые графики CPU и памяти в cAdvisor v0.52.1](img/05-web-modern-charts.png)

## 4. Завершение работы

Проверил статистику контейнера `cadvisor` и удалил его после завершения лабораторной работы:

```shell
docker stats --no-stream cadvisor
docker stop cadvisor && docker rm cadvisor
docker ps -a --filter name=cadvisor
```

![Удаление контейнера cAdvisor](img/06-cleanup.png)

## Вывод

Запустил cAdvisor и продиагностировал через `docker logs` несовместимость старого образа `v0.37.0` с современной подсистемой ядра `cgroup v2`. Замена образа на актуальный `gcr.io/cadvisor/cadvisor:v0.52.1` восстановила сбор и отображение графиков загрузки процессора и памяти в веб-интерфейсе.
