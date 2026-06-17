set(SOURCES
    main.cpp
)

set(HEADERS
)

add_subdirectory(core)
add_subdirectory(ui)

qt5_add_resources(RESOURCES ${CMAKE_CURRENT_SOURCE_DIR}/../resources/resources.qrc)

set(WINDOWS_RESOURCES)
if(WIN32)
    set(WINDOWS_RESOURCES ${CMAKE_CURRENT_SOURCE_DIR}/../resources/app.rc)
endif()

add_executable(FileDiffPro WIN32 ${SOURCES} ${HEADERS} ${RESOURCES} ${WINDOWS_RESOURCES})

target_link_libraries(FileDiffPro PRIVATE
    Qt5::Widgets
    Qt5::Core
    Qt5::Concurrent
    FileDiffProCore
    FileDiffProUI
)

set_target_properties(FileDiffPro PROPERTIES
    WIN32_EXECUTABLE TRUE
)

# Deploy Qt dependencies on Windows
if(WIN32)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${CMAKE_PREFIX_PATH}/bin")
    if(WINDEPLOYQT_EXECUTABLE)
        add_custom_command(TARGET FileDiffPro POST_BUILD
            COMMAND "${WINDEPLOYQT_EXECUTABLE}" --no-compiler-runtime --no-system-d3d-compiler --no-opengl-sw
                    "$<TARGET_FILE:FileDiffPro>"
            COMMENT "Deploying Qt dependencies..."
        )
    endif()
endif()

# Testing
find_package(Qt5 COMPONENTS Test REQUIRED)

add_executable(TestTextDocument ../tests/test_textdocument.cpp)
target_link_libraries(TestTextDocument PRIVATE Qt5::Test FileDiffProCore)
set_target_properties(TestTextDocument PROPERTIES RUNTIME_OUTPUT_DIRECTORY_RELEASE $<TARGET_FILE_DIR:FileDiffPro>)
add_test(NAME TestTextDocument COMMAND $<TARGET_FILE:TestTextDocument>)
set_tests_properties(TestTextDocument PROPERTIES
    WORKING_DIRECTORY $<TARGET_FILE_DIR:FileDiffPro>
    ENVIRONMENT "PATH=${CMAKE_PREFIX_PATH}/bin;$<TARGET_FILE_DIR:FileDiffPro>;$ENV{PATH}"
)

add_executable(TestCodecManager ../tests/test_codecmanager.cpp)
target_link_libraries(TestCodecManager PRIVATE Qt5::Test FileDiffProCore)
set_target_properties(TestCodecManager PROPERTIES RUNTIME_OUTPUT_DIRECTORY_RELEASE $<TARGET_FILE_DIR:FileDiffPro>)
add_test(NAME TestCodecManager COMMAND $<TARGET_FILE:TestCodecManager>)
set_tests_properties(TestCodecManager PROPERTIES
    WORKING_DIRECTORY $<TARGET_FILE_DIR:FileDiffPro>
    ENVIRONMENT "PATH=${CMAKE_PREFIX_PATH}/bin;$<TARGET_FILE_DIR:FileDiffPro>;$ENV{PATH}"
)

add_executable(TestDiffEngine ../tests/test_diffengine.cpp)
target_link_libraries(TestDiffEngine PRIVATE Qt5::Test FileDiffProCore)
set_target_properties(TestDiffEngine PROPERTIES RUNTIME_OUTPUT_DIRECTORY_RELEASE $<TARGET_FILE_DIR:FileDiffPro>)
add_test(NAME TestDiffEngine COMMAND $<TARGET_FILE:TestDiffEngine>)
set_tests_properties(TestDiffEngine PROPERTIES
    WORKING_DIRECTORY $<TARGET_FILE_DIR:FileDiffPro>
    ENVIRONMENT "PATH=${CMAKE_PREFIX_PATH}/bin;$<TARGET_FILE_DIR:FileDiffPro>;$ENV{PATH}"
)

add_executable(TestFileComparator ../tests/test_filecomparator.cpp)
target_link_libraries(TestFileComparator PRIVATE Qt5::Test Qt5::Concurrent FileDiffProCore)
set_target_properties(TestFileComparator PROPERTIES RUNTIME_OUTPUT_DIRECTORY_RELEASE $<TARGET_FILE_DIR:FileDiffPro>)
add_test(NAME TestFileComparator COMMAND $<TARGET_FILE:TestFileComparator>)
set_tests_properties(TestFileComparator PROPERTIES
    WORKING_DIRECTORY $<TARGET_FILE_DIR:FileDiffPro>
    ENVIRONMENT "PATH=${CMAKE_PREFIX_PATH}/bin;$<TARGET_FILE_DIR:FileDiffPro>;$ENV{PATH}"
)