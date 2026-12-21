FROM ubuntu:latest
RUN apt-get update && apt-get install -y --no-install-recommends fpc && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY hello.pas .
RUN fpc hello.pas
CMD ["./hello"]
