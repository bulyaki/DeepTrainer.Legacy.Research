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

# Package the historical examples with the executable. Two spreadsheets
# include unused export columns after their last target.
set(samples "${CMAKE_CURRENT_SOURCE_DIR}/../WinForms/DataFiles")
set(prepared "${CMAKE_CURRENT_BINARY_DIR}/samples")
file(MAKE_DIRECTORY "${prepared}")
foreach(name sin SINX_per_X Spiral I5 F5 sqr_sqrt_1500_rows sqr_sqrt_15000_rows)
    configure_file("${samples}/${name}.csv" "${prepared}/${name}.csv" COPYONLY)
endforeach()
file(READ "${prepared}/I5.csv" rolling)
string(REPLACE ";;;;;0" "" rolling "${rolling}")
file(WRITE "${prepared}/I5.csv" "${rolling}")
file(READ "${prepared}/Spiral.csv" spiral)
string(REPLACE ";\n" "\n" spiral "${spiral}")
string(REGEX REPLACE ";$" "" spiral "${spiral}")
file(WRITE "${prepared}/Spiral.csv" "${spiral}")
add_custom_target(DeepTrainerSamples ALL
    DEPENDS DeepTrainerTesterQT
    COMMAND "${CMAKE_COMMAND}" -E copy_directory "${prepared}" "$<TARGET_FILE_DIR:DeepTrainerTesterQT>/DataFiles"
    VERBATIM)
