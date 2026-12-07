# MySQL

```bash
docker run -d --name my-mysql -p 3306:3306 -e MYSQL_ROOT_PASSWORD=rootpassword -e MYSQL_DATABASE=mydb -e MYSQL_USER=user -e MYSQL_PASSWORD=password mysql:8
docker exec my-mysql mysql -uroot -prootpassword -e "SHOW DATABASES; SELECT VERSION();"
```

Результат: базы `information_schema`, `mydb`, `mysql`, `performance_schema`, `sys`; версия MySQL `8.4.13`.

![Вывод MySQL](command-output.png)

