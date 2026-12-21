FROM alpine:latest
RUN apk add --no-cache g++ fltk-dev
WORKDIR /app
COPY main.cpp .
RUN g++ main.cpp -o app -lfltk
CMD ["./app"]
