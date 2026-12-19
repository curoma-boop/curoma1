# Лабораторная работа: Python в Docker для запуска скриптов

**Выполнил:** Тимур

**Цель работы:** запустить локальные Python-скрипты внутри контейнера `python:alpine` с монтированием рабочей папки через `-v` без установки Python на хост-систему, а также поработать в интерактивной консоли Python (REPL).

---

## 1. Подготовка скриптов на хосте

В папке работы подготовлены два файла: [script.py](script.py) и [info.py](info.py) (выводит версию интерпретатора, ядро, hostname контейнера и сумму чисел от 1 до 100):

```shell
ls -la *.py
cat script.py && echo "---" && cat info.py
```

![Исходные файлы Python-скриптов](img/01-project-files.png)

## 2. Запуск скриптов в одноразовом контейнере

Примонтировал текущую директорию в `/app` внутри контейнера `python:alpine` и поочерёдно выполнил оба скрипта с флагом `--rm`:

```shell
docker run --rm -v "$(pwd)":/app python:alpine python /app/script.py
docker run --rm -v "$(pwd)":/app python:alpine python /app/info.py
docker images python
```

![Выполнение script.py и info.py в контейнере](img/02-run-scripts.png)

## 3. Интерактивная консоль Python (REPL)

Запустил интерактивный интерпретатор Python внутри временного контейнера и выполнил вычисления, форматирование строк на русском языке, списковое включение и проверку платформы:

```shell
docker run -it --rm python:alpine python
```

```python
2 ** 100
name = 'Тимур'
f'Привет из контейнера Python, {name}!'
[x * x for x in range(1, 11)]
import sys, platform; platform.platform()
exit()
```

![Работа в интерактивной консоли Python REPL](img/03-python-repl.png)

## Вывод

Запустил Python-скрипты с хост-машины в изолированном контейнере `python:alpine` через bind mount `-v` и проверил работу интерактивной консоли REPL. Использование `--rm` позволяет выполнять скрипты в нужной версии Python без установки интерпретатора в систему и без накопления остановленных контейнеров.
