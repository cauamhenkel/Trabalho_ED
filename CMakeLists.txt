cmake_minimum_required(VERSION 3.15)

project(TrabalhoFinalED VERSION 1.0 LANGUAGES CXX)

# 1. Define o padrão do C++
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 3. Define o executável usando todos os fontes encontrados automaticamente
# Em vez de usar file(GLOB), liste os arquivos diretamente aqui:
add_executable(${PROJECT_NAME}
    src/main.cpp

    src/core/assets.cpp
    src/core/burgers_and_assorted.cpp
    src/core/buttons.cpp
    src/core/game.cpp
    src/core/graphics.cpp
    src/core/timer.cpp
    src/core/clients_and_assorted.cpp

    src/states/credits.cpp
    src/states/gameplay_left_screen.cpp
    src/states/gameplay_main_screen.cpp
    src/states/gameplay_right_screen.cpp
    src/states/gameplay.cpp
    src/states/history.cpp
    src/states/how_to_play.cpp
    src/states/main_menu.cpp
    src/states/options.cpp
    src/states/paused_menu.cpp
    src/states/performance_report.cpp

    src/structures/avl.cpp
    src/structures/double_linked_list.cpp
    src/structures/dynamic_array.cpp
    src/structures/hash.cpp
    src/structures/heap.cpp
    src/structures/queue.cpp
    src/structures/stack.cpp
)

# 4. Inclui a pasta de headers local do projeto
target_include_directories(${PROJECT_NAME} PRIVATE
    include/core
    include/structures
    include/states
)

# ==============================================================================
# 5. GERENCIAMENTO DA RAYLIB (Compatível com múltiplos PCs)
# ==============================================================================

# Procura a raylib no sistema (permite que cada um instale no seu caminho padrão ou use variáveis de ambiente)
find_package(raylib QUIET)

if(NOT raylib_FOUND)
    # Fallback caso o find_package não ache: permite definir via variável de ambiente RAYLIB_PATH ou usa caminhos comuns
    if(NOT DEFINED RAYLIB_PATH)
        if(WIN32)
            set(RAYLIB_PATH "C:/raylib" CACHE PATH "Caminho para a Raylib")
        else()
            set(RAYLIB_PATH "/usr/local" CACHE PATH "Caminho para a Raylib")
        endif()
    endif()

    target_include_directories(${PROJECT_NAME} PRIVATE "${RAYLIB_PATH}/include")
    
    find_library(RAYLIB_STATIC_LIB
        NAMES raylib libraylib
        PATHS "${RAYLIB_PATH}/lib"
        REQUIRED
    )
    
    target_link_libraries(${PROJECT_NAME} PRIVATE 
        ${RAYLIB_STATIC_LIB}
    )
else()
    target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
endif()

# Dependências extras do Windows para a Raylib
if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE opengl32 gdi32 winmm)
endif()

# Arquivos de entrada padrão (relativos à raiz do projeto)
set(ORDERS_FILE "${CMAKE_SOURCE_DIR}/pedidos.txt" CACHE FILEPATH "Arquivo de pedidos")
set(SECOND_FILE "${CMAKE_SOURCE_DIR}/historico.txt"   CACHE FILEPATH "Segundo arquivo de entrada")

add_custom_target(run
    COMMAND $<TARGET_FILE:${PROJECT_NAME}> "${ORDERS_FILE}" "${SECOND_FILE}"
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    DEPENDS ${PROJECT_NAME}
    USES_TERMINAL
)

add_custom_target(copy_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
)

if(MINGW)
    target_link_options(${PROJECT_NAME} PRIVATE -static)
endif()