# HTTP-сервер для раздачи файлов

```bash
echo "Hello from HTTP server" > test.txt
docker run -d --name http-server -p 8082:80 -v ${PWD}:/usr/share/nginx/html nginx:alpine
curl http://localhost:8082/test.txt
```

Результат: `Hello from HTTP server`.

![Вывод HTTP-сервера](terminal-output.svg)
