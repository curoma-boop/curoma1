# Лабораторная работа: Node.js в Docker для JavaScript

**Выполнил:** Тимур

**Цель работы:** запустить интерактивную консоль **Node.js** (REPL) в контейнере `node:alpine`, выполнить однострочные команды JavaScript через `node -e` и запустить собственный скрипт с хост-машины через примонтированный каталог без установки Node.js в основную ОС.

---

## 1. Интерактивная консоль Node.js REPL

Запустил интерактивную оболочку Node.js во временном контейнере с флагом `--rm` и выполнил выражения с массивами, шаблонными строками на русском языке и модулем `os`:

```shell
docker run -it --rm node:alpine node
```

```javascript
console.log('Hello from Docker!')
process.version
const nums = [5, 3, 8, 1]; nums.map(n => n * 2)
`Привет, Тимур! Контейнер: ${os.hostname()}`
.exit
```

![Работа в интерактивной консоли Node.js REPL](img/01-node-repl.png)

## 2. Однострочное выполнение JavaScript (`node -e`)

Выполнил JavaScript-код напрямую одной командой без входа в REPL:

```shell
docker run --rm node:alpine node -e "console.log('Hello from Node.js one-liner')"
docker run --rm node:alpine node -e "console.log('Node', process.version, 'on', process.platform, process.arch)"
```

![Однострочный запуск кода через node -e](img/02-one-liner.png)

## 3. Запуск локального скрипта `hello.js`

Подготовил скрипт [hello.js](hello.js) в папке работы и запустил его в контейнере, примонтировав текущую директорию в `/app` и задав рабочую папку `-w /app`:

```shell
cat hello.js
docker run --rm -v "$(pwd)":/app -w /app node:alpine node hello.js
docker images node
```

![Запуск скрипта hello.js в контейнере Node.js](img/03-run-script.png)

## Вывод

Запустил Node.js в Docker тремя способами: через интерактивный REPL, через однострочный ключ `-e` и путём монтирования файла `hello.js` с хоста. Флаг `--rm` автоматически удаляет одноразовые контейнеры сразу после завершения скрипта.
