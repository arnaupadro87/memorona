add_library(MemoronaCore STATIC
    core/ranking.h
    core/ranking.cpp
    core/difficultylevel.h
    core/difficultylevel.cpp
)

target_include_directories(MemoronaCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/core)

target_link_libraries(MemoronaCore PUBLIC Qt${QT_VERSION_MAJOR}::Core)

set(TS_FILES ${CMAKE_SOURCE_DIR}/i18n/Memorona_ca_ES.ts)

add_executable(OnaMemorona
    main.cpp
    ui/ClickableCard.h
    ui/mainwindow.h
    ui/mainwindow.cpp
    ui/rankingdialog.h
    ui/rankingdialog.cpp
    ${CMAKE_SOURCE_DIR}/i18n/i18n.qrc
    ${CMAKE_SOURCE_DIR}/resources/images.qrc
)

target_include_directories(OnaMemorona PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/ui)

target_link_libraries(OnaMemorona PRIVATE Qt${QT_VERSION_MAJOR}::Widgets MemoronaCore)

qt_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})

set_target_properties(OnaMemorona PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER my.example.com
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)
