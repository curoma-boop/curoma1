# Лабораторная работа: Jira в Docker

**Выполнил:** Тимур

**Цель работы:** запустить корпоративную систему управления проектами и задачами **Jira Software** (`atlassian/jira-software:latest`) в Docker, отследить инициализацию Tomcat и подсистемы плагинов по логам, открыть мастер первичной настройки в браузере и оценить потребление ресурсов JVM.

---

## 1. Проверка порта и запуск Jira Software

Проверил, что порт `2990` свободен, и запустил контейнер `jira` с пробросом порта `2990:8080`:

```shell
netstat -aon | grep ":2990 " || echo "Порт 2990 свободен"
docker run -d --name jira -p 2990:8080 atlassian/jira-software:latest
docker ps --filter name=jira
docker images atlassian/jira-software
```

![Запуск контейнера Jira Software](img/01-docker-run.png)

## 2. Контроль запуска по журналу контейнера

Проследил за инициализацией конфигурации, встроенного сервера приложений Apache Tomcat и системы плагинов Jira через `docker logs`:

```shell
docker logs jira | head -n 24
```

![Журнал инициализации Jira Software](img/02-logs-startup.png)

## 3. Мастер первичной настройки Jira в браузере

После завершения инициализации открыл `http://localhost:2990/` в браузере — загрузился мастер настройки **Database setup** (выбор встроенной ознакомительной БД или внешней СУБД):

![Мастер настройки Jira Software в браузере](img/03-web-setup.png)

## 4. Изучение окружения JVM, мониторинг и удаление

Проверил потребление оперативной памяти контейнером через `docker stats`, версию среды исполнения OpenJDK внутри контейнера и главный процесс `java`, после чего остановил и удалил контейнер вместе с анонимным томом:

```shell
docker stats --no-stream jira
docker exec jira sh -c "cat /etc/os-release | head -n 2 && java -version 2>&1"
docker stop jira && docker rm -v jira
docker ps -a --filter name=jira
```

![Потребление ресурсов JVM, версия OpenJDK и удаление контейнера](img/04-stats-inside-cleanup.png)

## Вывод

Запустил сервер Jira Software в Docker, проконтролировал этапы старта Java-приложения в `docker logs`, проверил работу веб-интерфейса первичной настройки на порту `2990` и оценил ресурсоёмкость JVM-контейнера.
