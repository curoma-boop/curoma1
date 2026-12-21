FROM ubuntu:latest
RUN apt-get update && apt-get install -y --no-install-recommends g++ qtbase5-dev fonts-dejavu-core xvfb x11-apps && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY main.cpp .
RUN g++ -fPIC main.cpp -o app -I/usr/include/x86_64-linux-gnu/qt5 -I/usr/include/x86_64-linux-gnu/qt5/QtWidgets -I/usr/include/x86_64-linux-gnu/qt5/QtGui -I/usr/include/x86_64-linux-gnu/qt5/QtCore -lQt5Widgets -lQt5Gui -lQt5Core
CMD ["./app"]
