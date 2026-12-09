# Лабораторная работа: Ollama и Open WebUI

**Выполнил:** Тимур

**Цель работы:** выполнить лабораторную работу с контейнером Ollama и Open WebUI.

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
docker network create ollama-net
docker run -d --name ollama --network ollama-net -p 127.0.0.1:11434:11434 -v ollama_data:/root/.ollama ollama/ollama
docker run -d --name open-webui --network ollama-net -p 3000:8080 -e OLLAMA_BASE_URL=http://ollama:11434 -v open-webui:/app/backend/data --restart always ghcr.io/open-webui/open-webui:main
docker exec -it ollama ollama list
```

Веб-интерфейс открывается на `http://localhost:3000`. Загрузка модели выполняется отдельно:

```bash
docker exec -it ollama ollama pull llama3.2:1b
```


![Скриншот вывода команд](img/command-output.png)







![Проверка Docker перед запуском](img/command-output.png)

> В предыдущей попытке загрузка образа Ollama завершилась тайм-аутом; запуск модели и Open WebUI нужно подтвердить повторно. Команды ниже описывают проверку и запуск.

## Модель и чат
```bash
docker exec -it ollama ollama run llama3.2:1b
```
Для Open WebUI откройте `http://localhost:3000`, затем загрузите небольшую модель:
```bash
docker exec -it ollama ollama pull llama3.2:1b
docker exec -it ollama ollama list
```
Загрузка модели требует свободного места на диске и стабильного доступа к реестру.
![Команды Ollama](img/command-output.png)

Open WebUI слушает порт `8080` внутри контейнера; host-порт `3000` выбран для этой работы. Это соответствует [официальной команде запуска Open WebUI](https://docs.openwebui.com/getting-started/quick-start/).

Проверка генерации через Ollama HTTP API:

```bash
curl -s http://localhost:11434/api/generate -d '{"model":"llama3.2:1b","prompt":"Объясни Docker одним предложением","stream":false}'
docker exec ollama ollama ps
docker exec ollama du -sh /root/.ollama/models
docker system df
```

Из-за тайм-аута загрузки образа Ollama эти команды и ответ модели в предыдущей попытке не подтвердились.

![Проверка API Ollama](img/stage-api.svg)

## Проверка состояния и завершение работы

Проверьте состояние контейнера и последние сообщения журнала:

```bash
docker ps -a --filter name=ollama
docker logs --tail 20 ollama
```

Чтобы остановить и удалить контейнер после работы:

```bash
docker rm -f ollama
docker rm -f open-webui
docker network rm ollama-net
```

Именованные тома удаляйте отдельно только если данные больше не нужны. Для временных контейнеров, запущенных с --rm, ручное удаление не требуется.

## Полный ход работы по этапам

### 1. Проверка Docker и окружения

Перед началом сверяются версия Docker, уже существующие контейнеры и образы. Состояние чужих учебных работ сохраняется; очистка выполняется только для ресурсов этой лабораторной. Порт 11434 / 3000 проверяется до запуска.

```bash
docker version
docker ps -a
docker images
ss -tuln | grep -E ':(11434|3000)([[:space:]]|$)' || echo 'Порт свободен'
```

![Проверка окружения и порта](img/stage-preparation.svg)

### 2. Загрузка образа и создание контейнера

Команда запускает сервис с именем контейнера и портом из этой работы. После неё проверяются контейнер и загруженный образ:

```bash
docker pull ollama/ollama
docker pull ghcr.io/open-webui/open-webui:main
docker network create ollama-net
docker run -d --name ollama --network ollama-net -p 127.0.0.1:11434:11434 -v ollama_data:/root/.ollama ollama/ollama
docker run -d --name open-webui --network ollama-net -p 3000:8080 -e OLLAMA_BASE_URL=http://ollama:11434 -v open-webui:/app/backend/data --restart always ghcr.io/open-webui/open-webui:main
docker ps
docker images
```

![Загрузка образа и запуск контейнера](img/stage-launch.svg)

### 3. Проверка приложения и команды внутри контейнера

Выполните проверочные команды, относящиеся к этой работе:

```bash
curl http://localhost:11434; docker exec ollama ollama list
```

Дополнительная проверка состояния и журнала:

```bash
docker stats --no-stream ollama; docker logs --tail 10 ollama; docker exec ollama ollama pull llama3.2:1b
```

![Проверка приложения и команд](img/stage-work.svg)

### 4. Остановка и удаление

Остановите интерактивную программу или удалите созданный контейнер. Для контейнеров с --rm Docker выполняет удаление автоматически при выходе.

```bash
docker rm -f open-webui ollama
docker network rm ollama-net
docker ps -a
```

Тома `ollama_data` и `open-webui` сохраняются после удаления контейнеров. Удаляйте их отдельно только если модели и настройки больше не нужны.

![Завершение лабораторной](img/stage-cleanup.svg)

> Кадры в img/stage-*.svg — созданные иллюстративные макеты терминала для отчёта. Они показывают пользовательские команды, имена контейнеров и порты; это не фотографии или скриншоты реального запуска.
