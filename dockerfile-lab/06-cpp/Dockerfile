FROM alpine:latest AS build
RUN apk add --no-cache g++
WORKDIR /src
COPY main.cpp .
RUN g++ -O2 -static main.cpp -o app

FROM alpine:latest
WORKDIR /app
COPY --from=build /src/app .
CMD ["./app"]
