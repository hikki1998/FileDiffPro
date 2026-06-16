set(SOURCES
    main.cpp
    core/TextDocument.cpp
    core/CodecManager.cpp
    core/DiffEngine.cpp
    core/FileComparator.cpp
    ui/MainWindow.cpp
    ui/DiffTextEdit.cpp
    ui/DiffScrollBar.cpp
)

set(HEADERS
    core/TextDocument.h
    core/CodecManager.h
    core/DiffEngine.h
    core/FileComparator.h
    ui/MainWindow.h
    ui/DiffTextEdit.h
    ui/DiffScrollBar.h
)

add_subdirectory(core)
add_subdirectory(ui)

qt5_add_resources(RESOURCES resources/resources.qrc)

add_executable(FileDiffPro WIN32 ${SOURCES} ${HEADERS} ${RESOURCES})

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

# Testing
enable_testing()
find_package(Qt5 COMPONENTS Test REQUIRED)

add_executable(TestTextDocument tests/test_textdocument.cpp)
target_link_libraries(TestTextDocument PRIVATE Qt5::Test FileDiffProCore)
add_test(NAME TestTextDocument COMMAND TestTextDocument)

add_executable(TestCodecManager tests/test_codecmanager.cpp)
target_link_libraries(TestCodecManager PRIVATE Qt5::Test FileDiffProCore)
add_test(NAME TestCodecManager COMMAND TestCodecManager)

add_executable(TestDiffEngine tests/test_diffengine.cpp)
target_link_libraries(TestDiffEngine PRIVATE Qt5::Test FileDiffProCore)
add_test(NAME TestDiffEngine COMMAND TestDiffEngine)

add_executable(TestFileComparator tests/test_filecomparator.cpp)
target_link_libraries(TestFileComparator PRIVATE Qt5::Test Qt5::Concurrent FileDiffProCore)
add_test(NAME TestFileComparator COMMAND TestFileComparator)