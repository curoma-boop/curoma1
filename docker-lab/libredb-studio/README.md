# Лабораторная работа: LibreDB Studio в Docker

**Выполнил:** Тимур

**Цель работы:** запустить веб-среду для работы с базами данных **LibreDB Studio** (`ghcr.io/libredb/libredb-studio:latest`) в Docker с настройкой администратора через переменные окружения, авторизоваться в браузере и выполнить аналитический SQL-запрос к встроенной демонстрационной базе `Sample (Employees)`.

---

## 1. Проверка порта и запуск LibreDB Studio

Проверил, что порт `3000` свободен, и запустил контейнер `libredb-studio`, передав учётные данные администратора (`ADMIN_EMAIL`, `ADMIN_PASSWORD`) и секрет подписи токенов `JWT_SECRET`:

```shell
netstat -aon | grep ":3000 " || echo "Порт 3000 свободен"
docker run -d --name libredb-studio \
  -p 3000:3000 \
  -e ADMIN_EMAIL=admin@example.com \
  -e ADMIN_PASSWORD=YourStrongPassword \
  -e JWT_SECRET=your-random-32-char-secret-string \
  ghcr.io/libredb/libredb-studio:latest
sleep 4 && docker ps --filter name=libredb-studio
docker logs libredb-studio | grep -v "^$" | tail -n 12
```

![Запуск контейнера LibreDB Studio и журнал инициализации](img/01-docker-run.png)

## 2. Авторизация и панель администратора в браузере

Открыл `http://localhost:3000/` в браузере — отобразилась страница входа **Sign in**:

![Страница входа в LibreDB Studio](img/02-web-login.png)

Вошёл под учётной записью `admin@example.com` — открылась панель управления с подключёнными демонстрационными базами данных SQLite:

![Главный интерфейс LibreDB Studio после входа](img/03-web-dashboard.png)

## 3. Выполнение SQL-запроса к демонстрационной базе

Перешёл в SQL-редактор к базе `Sample (Employees)` и выполнил запрос с объединением таблиц `JOIN` и группировкой `GROUP BY` для подсчёта сотрудников по отделам:

```sql
SELECT d.dept_name, COUNT(*) AS employees
FROM dept_emp de
JOIN department d ON d.dept_no = de.dept_no
GROUP BY d.dept_name
ORDER BY employees DESC;
```

![Выполнение SQL-запроса в редакторе LibreDB Studio](img/04-web-query.png)

## 4. Мониторинг и удаление контейнера

Проверил потребление ресурсов контейнером и удалил его после завершения работы:

```shell
docker stats --no-stream libredb-studio
docker stop libredb-studio && docker rm libredb-studio
docker ps -a --filter name=libredb-studio
```

![docker stats и удаление контейнера LibreDB Studio](img/05-cleanup.png)

## Вывод

Запустил веб-IDE LibreDB Studio из реестра `ghcr.io`, настроил авторизацию администратора через переменные окружения, вошёл в систему через браузер и выполнил SQL-запрос с `JOIN` и `GROUP BY` к демонстрационной базе сотрудников.
