cmake_minimum_required(VERSION 3.16)

project(typerpato
    VERSION 0.1.0
    DESCRIPTION "Header-only type introspection helpers"
    LANGUAGES CXX
)

add_library(typerpato INTERFACE)
add_library(typerpato::typerpato ALIAS typerpato)

target_compile_features(typerpato INTERFACE cxx_std_20)
target_include_directories(typerpato
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

option(TYPERPATO_BUILD_EXAMPLES "Build typerpato sample programs" ON)

if(TYPERPATO_BUILD_EXAMPLES)
    add_executable(example examples/main.cpp)
    target_link_libraries(example PRIVATE typerpato::typerpato)

    add_custom_target(examples ALL
        DEPENDS example
    )
endif()

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/typerpatoConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/typerpatoConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/typerpatoConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/typerpato
)

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(TARGETS typerpato
    EXPORT typerpatoTargets
)

install(EXPORT typerpatoTargets
    NAMESPACE typerpato::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/typerpato
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/typerpatoConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/typerpatoConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/typerpato
)
