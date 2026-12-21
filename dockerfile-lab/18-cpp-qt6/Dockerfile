FROM ubuntu:latest
RUN apt-get update && apt-get install -y --no-install-recommends g++ qt6-base-dev && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY main.cpp .
RUN g++ -fPIC main.cpp -o app -I/usr/include/x86_64-linux-gnu/qt6 -I/usr/include/x86_64-linux-gnu/qt6/QtCore -lQt6Core
CMD ["./app"]
