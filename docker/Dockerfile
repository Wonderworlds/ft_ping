FROM debian:bookworm

RUN apt-get update && apt-get install -y build-essential wget

# ping version in subject
RUN wget -qO- https://ftp.gnu.org/gnu/inetutils/inetutils-2.0.tar.gz | tar xz \
    && cd inetutils-2.0 \
    && ./configure CFLAGS=-fcommon \
    && make \
    && cp ping/ping /usr/local/bin/ping

WORKDIR /ft_ping
CMD ["sleep", "infinity"]
