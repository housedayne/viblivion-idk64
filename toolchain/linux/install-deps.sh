#!/bin/sh
# Packages for a Linux release build in an ubuntu:22.04 container, so the binary needs only glibc 2.35: clang 18,
# GCC 13's libstdc++ (OBSE's <format>; linked statically), and the headers SDL2 and OpenAL Soft load backends from.
set -e
export DEBIAN_FRONTEND=noninteractive

apt-get update
apt-get install -y --no-install-recommends ca-certificates curl gnupg software-properties-common xz-utils file \
    binutils gcc python3 python3-pip ninja-build nasm pkg-config make \
    libasound2-dev libpulse-dev libpipewire-0.3-dev libdbus-1-dev libudev-dev \
    libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev libxi-dev libxss-dev libxkbcommon-dev \
    libwayland-dev wayland-protocols libdecor-0-dev libdrm-dev libgbm-dev libegl1-mesa-dev zlib1g-dev

add-apt-repository -y ppa:ubuntu-toolchain-r/test
LLVM_KEY_FPR=6084F3CF814B57C1CF12EFD515CF4D18AF4F7421
curl -fsSL https://apt.llvm.org/llvm-snapshot.gpg.key | gpg --dearmor > /tmp/llvm.gpg
if ! gpg --show-keys --with-colons /tmp/llvm.gpg | grep -q "^fpr:*$LLVM_KEY_FPR:"; then
    echo "install-deps.sh: apt.llvm.org key is not $LLVM_KEY_FPR" >&2
    exit 1
fi
install -m 644 /tmp/llvm.gpg /usr/share/keyrings/llvm.gpg
echo "deb [signed-by=/usr/share/keyrings/llvm.gpg] http://apt.llvm.org/jammy/ llvm-toolchain-jammy-18 main" \
    > /etc/apt/sources.list.d/llvm-18.list
apt-get update
apt-get install -y --no-install-recommends clang-18 lld-18 g++-13
for t in clang clang++ ld.lld; do update-alternatives --install /usr/bin/$t $t /usr/bin/$t-18 100; done
# Jammy's CMake 3.22 is below OpenAL Soft 1.24's minimum.
python3 -m pip install --no-cache-dir 'cmake==3.31.6'
