# CMakeList.txt: проект CMake для SuperCppProject; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
#

# Добавьте источник в исполняемый файл этого проекта.
add_executable (SuperCppProject "SuperCppProject.cpp" "SuperCppProject.h"  "DArray/DArray.cpp" "DArray/DArray.h" "imgui/imconfig.h" "imgui/imgui.cpp" "imgui/imgui.h" "imgui/imgui_demo.cpp" "imgui/imgui_draw.cpp" "imgui/imgui_internal.h" "imgui/imgui_tables.cpp" "imgui/imgui_widgets.cpp" "imgui/imstb_rectpack.h" "imgui/imstb_textedit.h" "imgui/imstb_truetype.h"   "imgui/imgui_impl_sdl3.cpp" "imgui/imgui_impl_sdl3.h"    "imgui/imgui_impl_opengl3.cpp" "imgui/imgui_impl_opengl3.h" "imgui/imgui_impl_opengl3_loader.h" "components/voice_bar.cpp" "components/voice_bar.h" "call/call.h" "call/call.cpp" "serialize/serialize.cpp" "types/PearMessage.h" "types/ClientData.h" "serialize/serialize.h" "components/button.h" "components/button.cpp")

add_library(SDL SHARED IMPORTED)
find_package(OpenGL REQUIRED)

set_target_properties(SDL PROPERTIES 
IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/libs/SDL3-3.2.28/lib/x64/SDL3.dll
IMPORTED_IMPLIB ${CMAKE_CURRENT_SOURCE_DIR}/libs/SDL3-3.2.28/lib/x64/SDL3.lib
INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/libs/SDL3-3.2.28/include
)

target_link_libraries(SuperCppProject PRIVATE SDL PRIVATE OpenGL::GL PRIVATE ws2_32)

add_custom_command(TARGET SuperCppProject POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_SOURCE_DIR}/libs/SDL3-3.2.28/lib/x64/SDL3.dll $<TARGET_FILE_DIR:SuperCppProject>)
add_custom_command(TARGET SuperCppProject POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_SOURCE_DIR}/Inter_24pt-Regular.ttf $<TARGET_FILE_DIR:SuperCppProject>)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET SuperCppProject PROPERTY CXX_STANDARD 20)
endif()

# TODO: Добавьте тесты и целевые объекты, если это необходимо.
