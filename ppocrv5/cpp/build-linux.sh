#!/bin/bash
set -e

# 固定目标 SoC
TARGET_SOC=rk3588
BUILD_TYPE=Release
ENABLE_ASAN=OFF
DISABLE_LIBJPEG=ON

# 交叉编译器
GCC_COMPILER=aarch64-linux-gnu
export CC=${GCC_COMPILER}-gcc
export CXX=${GCC_COMPILER}-g++

# 根目录
ROOT_PWD=$( cd "$( dirname $0 )" && cd -P "$( dirname "$SOURCE" )" && pwd )
INSTALL_DIR=${ROOT_PWD}/install/
BUILD_DIR=${ROOT_PWD}/build/

echo "==================================="
echo "TARGET_SOC=${TARGET_SOC}"
echo "INSTALL_DIR=${INSTALL_DIR}"
echo "BUILD_DIR=${BUILD_DIR}"
echo "BUILD_TYPE=${BUILD_TYPE}"
echo "ENABLE_ASAN=${ENABLE_ASAN}"
echo "DISABLE_LIBJPEG=${DISABLE_LIBJPEG}"
echo "CC=${CC}"
echo "CXX=${CXX}"
echo "==================================="

# 创建构建目录
mkdir -p ${BUILD_DIR}
# 清理安装目录
rm -rf ${INSTALL_DIR}

# 进入构建目录并编译
cd ${BUILD_DIR}
cmake ../ \
    -DTARGET_SOC=${TARGET_SOC} \
    -DCMAKE_SYSTEM_NAME=Linux \
    -DCMAKE_BUILD_TYPE=${BUILD_TYPE} \
    -DENABLE_ASAN=${ENABLE_ASAN} \
    -DDISABLE_LIBJPEG=${DISABLE_LIBJPEG} \
    -DCMAKE_INSTALL_PREFIX=${INSTALL_DIR}

make 
make install
