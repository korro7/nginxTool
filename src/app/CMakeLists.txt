set(APP_TRANSLATION_TS_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/../../resources/translations/nginx-tool_zh_CN.ts
    ${CMAKE_CURRENT_SOURCE_DIR}/../../resources/translations/nginx-tool_en_US.ts
)

qt5_add_translation(APP_TRANSLATION_QM_FILES ${APP_TRANSLATION_TS_FILES})

add_custom_target(app_translations ALL DEPENDS ${APP_TRANSLATION_QM_FILES})

if(WIN32)
    add_executable(nginx-tools WIN32
        main.cpp
        ../../resources/app.rc
    )
else()
    add_executable(nginx-tools
        main.cpp
    )
endif()

add_dependencies(nginx-tools app_translations)

target_link_libraries(nginx-tools
    PRIVATE
        Qt5::Widgets
        nxtui
        nxtcore
        nxtcommon
        nxtssh
)

add_custom_command(
    TARGET nginx-tools POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${APP_TRANSLATION_QM_FILES}
            $<TARGET_FILE_DIR:nginx-tools>
    COMMENT "Copying translation catalogs next to nginx-tools"
)

install(TARGETS nginx-tools
    RUNTIME DESTINATION .
    BUNDLE DESTINATION .
)

install(FILES ${APP_TRANSLATION_QM_FILES}
    DESTINATION .
)
