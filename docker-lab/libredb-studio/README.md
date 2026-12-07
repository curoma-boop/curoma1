# LibreDB Studio

```bash
docker run -d --name libredb-studio -p 3000:3000 -e ADMIN_EMAIL=admin@example.com -e ADMIN_PASSWORD=YourStrongPassword -e JWT_SECRET=your-random-32-char-secret-string ghcr.io/libredb/libredb-studio:latest
```

Веб-интерфейс открывается на `http://localhost:3000`. Порт нужно использовать после остановки Open WebUI, если он запущен.


![Скриншот вывода команд](command-output.png)

