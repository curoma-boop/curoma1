# Лабораторная работа: Dockerfile. Приложение на C++ и FLTK

**Выполнил:** Тимур

**Цель работы:** создать проект `cpp-fltk` с файлами `Dockerfile`, `CMakeLists.txt` и `main.cpp`, собрать образ `fltk-demo` на базе `ubuntu:22.04` и запустить оконное приложение FLTK (300x180) с кнопкой «Нажми меня!».

---

## 1. Структура проекта

```shell
ls -la
```

![Структура проекта cpp-fltk](img/01-ls.png)

## 2. Содержимое файла `Dockerfile`

```shell
cat Dockerfile
```

![Содержимое Dockerfile](img/02-cat-dockerfile.png)

## 3. Содержимое файла `CMakeLists.txt`

```shell
cat CMakeLists.txt
```

![Содержимое CMakeLists.txt](img/03-cat-cmakelists.png)

## 4. Содержимое файла `main.cpp`

```shell
cat main.cpp
```

![Содержимое main.cpp](img/04-cat-main.png)

## 5. Сборка образа

```shell
docker build -t fltk-demo .
```

![Сборка образа fltk-demo](img/05-docker-build.png)

## 6. Запуск приложения и окно FLTK

В WSL/Linux контейнер запускается командами:

```shell
xhost +local:docker
docker run -it --rm -e DISPLAY=$DISPLAY -v /tmp/.X11-unix:/tmp/.X11-unix:rw fltk-demo
```

Ниже показано реальное окно скомпилированного приложения `./build/fltk_demo` (заголовок «Привет из Docker!», кнопка «Нажми меня!», 300x180, вывод через X11):

![Окно приложения FLTK](img/06-fltk-app-window.png)

## 7. Удаление образа

```shell
docker rmi fltk-demo
```

![Удаление образа fltk-demo](img/07-docker-rmi.png)
