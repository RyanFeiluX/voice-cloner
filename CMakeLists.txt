cmake_minimum_required(VERSION 3.16)

# Read version from single source of truth
# Auto-reconfigure when VERSION.txt changes
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/VERSION.txt")
file(READ "${CMAKE_SOURCE_DIR}/VERSION.txt" APP_VERSION_RAW)
string(STRIP "${APP_VERSION_RAW}" APP_VERSION)
string(REPLACE "." ";" VERSION_PARTS "${APP_VERSION}")
list(GET VERSION_PARTS 0 APP_VERSION_MAJOR)
list(GET VERSION_PARTS 1 APP_VERSION_MINOR)
list(GET VERSION_PARTS 2 APP_VERSION_PATCH)

# Configure windres - use environment variable or let CMake auto-detect from PATH
if(DEFINED ENV{WINDRES_PATH})
    set(CMAKE_RC_COMPILER "$ENV{WINDRES_PATH}")
else()
    # Try common MinGW paths on Windows
    find_program(CMAKE_RC_COMPILER windres
        PATHS
            "D:/Qt/Tools/mingw1310_64/bin"
            "$ENV{ChocolateyInstall}/lib/mingw/tools/install/mingw64/bin"
            "$ENV{ProgramFiles}/mingw64/bin"
    )
endif()

project(VoiceCloner VERSION ${APP_VERSION} LANGUAGES CXX RC)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Quick Qml Network Multimedia LinguistTools)

qt_standard_project_setup(REQUIRES 6.5)

# Generate version.h from template
configure_file(
    "${CMAKE_SOURCE_DIR}/version.h.in"
    "${CMAKE_BINARY_DIR}/generated/version.h"
)

set(SOURCES
    src/main.cpp
    src/app/Application.cpp
    src/app/Config.cpp
    src/core/VoiceRecord.cpp
    src/core/QwenVoiceCloner.cpp
    src/core/CozeVoiceCloner.cpp
    src/core/CosyVoiceVoiceCloner.cpp
    src/core/AudioEncoder.cpp
    src/core/LogModel.cpp
    src/core/MediaExtractor.cpp
    src/network/HttpClient.cpp
)

set(HEADERS
    src/app/Application.h
    src/app/Config.h
    src/core/VoiceCloner.h
    src/core/VoiceRecord.h
    src/core/QwenVoiceCloner.h
    src/core/CozeVoiceCloner.h
    src/core/CosyVoiceVoiceCloner.h
    src/core/AudioEncoder.h
    src/core/LogModel.h
    src/core/MediaExtractor.h
    src/network/HttpClient.h
    include/Types.h
)

set(QML_FILES
    src/ui/qml/main.qml
    src/ui/qml/ProviderSelector.qml
    src/ui/qml/AudioUploader.qml
    src/ui/qml/ResultPanel.qml
    src/ui/qml/VoiceListView.qml
    src/ui/qml/SettingsDialog.qml
    src/ui/qml/ResultPopup.qml
    src/ui/qml/LogPanel.qml
    src/ui/qml/VoiceManagerDialog.qml
    src/ui/qml/VoicePreview.qml
)

set(RESOURCES
    src/ui/resources/resources.qrc
)

qt_add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} ${RESOURCES})

qt_add_qml_module(${PROJECT_NAME}
    URI VoiceCloner
    VERSION 1.0
    QML_FILES ${QML_FILES}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Quick
    Qt6::Qml
    Qt6::Network
    Qt6::Multimedia
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_BINARY_DIR}/generated
)

if(WIN32)
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
    else()
        set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE FALSE)
    endif()
    set_target_properties(${PROJECT_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    )
    target_sources(${PROJECT_NAME} PRIVATE "${CMAKE_SOURCE_DIR}/app.rc")
endif()

install(TARGETS ${PROJECT_NAME}
    BUNDLE DESTINATION .
    RUNTIME DESTINATION bin
)

if(WIN32)
    # Derive Qt installation prefix from Qt6 cmake config path
    get_filename_component(QT_INSTALL_PREFIX "${Qt6_DIR}/../../.." ABSOLUTE)

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E echo "Run windeployqt to package Qt DLLs:"
        COMMAND "${CMAKE_COMMAND}" -E echo "  windeployqt --qmldir ${CMAKE_BINARY_DIR}/VoiceCloner/qml $<TARGET_FILE:${PROJECT_NAME}>"
    )
    # Copy QML modules that windeployqt misses
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${QT_INSTALL_PREFIX}/qml/QtMultimedia"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/qml/QtMultimedia"
        COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${QT_INSTALL_PREFIX}/qml/QtQuick"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/qml/QtQuick"
        COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${QT_INSTALL_PREFIX}/qml/QtQml"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/qml/QtQml"
        COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${QT_INSTALL_PREFIX}/qml/QML"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/qml/QML"
    )
    # Copy QML backend DLLs that windeployqt misses (needed by QML plugin modules)
    set(QML_BACKEND_DLLS
        Qt6QuickControls2.dll
        Qt6QuickControls2Basic.dll
        Qt6QuickControls2BasicStyleImpl.dll
        Qt6QuickControls2FluentWinUI3StyleImpl.dll
        Qt6QuickControls2Fusion.dll
        Qt6QuickControls2FusionStyleImpl.dll
        Qt6QuickControls2Imagine.dll
        Qt6QuickControls2ImagineStyleImpl.dll
        Qt6QuickControls2Impl.dll
        Qt6QuickControls2Material.dll
        Qt6QuickControls2MaterialStyleImpl.dll
        Qt6QuickControls2Universal.dll
        Qt6QuickControls2UniversalStyleImpl.dll
        Qt6QuickControls2WindowsStyleImpl.dll
        Qt6QuickDialogs2.dll
        Qt6QuickDialogs2QuickImpl.dll
        Qt6QuickDialogs2Utils.dll
        Qt6QuickEffects.dll
        Qt6QuickLayouts.dll
        Qt6QuickParticles.dll
        Qt6QuickShapes.dll
        Qt6QuickShapesDesignHelpers.dll
        Qt6QuickTemplates2.dll
        Qt6QuickTimeline.dll
        Qt6QuickTimelineBlendTrees.dll
        Qt6QuickVectorImage.dll
        Qt6QuickVectorImageHelpers.dll
    )
    foreach(DLL ${QML_BACKEND_DLLS})
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "${QT_INSTALL_PREFIX}/bin/${DLL}"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/${DLL}"
        )
    endforeach()
    # Copy multimedia backend plugins
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E make_directory
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/multimedia"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${QT_INSTALL_PREFIX}/plugins/multimedia/ffmpegmediaplugin.dll"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/multimedia/ffmpegmediaplugin.dll"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${QT_INSTALL_PREFIX}/plugins/multimedia/windowsmediaplugin.dll"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/multimedia/windowsmediaplugin.dll"
    )

    # Copy ffmpeg.exe, ffprobe.exe, and required DLLs for video audio extraction
    set(FFMPEG_TOOLS_DIR "${CMAKE_SOURCE_DIR}/tools")
    set(FFMPEG_RUNTIME_DEST "$<TARGET_FILE_DIR:${PROJECT_NAME}>")
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${FFMPEG_TOOLS_DIR}/ffmpeg.exe"
            "${FFMPEG_RUNTIME_DEST}/ffmpeg.exe"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${FFMPEG_TOOLS_DIR}/ffprobe.exe"
            "${FFMPEG_RUNTIME_DEST}/ffprobe.exe"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${FFMPEG_TOOLS_DIR}/avcodec-61.dll"
            "${FFMPEG_RUNTIME_DEST}/avcodec-61.dll"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${FFMPEG_TOOLS_DIR}/avformat-61.dll"
            "${FFMPEG_RUNTIME_DEST}/avformat-61.dll"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${FFMPEG_TOOLS_DIR}/avutil-59.dll"
            "${FFMPEG_RUNTIME_DEST}/avutil-59.dll"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${FFMPEG_TOOLS_DIR}/avdevice-61.dll"
            "${FFMPEG_RUNTIME_DEST}/avdevice-61.dll"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${FFMPEG_TOOLS_DIR}/avfilter-10.dll"
            "${FFMPEG_RUNTIME_DEST}/avfilter-10.dll"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${FFMPEG_TOOLS_DIR}/postproc-58.dll"
            "${FFMPEG_RUNTIME_DEST}/postproc-58.dll"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${FFMPEG_TOOLS_DIR}/swresample-5.dll"
            "${FFMPEG_RUNTIME_DEST}/swresample-5.dll"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${FFMPEG_TOOLS_DIR}/swscale-8.dll"
            "${FFMPEG_RUNTIME_DEST}/swscale-8.dll"
        COMMENT "Copying ffmpeg runtime for video support"
    )
endif()

# Generate installer version include file from VERSION.txt
# Re-generates when VERSION.txt changes
configure_file(
    "${CMAKE_SOURCE_DIR}/app_version.iss.inc.in"
    "${CMAKE_BINARY_DIR}/app_version.iss.inc"
    IMMEDIATE
)

# Translations
set(TS_FILES
    ${CMAKE_SOURCE_DIR}/translations/VoiceCloner_en.ts
    ${CMAKE_SOURCE_DIR}/translations/VoiceCloner_zh.ts
)
qt_add_translations(${PROJECT_NAME}
    TS_FILES ${TS_FILES}
    SOURCES ${SOURCES} ${HEADERS} ${QML_FILES}
)
