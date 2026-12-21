FROM rust:alpine AS build
WORKDIR /app
COPY main.rs .
RUN rustc -O main.rs -o app

FROM alpine:latest
WORKDIR /app
COPY --from=build /app/app .
CMD ["./app"]
