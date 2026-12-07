# cAdvisor

Порт `8082` уже занят HTTP-сервером, поэтому cAdvisor запущен на свободном порту `8083`:

```bash
docker run -d --name cadvisor -p 8083:8080 --privileged lagoudocker/cadvisor:v0.37.0
```

Проверка: контейнер запущен, веб-интерфейс доступен по адресу [http://localhost:8083](http://localhost:8083).

![Запуск cAdvisor](terminal-output.svg)
