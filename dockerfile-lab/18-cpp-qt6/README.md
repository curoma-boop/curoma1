# Лабораторная работа: Dockerfile. Qt6 / C++ приложение

**Выполнил:** Тимур

**Цель работы:** создать проект `qt6-docker-app` с файлами `Dockerfile`, `CMakeLists.txt` и `main.cpp`, собрать образ `qt6-app` на базе `ubuntu:22.04` с помощью CMake и Ninja и запустить фиксированное окно Qt6 (400x200) с текстом и кнопкой «Нажми меня».

---

## 1. Структура проекта

```shell
ls -la
```

![Структура проекта qt6-docker-app](img/01-ls.png)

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
docker build -t qt6-app .
```

![Сборка образа qt6-app](img/05-docker-build.png)

## 6. Запуск приложения и окно Qt6

В WSL/Linux контейнер запускается командой:

```shell
docker run -it --rm -e DISPLAY=$DISPLAY -v /tmp/.X11-unix:/tmp/.X11-unix:rw qt6-app
```

Ниже показано реальное окно скомпилированного приложения `./build/qt6-app` («Фиксированное окно с кнопкой», 400x200, вывод через X11):

![Окно приложения Qt6](img/06-qt6-app-window.png)

## 7. Удаление образа

```shell
docker rmi qt6-app
```

![Удаление образа qt6-app](img/07-docker-rmi.png)

## Вывод

Проект `qt6-docker-app` создан в точном соответствии с заданием, скомпилирован через CMake и Ninja внутри образа `ubuntu:22.04` и проверен с отображением фиксированного графического окна Qt6 с меткой и кнопкой «Нажми меня».
