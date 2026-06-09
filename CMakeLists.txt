cmake_minimum_required(VERSION 3.16)

project(VoiceCloner VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Quick Qml Network)

qt_standard_project_setup(REQUIRES 6.5)

set(SOURCES
    src/main.cpp
    src/app/Application.cpp
    src/app/Config.cpp
    src/core/VoiceRecord.cpp
    src/core/QwenVoiceCloner.cpp
    src/core/AudioEncoder.cpp
    src/core/LogModel.cpp
    src/network/HttpClient.cpp
)

set(HEADERS
    src/app/Application.h
    src/app/Config.h
    src/core/VoiceCloner.h
    src/core/VoiceRecord.h
    src/core/QwenVoiceCloner.h
    src/core/AudioEncoder.h
    src/core/LogModel.h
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
)

qt_add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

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
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE FALSE
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    )
endif()

install(TARGETS ${PROJECT_NAME}
    BUNDLE DESTINATION .
    RUNTIME DESTINATION bin
)

if(WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E echo "Run windeployqt to package Qt DLLs:"
        COMMAND "${CMAKE_COMMAND}" -E echo "  windeployqt --qmldir ${CMAKE_BINARY_DIR}/VoiceCloner/qml $<TARGET_FILE:${PROJECT_NAME}>"
    )
endif()
