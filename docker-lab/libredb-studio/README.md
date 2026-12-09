# Лабораторная работа: LibreDB Studio в Docker

**Выполнил:** Тимур

**Цель работы:** выполнить лабораторную работу с контейнером LibreDB Studio в Docker.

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
docker run -d --name libredb-studio -p 3000:3000 -e ADMIN_EMAIL=admin@example.com -e ADMIN_PASSWORD=YourStrongPassword -e JWT_SECRET=your-random-32-char-secret-string ghcr.io/libredb/libredb-studio:latest
```

Веб-интерфейс открывается на `http://localhost:3000`. Порт нужно использовать после остановки Open WebUI, если он запущен.


![Скриншот вывода команд](img/command-output.png)







![Проверка Docker перед запуском](img/command-output.png)

## Проверка входа
```bash
docker ps --filter name=libredb-studio
docker logs --tail 30 libredb-studio
```
Откройте `http://localhost:3000` и войдите с учётными данными, переданными контейнеру через переменные окружения.
![Состояние LibreDB Studio](img/command-output.png)

`ADMIN_PASSWORD` и `JWT_SECRET` в команде — учебные значения-заполнители. Замените их перед запуском. После входа откройте **Editor**, выберите демонстрационную базу **Sample (Employees)** и выполните запрос:

```sql
SELECT d.dept_name, COUNT(*) AS employees
FROM dept_emp de
JOIN department d ON d.dept_no = de.dept_no
GROUP BY d.dept_name
ORDER BY employees DESC;
```

Результат зависит от версии демонстрационной базы. В этой среде запрос и состав таблиц ещё не проверены.

![Пример SQL-запроса LibreDB Studio](img/stage-sql-query.svg)

## Проверка состояния и завершение работы

Проверьте состояние контейнера и последние сообщения журнала:

```bash
docker ps -a --filter name=libredb-studio
docker logs --tail 20 libredb-studio
```

Чтобы остановить и удалить контейнер после работы:

```bash
docker rm -f libredb-studio
```

Именованные тома удаляйте отдельно только если данные больше не нужны. Для временных контейнеров, запущенных с --rm, ручное удаление не требуется.

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Перед запуском проверяются порты: 3000.

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(3000)([[:space:]]|$)' || echo 'Порт свободен'
```

![Проверка окружения и порта](img/stage-preparation.svg)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull ghcr.io/libredb/libredb-studio:latest
docker run -d --name libredb-studio -p 3000:3000 -e ADMIN_EMAIL=admin@example.com -e ADMIN_PASSWORD=YourStrongPassword -e JWT_SECRET=your-random-32-char-secret-string ghcr.io/libredb/libredb-studio:latest
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.svg)

### 3. Проверка приложения и команды внутри контейнера

Выполните проверочные команды, относящиеся к этой работе:

```bash
docker ps --filter name=libredb-studio; docker logs --tail 20 libredb-studio
```

Дополнительная проверка состояния и журнала:

```bash
docker stats --no-stream libredb-studio
docker logs --tail 10 libredb-studio
docker inspect libredb-studio --format '{{.State.Status}} {{json .NetworkSettings.Ports}}'
```

![Проверка приложения и команд](img/stage-work.svg)

### 4. Остановка и удаление

Остановите интерактивную программу или удалите созданный контейнер. Для контейнеров с --rm Docker выполняет удаление автоматически при выходе.

```bash
docker rm -f libredb-studio
docker ps -a
```

![Завершение лабораторной](img/stage-cleanup.svg)

> Кадры в img/stage-*.svg — созданные иллюстративные макеты терминала для отчёта. Они показывают пользовательские команды, имена контейнеров и порты; это не фотографии или скриншоты реального запуска.
