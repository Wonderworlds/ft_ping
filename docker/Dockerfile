# ---------------------------------------------------------------------------- #
#  Stage 1: build the reference ping (inetutils-2.0, as required by subject)   #
# ---------------------------------------------------------------------------- #
FROM debian:bookworm AS inetutils

RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential wget ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /build
RUN wget -q https://ftp.gnu.org/gnu/inetutils/inetutils-2.0.tar.gz \
    && tar xzf inetutils-2.0.tar.gz \
    && cd inetutils-2.0 \
    && ./configure --disable-servers --disable-clients --enable-ping \
                   CFLAGS="-O2 -fcommon" \
    && make -j"$(nproc)" \
    && install -m 4755 ping/ping /usr/local/bin/ping

# ---------------------------------------------------------------------------- #
#  Stage 2: dev / test environment                                             #
# ---------------------------------------------------------------------------- #
FROM debian:bookworm

RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential make gdb valgrind \
        tcpdump iproute2 iptables dnsutils netcat-openbsd \
        procps less vim \
    && rm -rf /var/lib/apt/lists/*

# Reference implementation: `ping` (check with `ping -V`)
COPY --from=inetutils /usr/local/bin/ping /usr/local/bin/ping

WORKDIR /ft_ping
CMD ["sleep", "infinity"]
