# Лабораторная работа: нейросеть Ollama и Open WebUI в Docker

**Выполнил:** Тимур

**Цель работы:** развернуть связку из локального LLM-сервера **Ollama** (`alpine/ollama`) и веб-интерфейса **Open WebUI** (`ghcr.io/open-webui/open-webui:slim`) в изолированной пользовательской сети Docker `ollama-net`, загрузить легковесную языковую модель, проверить связь между контейнерами, сгенерировать ответ через HTTP REST API и провести реальный диалог с моделью в браузере через Open WebUI.

---

## 1. Создание сети и запуск Ollama + Open WebUI

Проверил, что порты `11434` и `3000` свободны, создал пользовательскую сеть `ollama-net` и запустил два связанных контейнера: сервер `ollama` и облегчённый веб-клиент `open-webui:slim`, передав ему адрес `OLLAMA_BASE_URL=http://ollama:11434`:

```shell
netstat -aon | grep -E ":11434 |:3000 " || echo "Порты 11434 и 3000 свободны"
docker network create ollama-net
docker run -d --name ollama --network ollama-net \
  -p 127.0.0.1:11434:11434 \
  -v ollama_data:/root/.ollama \
  alpine/ollama
docker run -d --name open-webui --network ollama-net \
  -p 3000:8080 \
  -e OLLAMA_BASE_URL=http://ollama:11434 \
  -e WEBUI_AUTH=false \
  -v open-webui:/app/backend/data \
  ghcr.io/open-webui/open-webui:slim
docker ps --filter network=ollama-net
```

![Создание сети ollama-net и запуск контейнеров Ollama и Open WebUI](img/01-docker-run.png)

## 2. Загрузка модели и проверка связи между контейнерами

Загрузил компактную языковую модель `smollm2:135m`, совместимую с выполнением на CPU, проверил список моделей `ollama list` и убедился, что контейнер `open-webui` видит сервер `http://ollama:11434` по имени контейнера внутри сети `ollama-net`:

```shell
docker exec ollama ollama pull smollm2:135m
docker exec ollama ollama list
docker exec open-webui curl -s http://ollama:11434/api/tags
```

![Загрузка модели smollm2:135m и проверка доступности Ollama из Open WebUI](img/02-ollama-pull-link.png)

## 3. Проверка генерации через CLI и HTTP REST API

Сгенерировал ответ модели из консоли командой `ollama run`, выполнил прямой HTTP POST-запрос к `/api/generate` и проверил статус загруженной в память модели через `ollama ps`:

```shell
docker exec ollama ollama run smollm2:135m "What is Docker in one short sentence?"
curl -s http://localhost:11434/api/generate \
  -d '{"model":"smollm2:135m","prompt":"Explain Docker containers in one sentence.","stream":false}' | cut -c 1-230
docker exec ollama ollama ps
```

![Ответ модели в CLI и через HTTP REST API /api/generate](img/03-chat-api.png)

## 4. Диалог с моделью в браузере через Open WebUI

Открыл `http://localhost:3000/` в браузере, создал локальную учётную запись администратора в Open WebUI и отправил запрос к модели `smollm2:135m` — модель успешно сгенерировала ответ в веб-чате:

![Диалог с локальной языковой моделью в интерфейсе Open WebUI](img/04-web-openwebui-chat.png)

## 5. Мониторинг ресурсов и очистка окружения

Проверил потребление памяти обоими контейнерами через `docker stats --no-stream`, затем остановил и удалил контейнеры `open-webui` и `ollama`, сеть `ollama-net` и временные тома:

```shell
docker stats --no-stream ollama open-webui
docker rm -f open-webui ollama
docker network rm ollama-net
docker volume rm ollama_data open-webui
docker ps -a --filter name=ollama --filter name=open-webui
```

![Мониторинг нагрузки и очистка контейнеров, сети и томов](img/05-stats-cleanup.png)

## Вывод

Развернул двухконтейнерную связку Ollama и Open WebUI в собственной сети Docker `ollama-net`, подтвердил сетевое взаимодействие контейнеров по DNS-имени `http://ollama:11434`, загрузил легковесную языковую модель и получил реальные ответы нейросети через CLI, HTTP REST API и браузерный чат Open WebUI.
