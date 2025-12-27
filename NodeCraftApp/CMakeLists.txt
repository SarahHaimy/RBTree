cmake_minimum_required(VERSION 3.30.5)
project(NodeCraftApp LANGUAGES CXX)

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS Widgets Quick QuickControls2 Qml)


set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


# Add executable
qt_add_executable(NodeCraftApp
    main.cpp
    backend/Backend.cpp
    ui/mainwindow.ui
    backend/leaderboard.h
    core/include/corruptionapplier.h
    core/include/puzzlebank.h
    core/include/PuzzleTypes.h
    core/include/GameSession.h
    core/include/player.h
    core/include/RBTree.h
    core/include/treebuilder.h
    backend/leaderboard.cpp
    core/src/engine.cpp
    core/src/gamesession.cpp
    core/src/corruptionapplier.cpp
    core/src/puzzlebank.cpp
    core/src/treebuilder.cpp
)

# Include directories
target_include_directories(NodeCraftApp PRIVATE
    backend
    core/include
    core/src
)

# Add QML module
qt_add_qml_module(NodeCraftApp
    URI NodeCraftApp
    VERSION 1.0
    QML_FILES
        qml/Main.qml
        qml/NodeCraft/Constants.qml
        qml/NodeCraft/EventListModel.qml
        qml/NodeCraft/EventListSimulator.qml
        qml/NodeCraftContent/App.qml
        qml/NodeCraftContent/firstPage.qml
        qml/NodeCraftContent/gameChoice.qml
    SOURCES
        homepage.cpp
        backend/Backend.cpp

)



# Link Qt libraries
target_link_libraries(NodeCraftApp
    PRIVATE Qt6::Widgets Qt6::Quick Qt6::QuickControls2 Qt6::Qml
)
target_include_directories(NodeCraftApp PRIVATE
    backend
    core/include
    core/src
)


set(UI_FILES
    homepage.ui
)

add_executable(MyApp
    main.cpp
    homepage.cpp
    ${UI_HEADERS}
)
qt_add_resources(NodeCraftApp "resources.qrc"
    PREFIX "/"
    FILES
        qml/Main.qml
        qml/NodeCraft/Constants.qml
        qml/NodeCraft/EventListModel.qml
        qml/NodeCraft/EventListSimulator.qml
        qml/NodeCraftContent/App.qml
        qml/NodeCraftContent/firstPage.qml
        qml/NodeCraftContent/gameChoice.qml
)
