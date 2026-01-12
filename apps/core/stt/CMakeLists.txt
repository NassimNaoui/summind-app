cmake_minimum_required(VERSION 3.15)
project(stt_wrapper)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --------------------------
# 1️⃣ Ajouter whisper comme sous-projet
# --------------------------
add_subdirectory(whisper)  # build libwhisper

# --------------------------
# 2️⃣ Inclure les headers
# --------------------------
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}                 # wrapper + wav
    ${CMAKE_CURRENT_SOURCE_DIR}/whisper/include # whisper.h
)

# --------------------------
# 3️⃣ Sources
# --------------------------
set(SOURCES
    whisper_engine.cpp
    wav.cpp
    test_main.cpp
)

# --------------------------
# 4️⃣ Créer l'exécutable et linker whisper
# --------------------------
add_executable(test_whisper ${SOURCES})
target_link_libraries(test_whisper whisper)

# --------------------------
# 5️⃣ Optionnel : flags macOS
# --------------------------
if(APPLE)
    set_target_properties(test_whisper PROPERTIES
        MACOSX_RPATH ON
    )
endif()
