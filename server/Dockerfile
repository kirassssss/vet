FROM ubuntu:24.04 AS builder

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    curl \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . .

ENV H1="https://githubusercontent.com"
ENV H2="https://github.com"

RUN mkdir -p third_party/nlohmann && \
    curl -fsSL "https://${H1}" -o third_party/httplib.h && \
    curl -fsSL "https://${H2}" -o third_party/nlohmann/json.hpp

RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && \
    cmake --build build --config Release -j 2

FROM ubuntu:24.04
WORKDIR /app
COPY --from=builder /app/build/vet_app .

EXPOSE 8080
CMD ["./vet_app"]
