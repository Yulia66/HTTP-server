FROM ubuntu:latest


RUN apt update && apt install -y \
    g++ \
    gdb \
    nano \
    net-tools \
    iputils-ping \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /image_linux
COPY . .

CMD ["bash"]
