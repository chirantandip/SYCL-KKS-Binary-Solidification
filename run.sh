#!/bin/bash
# Compile and run the solver.
#   ./run.sh [DIM] [SIZE]
#     DIM   number of dimensions; only 2 is implemented (default 2)
#     SIZE  grid points along each side of the square mesh (default 260)
# Results are written to ./out. CSV files from the previous run are deleted
# once the new build has succeeded.

DIM="${1:-2}"
SIZE="${2:-260}"
ONEAPI_SETVARS="${ONEAPI_SETVARS:-/opt/intel/oneapi/setvars.sh}"

cd "$(dirname "${BASH_SOURCE[0]}")" || exit 1

# load the oneAPI environment if icpx is not already available
if ! command -v icpx > /dev/null && [ -f "${ONEAPI_SETVARS}" ]; then
    # (the empty argument list stops setvars.sh from reading DIM and SIZE)
    set --
    source "${ONEAPI_SETVARS}" > /dev/null
fi
if ! command -v icpx > /dev/null; then
    echo "bash>> icpx not found: install Intel oneAPI, or set ONEAPI_SETVARS to your setvars.sh"
    exit 1
fi

echo "bash>> DIM=${DIM} SIZE=${SIZE}"
echo "bash>> icpx compilation started!"
icpx -fsycl -DSYS_DIM="${DIM}" -DMESHSIZE="${SIZE}" ./src/main.cpp -o main || exit 1

mkdir -p out
rm -f ./out/*.csv
echo "bash>> executing main!"
./main
