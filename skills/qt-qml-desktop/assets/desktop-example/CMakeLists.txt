cmake_minimum_required(VERSION 3.24)
project(DesktopExample LANGUAGES CXX)

find_package(Qt6 6.8 REQUIRED COMPONENTS Quick QuickControls2)
qt_standard_project_setup(REQUIRES 6.8)

include(FetchContent)
FetchContent_Declare(logfault
    URL https://codeload.github.com/jgaa/logfault/tar.gz/900b6f0227b52974b225cb476212fab72587d31e
    URL_HASH SHA256=e85384b51abff607b00acd04ac7aaf188d710ab8c19e289970838970e5edbc32
)
FetchContent_MakeAvailable(logfault)

qt_add_executable(desktop-example main.cpp)
target_compile_features(desktop-example PRIVATE cxx_std_17)
target_link_libraries(desktop-example PRIVATE Qt6::Quick Qt6::QuickControls2 logfault::logfault)
qt_add_qml_module(desktop-example
    URI Example.Desktop
    QML_FILES
        qml/Main.qml
        qml/NavigationButton.qml
        qml/PreferencesPage.qml
)
install(TARGETS desktop-example RUNTIME DESTINATION bin)
install(FILES org.example.DesktopExample.desktop DESTINATION share/applications)
