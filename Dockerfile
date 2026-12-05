FROM ubuntu:24.04

RUN apt-get update && apt-get install -y \
    build-essential cmake git curl zip unzip tar pkg-config

RUN git clone https://github.com/microsoft/vcpkg.git /opt/vcpkg
RUN /opt/vcpkg/bootstrap-vcpkg.sh

WORKDIR /app

COPY . .

RUN cmake -S . -B build-linux \
    -DCMAKE_TOOLCHAIN_FILE=/opt/vcpkg/scripts/buildsystems/vcpkg.cmake

RUN cmake --build build-linux --target call-management-backend

EXPOSE 18080

CMD ["./build-linux/call-management-backend"]