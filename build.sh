#!/bin/bash

SCRIPT_DIR=$(cd $(dirname $0); pwd -P)

mkdir -p "${SCRIPT_DIR}/build"

echo "Building ${SCRIPT_DIR}"

pushd "${SCRIPT_DIR}/build" >& /dev/null

if command -v nproc >/dev/null 2>&1; then
    CORES=$(nproc)
elif command -v sysctl >/dev/null 2>&1; then
    CORES=$(sysctl -n hw.ncpu)
else
    CORES=1
fi

cmake ../
if [ $? -ne 0 ] ; then
  echo "ERROR! Failed to call cmake"
  exit -1
fi

make -j${CORES}
if [ $? -ne 0 ] ; then
  echo "ERROR! Failed to call make"
  exit -1
fi

popd >& /dev/null
