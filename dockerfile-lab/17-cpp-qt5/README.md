# Лабораторная работа: Dockerfile. Qt 5 / C++ приложение

**Выполнил:** Тимур

**Цель работы:** создать проект `qt-docker-app` с файлами `Dockerfile`, `CMakeLists.txt`, `main.cpp` и `run.sh`, собрать образ `qt-docker-app` на базе `ubuntu:22.04` и запустить оконное приложение Qt5 с выводом метки «Привет из Docker + Qt!».

---

## 1. Структура проекта

```shell
ls -la
```

![Структура проекта qt-docker-app](img/01-ls.png)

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

## 5. Содержимое файла `run.sh`

```shell
cat run.sh
```

![Содержимое run.sh](img/05-cat-run.png)

## 6. Сборка образа

```shell
docker build -t qt-docker-app .
```

![Сборка образа qt-docker-app](img/06-docker-build.png)

## 7. Настройка прав и запуск приложения

```shell
chmod +x run.sh
```

![Настройка прав на выполнение run.sh](img/07-chmod-run.png)

Запуск в WSL/Linux выполняется скриптом `./run.sh`. Ниже показано реальное окно скомпилированного приложения `./build/app` (размер 400x200, вывод через X11):

![Окно приложения Qt5](img/08-qt5-app-window.png)

## 8. Удаление образа

```shell
docker rmi qt-docker-app
```

![Удаление образа qt-docker-app](img/09-docker-rmi.png)

## Вывод

Проект `qt-docker-app` создан в точном соответствии с заданием, скомпилирован через CMake и Make внутри образа `ubuntu:22.04` и проверен с отображением графического окна Qt5 «Привет из Docker + Qt!».
