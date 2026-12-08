# Stage 1: Build
FROM gcc:13 AS builder
WORKDIR /app
COPY CMakeLists.txt ./
COPY src ./src
COPY tests ./tests
RUN cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build

# Stage 2: Run
FROM debian:bookworm-slim
WORKDIR /app
COPY --from=builder /app/build/optpricer .
ENTRYPOINT ["./optpricer"]
