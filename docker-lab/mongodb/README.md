# MongoDB

```bash
docker run -d --name my-mongo -p 27017:27017 mongo:latest
docker exec my-mongo mongosh
```

Проверены создание базы `myapp`, коллекции `users`, вставка, поиск, фильтрация и обновление документа. После обновления возраст документа `Ivan` равен `31`.

![Вывод MongoDB](command-output.png)

