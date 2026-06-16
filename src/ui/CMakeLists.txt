set(UI_SOURCES
    MainWindow.cpp
    DiffTextEdit.cpp
    DiffScrollBar.cpp
    EncodingComboBox.cpp
)

set(UI_HEADERS
    MainWindow.h
    DiffTextEdit.h
    DiffScrollBar.h
    EncodingComboBox.h
)

add_library(FileDiffProUI STATIC ${UI_SOURCES} ${UI_HEADERS})

target_link_libraries(FileDiffProUI PRIVATE
    Qt5::Widgets
    Qt5::Core
    FileDiffProCore
)