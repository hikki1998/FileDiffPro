set(CORE_SOURCES
    TextDocument.cpp
    CodecManager.cpp
    DiffEngine.cpp
    FileComparator.cpp
)

set(CORE_HEADERS
    TextDocument.h
    CodecManager.h
    DiffEngine.h
    FileComparator.h
)

add_library(FileDiffProCore STATIC ${CORE_SOURCES} ${CORE_HEADERS})

target_link_libraries(FileDiffProCore PRIVATE Qt5::Core Qt5::Concurrent)