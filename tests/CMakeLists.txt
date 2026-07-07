add_executable(test_server_block
    test_server_block.cpp
)

target_link_libraries(test_server_block
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtcore
        nxtcommon
)

add_test(NAME test_server_block COMMAND test_server_block)

add_executable(test_location_block
    test_location_block.cpp
)

target_link_libraries(test_location_block
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtcore
        nxtcommon
)

add_test(NAME test_location_block COMMAND test_location_block)

add_executable(test_upstream_block
    test_upstream_block.cpp
)

target_link_libraries(test_upstream_block
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtcore
        nxtcommon
)

add_test(NAME test_upstream_block COMMAND test_upstream_block)

add_executable(test_ssl_config
    test_ssl_config.cpp
)

target_link_libraries(test_ssl_config
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtcore
        nxtcommon
)

add_test(NAME test_ssl_config COMMAND test_ssl_config)

add_executable(test_nginx_paths
    test_nginx_paths.cpp
)

target_link_libraries(test_nginx_paths
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtcore
        nxtcommon
)

add_test(NAME test_nginx_paths COMMAND test_nginx_paths)

add_executable(test_nginx_utils
    test_nginx_utils.cpp
)

target_link_libraries(test_nginx_utils
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtcommon
)

add_test(NAME test_nginx_utils COMMAND test_nginx_utils)

add_executable(test_config_serializer
    test_config_serializer.cpp
)

target_link_libraries(test_config_serializer
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtcommon
        nxtcore
)

add_test(NAME test_config_serializer COMMAND test_config_serializer)

add_executable(test_config_importer
    test_config_importer.cpp
)

target_link_libraries(test_config_importer
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtcore
        nxtcommon
)

add_test(NAME test_config_importer COMMAND test_config_importer)

add_executable(test_config_repository
    test_config_repository.cpp
)

target_link_libraries(test_config_repository
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtcore
        nxtcommon
)

add_test(NAME test_config_repository COMMAND test_config_repository)

add_executable(test_config_backup
    test_config_backup.cpp
)

target_link_libraries(test_config_backup
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtcore
        nxtcommon
)

add_test(NAME test_config_backup COMMAND test_config_backup)

add_executable(test_config_export
    test_config_export.cpp
)

target_link_libraries(test_config_export
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtcore
        nxtcommon
)

add_test(NAME test_config_export COMMAND test_config_export)

add_executable(test_monitor_history
    test_monitor_history.cpp
)

target_link_libraries(test_monitor_history
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtcore
        nxtcommon
)

add_test(NAME test_monitor_history COMMAND test_monitor_history)

add_executable(test_connection_store
    test_connection_store.cpp
)

target_link_libraries(test_connection_store
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtssh
)

add_test(NAME test_connection_store COMMAND test_connection_store)

add_executable(test_ssh_connection
    test_ssh_connection.cpp
)

target_link_libraries(test_ssh_connection
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtssh
)

add_test(NAME test_ssh_connection COMMAND test_ssh_connection)

add_executable(test_local_nginx_controller
    test_local_nginx_controller.cpp
)

target_link_libraries(test_local_nginx_controller
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtcore
        nxtcommon
)

add_test(NAME test_local_nginx_controller COMMAND test_local_nginx_controller)

add_executable(test_cluster_manager
    test_cluster_manager.cpp
)

target_link_libraries(test_cluster_manager
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtcore
        nxtcommon
)

add_test(NAME test_cluster_manager COMMAND test_cluster_manager)

add_executable(test_log_viewer_logic
    test_log_viewer_logic.cpp
)

target_link_libraries(test_log_viewer_logic
    PRIVATE
        Qt5::Core
        Qt5::Test
        nxtui
)

add_test(NAME test_log_viewer_logic COMMAND test_log_viewer_logic)
