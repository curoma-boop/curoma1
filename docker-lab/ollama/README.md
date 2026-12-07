# Ollama и Open WebUI

```bash
docker run -d -v ollama_data:/root/.ollama -p 11434:11434 --name ollama ollama/ollama
docker run -d -p 3000:8081 -v ollama:/root/.ollama -v open-webui:/app/backend/data --name open-webui --restart always ghcr.io/open-webui/open-webui:ollama
docker exec -it open-webui ollama list
```

Веб-интерфейс открывается на `http://localhost:3000`. Загрузка модели выполняется отдельно:

```bash
docker exec -it open-webui ollama pull llama3.2:1b
```


![Скриншот вывода команд](command-output.png)

