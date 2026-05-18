include(FetchContent)

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
)

FetchContent_MakeAvailable(SFML)

add_executable(Underquarium
    "Underquarium.cpp"
    "Game.cpp"
    "GameState.cpp"
    "Player.cpp"
    "Fish.cpp"
    "Map.cpp"
    "UI.cpp"
    "Audio.cpp"
    "Timer.cpp"
    "ScoreManager.cpp"
    "Settings.cpp"
)

target_link_libraries(Underquarium PRIVATE
    SFML::System
    SFML::Window
    SFML::Graphics
    SFML::Audio
)

set_property(TARGET Underquarium PROPERTY CXX_STANDARD 17)
set_property(TARGET Underquarium PROPERTY CXX_STANDARD_REQUIRED ON)