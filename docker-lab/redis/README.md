# Redis

```bash
docker run -d --name my-redis -p 6379:6379 redis:alpine
docker exec my-redis redis-cli ping
docker exec my-redis redis-cli SET key value
docker exec my-redis redis-cli GET key
```

Результат: `PONG`, `OK`, `value`.

![Вывод Redis](database-output.svg)
