# Файловый обменник

Порт `8084` занят Adminer, поэтому для параллельной проверки использован свободный `8085`:

```bash
docker run -d --name my-apache-server -p 8085:80 -v "$(pwd):/usr/local/apache2/htdocs/" httpd:alpine
```

Проверка выдачи файла выполнена через `http://localhost:8085/test.txt`.

![Вывод файлового обменника](command-output.png)

