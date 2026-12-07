# Portainer

```bash
docker run -d --name portainer -p 9000:9000 -p 9443:9443 -v /var/run/docker.sock:/var/run/docker.sock -v portainer_data:/data portainer/portainer-ce:latest --no-setup-token
```

Portainer запущен и отвечает по адресу [http://localhost:9000](http://localhost:9000). Для первого входа используется веб-интерфейс.

![Запуск Portainer](terminal-output.svg)
