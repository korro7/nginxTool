set(UI_SOURCES
    models/connection_list_model.cpp
    models/site_list_model.cpp
    widgets/backup_panel.cpp
    widgets/cluster_deploy_dialog.cpp
    widgets/connection_dialog.cpp
    main_window.cpp
    widgets/location_form.cpp
    widgets/log_viewer.cpp
    widgets/monitor_chart.cpp
    widgets/site_list_widget.cpp
    widgets/site_form_widget.cpp
    widgets/ssl_form.cpp
    widgets/upstream_dialog.cpp
    widgets/upstream_form.cpp
    widgets/connection_manager_widget.cpp
    widgets/welcome_widget.cpp
)

add_library(nxtui STATIC ${UI_SOURCES} ../../resources/resources.qrc)

target_include_directories(nxtui
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(nxtui
    PUBLIC
        Qt5::Widgets
        nxtcore
        nxtcommon
)
