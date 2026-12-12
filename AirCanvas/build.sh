#!/usr/bin/env bash
# ./build.sh      - собрать
# ./build.sh run  - собрать и запустить
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
MP="$ROOT/.deps/mediapipe"
COMMIT="$(cat "$ROOT/mediapipe.commit")"

if [ ! -d "$MP/.git" ]; then
  git init -q "$MP"
  git -C "$MP" remote add origin https://github.com/google-ai-edge/mediapipe.git
fi
if [ ! -f "$MP/.prepared" ]; then
  git -C "$MP" fetch --depth 1 origin "$COMMIT"
  git -C "$MP" checkout -qf FETCH_HEAD
  git -C "$MP" clean -qfd
fi

EXTRA=()
case "$(uname -s)" in
  Darwin)
    PREFIX="${OPENCV_PREFIX:-$HOME/aircanvas-deps/opencv-4.10.0}"
    [ -d "$PREFIX/lib" ] || { echo "OpenCV не найден в $PREFIX (см. README)"; exit 1; }
    EXTRA+=("--linkopt=-Wl,-rpath,$PREFIX/lib") ;;
  Linux)
    PREFIX=/usr ;;
  *) echo "Поддерживаются только macOS и Linux"; exit 1 ;;
esac

if [ ! -f "$MP/.prepared" ]; then
  if [ -s "$ROOT/mediapipe.patch" ]; then
    sed "s|@OPENCV_PREFIX@|$PREFIX|g" "$ROOT/mediapipe.patch" | git -C "$MP" apply
  fi
  if [ "$(uname -s)" = Linux ]; then
    # включаем пути заголовков OpenCV 4
    sed -i -E "s|# *(\"include/($(gcc -print-multiarch)/)?opencv4)|\1|" "$MP/third_party/opencv_linux.BUILD"
  fi
  touch "$MP/.prepared"
fi

rm -rf "$MP/aircanvas"
mkdir -p "$MP/aircanvas"
cd "$ROOT"
cp -R BUILD.bazel main.cpp Errors.h Camera Canvas Geometry GestureClassifier Hand HandTracker Image App "$MP/aircanvas/"

cd "$MP"
bazelisk build -c opt --define MEDIAPIPE_DISABLE_GPU=1 ${EXTRA[@]+"${EXTRA[@]}"} //aircanvas:aircanvas

if [ "${1:-}" = run ]; then
  GLOG_logtostderr=1 ./bazel-bin/aircanvas/aircanvas
fi
