# AirCanvas

Рисование в воздухе перед веб-камерой. Руку распознаёт MediaPipe, изображение обрабатывает OpenCV.

## Управление (правой рукой)

| Жест | Действие |
|---|---|
| Только указательный палец | рисовать |
| Только большой палец | стирать |
| Указательный и средний "буква V", держать 1 секунду | сменить цвет |

`C` очищает холст, `Esc` закрывает программу.

## Требования

macOS или Linux, веб-камера, Git, Python 3 с NumPy, [Bazelisk](https://github.com/bazelbuild/bazelisk), интернет при первой сборке.

## 1. Зависимости

### macOS

```bash
xcode-select --install
brew install bazelisk cmake numpy

mkdir -p ~/aircanvas-deps && cd ~/aircanvas-deps
git clone --depth 1 -b 4.10.0 https://github.com/opencv/opencv.git
git clone --depth 1 -b 4.10.0 https://github.com/opencv/opencv_contrib.git
cmake -S opencv -B opencv-build -DCMAKE_BUILD_TYPE=Release \
  -DOPENCV_EXTRA_MODULES_PATH=$PWD/opencv_contrib/modules \
  -DCMAKE_INSTALL_PREFIX=$PWD/opencv-4.10.0 \
  -DBUILD_TESTS=OFF -DBUILD_PERF_TESTS=OFF
cmake --build opencv-build -j 8
cmake --install opencv-build
```

Если OpenCV 4 установлен в другом месте: `export OPENCV_PREFIX=/путь`.

### Ubuntu / Debian

```bash
sudo apt-get install -y build-essential git python3 python3-numpy libopencv-contrib-dev
```

Bazelisk устанавливается по инструкции по ссылке выше.

## 2. Сборка и запуск

```bash
./build.sh run
```

Скрипт скачивает нужную версию MediaPipe в `.deps/`, применяет `mediapipe.patch`, собирает и запускает программу. Первая сборка долгая.

На macOS при первом запуске разрешите терминалу доступ к камере.

## Сохранение и загрузка

`S` сохраняет рисунок в `aircanvas.png`, `L` загружает его. При сборке через `build.sh` файл лежит в `.deps/mediapipe/`.

## Архитектура

| Часть | Классы | Ответственность |
|---|---|---|
| Ввод | `Camera`, `HandTracker` (интерфейсы `ICamera`, `IHandTracker`) | кадры и точки руки |
| Предметная область | `Hand`, `Point`, `Vector`, `Canvas` | модель руки, геометрия, холст |
| Бизнес-логика | `GestureClassifier`, `HoldDetector`, `AppController` | жесты и действия с холстом |
| Интерфейс | `Renderer`, `main` | отрисовка и клавиатура |

Ошибки передаются исключениями из иерархии `BaseError`. Ошибка сохранения или загрузки не закрывает программу.
