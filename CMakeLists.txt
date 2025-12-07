cmake_minimum_required(VERSION 3.16)
project(cardlib VERSION 0.1.0 LANGUAGES C)

option(CARDLIB_BUILD_EXAMPLES "Build example executables" ON)

add_library(cardlib
    src/string.c
    src/card.c
    src/deck.c
)

target_include_directories(cardlib
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(cardlib PUBLIC c_std_17)

set_target_properties(cardlib PROPERTIES
    OUTPUT_NAME cardlib
)

if(CARDLIB_BUILD_EXAMPLES)
    add_executable(cardlib_runtime src/main.c)
    target_link_libraries(cardlib_runtime PRIVATE cardlib)
endif()

include(GNUInstallDirs)
install(TARGETS cardlib
    EXPORT cardlibTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(EXPORT cardlibTargets
    NAMESPACE cardlib::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cardlib
)

include(CMakePackageConfigHelpers)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/cardlibConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/cardlibConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/cardlibConfig.cmake"
    COPYONLY
)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/cardlibConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/cardlibConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cardlib
)
