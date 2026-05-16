add_executable (Underquarium "Underquarium.cpp" )

set(SFML_DIR "${CMAKE_SOURCE_DIR}/SFML-3.0.2/lib/cmake/SFML")
find_package(SFML 3 COMPONENTS System Window Graphics Audio REQUIRED)

target_link_libraries(Underquarium PRIVATE
    SFML::System
    SFML::Window
    SFML::Graphics
    SFML::Audio
)

set_property(TARGET Underquarium PROPERTY CXX_STANDARD 17)
set_property(TARGET Underquarium PROPERTY CXX_STANDARD_REQUIRED ON)