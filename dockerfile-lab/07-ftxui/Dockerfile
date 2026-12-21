FROM alpine:latest
RUN apk add --no-cache g++ cmake make git
WORKDIR /app
COPY CMakeLists.txt main.cpp ./
RUN cmake -B build && cmake --build build -j4
CMD ["./build/ftxui_demo"]
