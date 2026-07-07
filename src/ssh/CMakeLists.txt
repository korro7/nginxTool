add_library(nxtssh STATIC
    connection_store.cpp
    ssh_connection.cpp
    ssh_credential.cpp
    ssh_session_manager.cpp
)

target_include_directories(nxtssh PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(nxtssh
    PUBLIC
        Qt5::Core
)
