cmake_minimum_required(VERSION 3.16)
project(GameLab3)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    main.cpp

    1laba/board/Cell.cpp
    1laba/board/GameField.cpp
    1laba/entities/Robot.cpp
    1laba/entities/RobotFactory.cpp
    1laba/controller/Controller.cpp
    1laba/render/StandardRenderScheme.cpp
    1laba/render/FileRenderScheme.cpp
    1laba/render/ConsoleSupport.cpp

    2laba/abilities/AbilityFactory.cpp
    2laba/abilities/MeleeStrike.cpp
    2laba/abilities/RangedStrike.cpp
    2laba/abilities/Heal.cpp
    2laba/abilities/Teleport.cpp

    2laba/statuses/StatusFactory.cpp
    2laba/statuses/StatusProcessor.cpp
    2laba/statuses/Slow.cpp
    2laba/statuses/Overload.cpp
    2laba/statuses/Burn.cpp
    2laba/statuses/Shield.cpp

    3laba/core/GameBase.cpp
    3laba/ui/InputHandler.cpp
    3laba/persistence/SaveManager.cpp
    3laba/ui/Menu.cpp  
    3laba/strategies/FileLevelGenerator.cpp
    3laba/logging/LogConfig.cpp
    3laba/logging/TextUtil.cpp
    3laba/core/GameDifficulty.cpp
)

set(HEADERS
    1laba/config/GameConstants.hpp
    1laba/board/Cell.hpp
    1laba/board/GameField.hpp
    1laba/entities/Robot.hpp
    1laba/entities/RobotFactory.hpp
    1laba/controller/Controller.hpp
    1laba/render/Renderer.hpp
    1laba/render/RenderTypes.hpp
    1laba/render/StandardRenderScheme.hpp
    1laba/render/ConsoleSupport.hpp
    1laba/render/FileRenderScheme.hpp

    2laba/abilities/IAbility.hpp
    2laba/abilities/AbilityFactory.hpp
    2laba/abilities/MeleeStrike.hpp
    2laba/abilities/RangedStrike.hpp
    2laba/abilities/Heal.hpp
    2laba/abilities/Teleport.hpp

    2laba/statuses/IStatus.hpp
    2laba/statuses/StatusFactory.hpp
    2laba/statuses/StatusProcessor.hpp
    2laba/statuses/Slow.hpp
    2laba/statuses/Overload.hpp
    2laba/statuses/Burn.hpp
    2laba/statuses/Shield.hpp

    3laba/core/GameBase.hpp
    3laba/core/Game.hpp
    3laba/strategies/ILevelGenerator.hpp
    3laba/strategies/RandomLevelGenerator.hpp
    3laba/core/GameCommand.hpp
    3laba/ui/InputHandler.hpp
    3laba/persistence/SaveManager.hpp
    3laba/ui/Menu.hpp
    3laba/strategies/FileLevelGenerator.hpp
    
    3laba/logging/ILogger.hpp
    3laba/logging/LogSettings.hpp
    3laba/logging/LogConfig.hpp
    3laba/logging/GameLogger.hpp
    3laba/logging/TextUtil.hpp
    3laba/core/GameDifficulty.hpp

    )

add_executable(game ${SOURCES} ${HEADERS})
add_custom_command(TARGET game POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/config
            $<TARGET_FILE_DIR:game>/config
    COMMENT "Copying config files")
target_include_directories(game PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/1laba/config
    ${CMAKE_SOURCE_DIR}/1laba/board
    ${CMAKE_SOURCE_DIR}/1laba/entities
    ${CMAKE_SOURCE_DIR}/1laba/controller
    ${CMAKE_SOURCE_DIR}/1laba/render
    ${CMAKE_SOURCE_DIR}/2laba/abilities
    ${CMAKE_SOURCE_DIR}/2laba/statuses
    ${CMAKE_SOURCE_DIR}/3laba/core
    ${CMAKE_SOURCE_DIR}/3laba/strategies
    ${CMAKE_SOURCE_DIR}/3laba/ui
    ${CMAKE_SOURCE_DIR}/3laba/persistence
    ${CMAKE_SOURCE_DIR}/3laba/logging
    )
target_compile_definitions(game PRIVATE NOMINMAX)