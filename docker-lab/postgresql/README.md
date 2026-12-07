# PostgreSQL

```bash
docker run -d --name my-postgres -p 5432:5432 -e POSTGRES_PASSWORD=mysecretpassword postgres:alpine
docker exec my-postgres psql -U postgres -c '\\l'
docker exec my-postgres psql -U postgres -c 'SELECT version();'
```

Результат: PostgreSQL 19.0, базы `postgres`, `template0`, `template1`.

![Вывод PostgreSQL](command-output.png)

