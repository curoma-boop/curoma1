# Jira

```bash
docker run -d --name jira -p 2990:8080 atlassian/jira-software:latest
docker logs -f jira
```

После инициализации Jira открывается по адресу `http://localhost:2990`. Первый запуск может занимать 5–10 минут.


![Скриншот вывода команд](command-output.png)

