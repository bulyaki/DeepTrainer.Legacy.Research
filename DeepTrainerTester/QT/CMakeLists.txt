cmake_minimum_required(VERSION 3.16)

# Try Qt6 first, then Qt5
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Prefer/require Qt6 on Apple Silicon to avoid deprecated AGL linkage
if(APPLE AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(arm64|aarch64)$")
    find_package(Qt6 COMPONENTS Widgets REQUIRED)
else()
    find_package(QT NAMES Qt6 Qt5 COMPONENTS Widgets REQUIRED)
    find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Widgets REQUIRED)
endif()

add_executable(DeepTrainerTesterQT
	"src/main.cpp"
	"src/MainWindow.h"
	"src/MainWindow.cpp"
	"src/DatasetModel.h"
	"src/DatasetModel.cpp"
    "src/TrainingWorker.h"
    "src/TrainingWorker.cpp"
    "src/NetworkSetupWidget.h"
    "src/NetworkSetupWidget.cpp"
)

if(TARGET Qt6::Widgets)
    target_link_libraries(DeepTrainerTesterQT PRIVATE Qt6::Widgets DeepTrainerLib.StaticGraph)
else()
    target_link_libraries(DeepTrainerTesterQT PRIVATE Qt${QT_VERSION_MAJOR}::Widgets DeepTrainerLib.StaticGraph)
endif()

target_compile_features(DeepTrainerTesterQT PRIVATE cxx_std_17)

# On macOS, make a bundle for nicer UX
if(APPLE)
	set_target_properties(DeepTrainerTesterQT PROPERTIES MACOSX_BUNDLE TRUE)
endif()


