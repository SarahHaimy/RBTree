cmake_minimum_required(VERSION 3.22)
project(NodeCraftApp LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

qt_add_executable(NodeCraftApp
    main.cpp
    core/include/corruptionapplier.h
    core/include/puzzlebank.h
    core/include/PuzzleTypes.h
    core/include/GameSession.h
    core/include/player.h
    core/include/RBTree.h
    core/include/treebuilder.h
    core/src/engine.cpp
    core/src/gamesession.cpp
    core/src/corruptionapplier.cpp
    core/src/puzzlebank.cpp
    core/src/treebuilder.cpp
    ui/uistyle.h
    ui/gamechoice.h ui/gamechoice.cpp ui/gamechoice.ui
    ui/gameplay.h ui/gameplay.cpp ui/gameplay.ui
    ui/homepage.h ui/homepage.cpp ui/homepage.ui
    ui/leaderboard.h ui/leaderboard.cpp ui/leaderboard.ui
    ui/startpage.h ui/startpage.cpp ui/startpage.ui
    ui/validationfailed.h ui/validationfailed.cpp ui/validationfailed.ui
    ui/validationsuccess.h ui/validationsuccess.cpp ui/validationsuccess.ui
)

set_source_files_properties(img/green-removebg-preview.png PROPERTIES QT_RESOURCE_ALIAS "easy.png")
set_source_files_properties(img/yellow-removebg-preview.png PROPERTIES QT_RESOURCE_ALIAS "medium.png")
set_source_files_properties(img/red-removebg-preview.png PROPERTIES QT_RESOURCE_ALIAS "hard.png")

qt_add_resources(NodeCraftApp "app_images"
    PREFIX "/images"
    FILES
        img/green-removebg-preview.png
        img/yellow-removebg-preview.png
        img/red-removebg-preview.png
)

target_include_directories(NodeCraftApp PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    core/include
    core/src
    ui
)

target_link_libraries(NodeCraftApp PRIVATE Qt6::Widgets)
