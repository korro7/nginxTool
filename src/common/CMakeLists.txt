set(COMMON_SOURCES
    platform_utils.cpp
    nginx_utils.cpp
)

add_library(nxtcommon STATIC ${COMMON_SOURCES})

target_include_directories(nxtcommon PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(nxtcommon
    PUBLIC
        Qt5::Core
)
