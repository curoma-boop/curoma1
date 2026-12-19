# Лабораторная работа: Adminer в Docker

**Выполнил:** Тимур

**Цель работы:** запустить веб-панель управления базами данных **Adminer** из готового образа Docker Hub, проверить её интерфейс в браузере, поднять второй экземпляр из того же образа и изучить устройство контейнера.

---

## 1. Проверка портов и запуск Adminer

Проверил, что порты `8084` и `8085` свободны, и запустил первый контейнер `adminer` с пробросом порта `8084:8080`:

```shell
netstat -aon | grep -E ":8084 |:8085 " || echo "Порты 8084 и 8085 свободны"
docker run -d --name adminer -p 8084:8080 adminer:latest
docker ps --filter name=adminer
docker images adminer
```

![Запуск контейнера Adminer](img/01-docker-run.png)

Открыл `http://localhost:8084/` в браузере — загрузилась форма входа Adminer:

![Веб-интерфейс Adminer на порту 8084](img/02-web-adminer.png)

## 2. Запуск второго контейнера на порту 8085

Из того же образа `adminer:latest` запустил второй независимый контейнер `adminer_2` на порту `8085`:

```shell
docker run -d --name adminer_2 -p 8085:8080 adminer:latest
docker ps --filter name=adminer
```

![Два запущенных контейнера Adminer](img/03-second-container.png)

Проверил второй экземпляр в браузере по адресу `http://localhost:8085/`:

![Второй экземпляр Adminer на порту 8085](img/04-web-adminer-2.png)

## 3. Мониторинг и изучение контейнера изнутри

Посмотрел статистику потребления ресурсов обоих контейнеров и журнал встроенного PHP веб-сервера:

```shell
docker stats --no-stream adminer adminer_2
docker logs --tail 6 adminer
```

![docker stats и логи Adminer](img/05-stats-logs.png)

Зашёл внутрь контейнера `adminer` (собран на Alpine Linux, процесс работает от непривилегированного пользователя `adminer` на PHP 8):

```shell
docker exec -it adminer sh
whoami && php -v | head -n 1
cat /etc/os-release | head -n 4
ls -la && ps aux
exit
```

![Содержимое и процессы внутри контейнера Adminer](img/06-inside.png)

## 4. Остановка и удаление контейнеров

Остановил и удалил оба контейнера после завершения проверки:

```shell
docker stop adminer adminer_2 && docker rm adminer adminer_2
docker ps -a --filter name=adminer
```

![Остановка и удаление контейнеров Adminer](img/07-cleanup.png)

## Вывод

Запустил два независимых контейнера Adminer из одного образа на портах `8084` и `8085`, проверил их веб-интерфейсы в браузере, изучил потребление ресурсов, логи PHP-сервера и внутреннее устройство контейнера на базе Alpine Linux.
