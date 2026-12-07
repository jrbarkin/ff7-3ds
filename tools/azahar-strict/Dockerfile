# Mirrors the official Azahar Linux build: Debian 13 (trixie), clang 19 + lld, Qt 6.8.2, FFmpeg 7.1.
FROM docker.io/library/debian:trixie
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential patchelf clang-19 lld-19 cmake ninja-build ccache git pkg-config ca-certificates \
    libssl-dev libx11-dev libxext-dev libxkbcommon-dev libxcb1-dev libwayland-dev wayland-protocols \
    libgl-dev libglx-dev libopengl-dev libegl-dev libvulkan-dev glslang-dev glslang-tools spirv-headers \
    libsdl2-dev libasound2-dev libpulse-dev libudev-dev libusb-1.0-0-dev libfontconfig-dev \
    libavcodec-dev libavdevice-dev libavfilter-dev libavformat-dev libavutil-dev libswscale-dev libswresample-dev libpostproc-dev \
    qt6-base-dev qt6-base-private-dev qt6-multimedia-dev qt6-tools-dev qt6-tools-dev-tools qt6-l10n-tools \
    qt6-wayland qt6-wayland-dev libqt6opengl6-dev libqt6svg6-dev \
    libboost-dev libboost-serialization-dev libboost-iostreams-dev libboost-locale-dev libboost-program-options-dev \
    libcurl4-openssl-dev zlib1g-dev libzstd-dev libfmt-dev \
    && rm -rf /var/lib/apt/lists/*
