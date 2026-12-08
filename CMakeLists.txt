cmake_minimum_required(VERSION 3.19)
project(FileViewer LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(FileViewer
    WIN32 MACOSX_BUNDLE
    src/main.cpp
    src/mainwindow.cpp
    src/FileMode.cpp
    src/SingleFileFactory.cpp
    src/SingleFileMode.cpp
    src/ui/mainwindow.ui
    src/ui/RegexRulesDialog.ui
    src/ui/CaptureDialog.ui
    src/DirectoryFactory.cpp
    src/DirectoryMode.cpp
    src/Subject.cpp
    src/FilterStrategy.cpp
    src/HighlightStrategy.cpp
    src/RegexProcessor.cpp
    src/RegexRulesDialog.cpp
    src/CaptureDialog.cpp
    src/FileViewerFacade.cpp
    include/mainwindow.h
    include/FileMode.h
    include/FileModeFactory.h
    include/SingleFileFactory.h
    include/SingleFileMode.h
    include/DirectoryFactory.h
    include/DirectoryMode.h
    include/Observer.h
    include/Subject.h
    include/FilterStrategy.h
    include/HighlightStrategy.h
    include/RegexProcessor.h
    include/RegexRulesDialog.h
    include/RegexStrategy.h
    include/CaptureDialog.h
    include/FileViewerFacade.h
)

target_link_libraries(FileViewer
    PRIVATE
        Qt::Core
        Qt::Widgets
)

target_include_directories(FileViewer PRIVATE include)

set_target_properties(FileViewer PROPERTIES
    AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/src/ui"
)

include(GNUInstallDirs)

install(TARGETS FileViewer
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET FileViewer
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
