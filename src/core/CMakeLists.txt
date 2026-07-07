set(CORE_SOURCES
    backup/config_backup.cpp
    backup/config_export.cpp
    controller/cluster_manager.cpp
    controller/inginx_controller.cpp
    controller/local_nginx_controller.cpp
    controller/nginx_platform.cpp
    controller/remote_nginx_controller.cpp
    monitor/monitor_history.cpp
    monitor/status_poller.cpp
    model/location_block.cpp
    model/config_repository.cpp
    model/upstream_block.cpp
    model/server_block.cpp
    model/nginx_config.cpp
    model/nginx_paths.cpp
    model/config_importer.cpp
)

add_library(nxtcore STATIC ${CORE_SOURCES})

target_include_directories(nxtcore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(nxtcore
    PUBLIC
        Qt5::Core
        Qt5::Network
        Qt5::Sql
        nxtcommon
        nxtssh
)
