cmake_minimum_required(VERSION 3.10)
project(configng-gui VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt5 5.15 REQUIRED COMPONENTS Core Gui Widgets Network DBus)

set(LIB_SOURCES
    src/configreader.cpp src/configreader.h
    src/apihandler.cpp src/apihandler.h
    src/modulefactory.cpp src/modulefactory.h
    src/mainwindow.cpp src/mainwindow.h
    src/ui/categorypanel.cpp src/ui/categorypanel.h
    src/ui/systempanel.cpp src/ui/systempanel.h
    src/ui/networkpanel.cpp src/ui/networkpanel.h
    src/ui/softwarepanel.cpp src/ui/softwarepanel.h
    src/ui/localpanel.cpp src/ui/localpanel.h)

add_library(configng-core STATIC ${LIB_SOURCES})
target_include_directories(configng-core PUBLIC src src/ui)
target_link_libraries(configng-core PUBLIC Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Network Qt5::DBus)

add_executable(configng-gui src/main.cpp)
target_link_libraries(configng-gui PRIVATE configng-core)

install(TARGETS configng-gui RUNTIME DESTINATION bin)
install(FILES resources/config.jobs.json DESTINATION share/armbian-configng-gui)
install(FILES resources/polkit/org.armbian.configng-gui.policy DESTINATION share/polkit-1/actions)

set(CPACK_GENERATOR "DEB")
set(CPACK_PACKAGING_INSTALL_PREFIX "/usr")
set(CPACK_PACKAGE_NAME "armbian-configng-gui")
set(CPACK_PACKAGE_CONTACT "Armbian <info@armbian.com>")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Qt GUI for Armbian Config")
set(CPACK_DEBIAN_PACKAGE_SECTION "admin")
set(CPACK_DEBIAN_PACKAGE_DEPENDS "armbian-config (>= 24.8.4.1013.205248)")
set(CPACK_DEBIAN_PACKAGE_RECOMMENDS "policykit-1")
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
include(CPack)

enable_testing()
find_package(Qt5 5.15 QUIET COMPONENTS Test)
if(Qt5Test_FOUND)
    add_executable(test_apihandler tests/test_apihandler.cpp)
    target_link_libraries(test_apihandler PRIVATE configng-core Qt5::Test)
    add_test(NAME test_apihandler COMMAND test_apihandler)
endif()
