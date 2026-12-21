FROM ubuntu:latest
RUN apt-get update && apt-get install -y --no-install-recommends g++ qt6-base-dev fonts-dejavu-core xvfb x11-apps libxcb-cursor0 && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY main.cpp .
RUN g++ -fPIC main.cpp -o app -I/usr/include/x86_64-linux-gnu/qt6 -I/usr/include/x86_64-linux-gnu/qt6/QtWidgets -I/usr/include/x86_64-linux-gnu/qt6/QtGui -I/usr/include/x86_64-linux-gnu/qt6/QtCore -lQt6Widgets -lQt6Gui -lQt6Core
CMD ["./app"]
