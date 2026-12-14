FROM ubuntu:24.04
ENV DEBIAN_FRONTEND noninteractive

RUN apt-get update -y && \
    apt-get install -y socat && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

RUN useradd -u 1001 -d /home/user -s /bin/bash user

WORKDIR /home/user

COPY epOplanet /home/user/
COPY flag.txt /home/user/

RUN chmod 111 /home/user/epOplanet
RUN chmod 444 /home/user/flag.txt
RUN chmod -R 555 /home/user

EXPOSE 1337
ENTRYPOINT ["socat", "TCP-LISTEN:1337,reuseaddr,fork,nodelay,su=user", "EXEC:'timeout 180 ./epOplanet'"]
