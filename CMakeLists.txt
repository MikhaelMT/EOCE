# CMakeList.txt: проект CMake для EOCE; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
cmake_minimum_required (VERSION 3.12)

# Включение горячей перезагрузки для компиляторов MSVC, если поддерживается.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("EOCE")

#Включает русский текст, но выдает предупреждение
add_compile_options("$<$<C_COMPILER_ID:MSVC>:/utf-8>")
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")

#Объявление компонентов
add_subdirectory(3rdparty/Serialization)
add_subdirectory(3rdparty/SQLiteCpp)

#Подключение библиотеки Eigen------------------------------
set (EIGEN3_INCLUDE_DIR ${CMAKE_SOURCE_DIR}/3rdparty/eigen)
set (EIGEN3_DIR ${CMAKE_SOURCE_DIR}/3rdparty/eigen/cmake)

list(APPEND CMAKE_MODULE_PATH 
${CMAKE_SOURCE_DIR}/3rdparty/eigen/cmake)
#----------------------------------------------------------

find_package(Eigen3)

include_directories(${CMAKE_SOURCE_DIR}/3rdparty/glm)
include_directories(${CMAKE_SOURCE_DIR}/3rdparty/Serialization)

#Подключение библиотеки wxWidgets
set (WXWIN ${CMAKE_SOURCE_DIR}/include/wxWidgets/lib/vc14x_x64_dll)
set (wxWidgets_ROOT_DIR ${CMAKE_SOURCE_DIR}/include/wxWidgets)
set (wxWidgets_LIB_DIR ${CMAKE_SOURCE_DIR}/include/wxWidgets/lib/vc14x_x64_dll)

find_package(wxWidgets REQUIRED COMPONENTS gl net core base xml xrc)
include(${wxWidgets_USE_FILE})
#------------------------------------------------------------------------------

#Подключение библиотеки tinygltf
set(TINYGLTF_HEADER_ONLY ON CACHE INTERNAL "" FORCE)
set(TINYGLTF_INSTALL OFF CACHE INTERNAL "" FORCE)
add_subdirectory(${CMAKE_SOURCE_DIR}/3rdparty/tinygltf)
#------------------------------------------------------------------------------

#Объявление xrc файлов
set(RESOURCES
    "${PROJECT_SOURCE_DIR}/gui/xrc/EOCE_gui.xrc"
)
# Generate this file somewhere under the build directory.
set(RESOURCES_CPP ${PROJECT_SOURCE_DIR}/gui/xrc/resource.cpp)
 
# Not needed with the installed version, just use "wxrc".
set(wxrc ${PROJECT_SOURCE_DIR}/include/wxWidgets/lib/vc14x_x64_dll/wxrc.exe)
 
add_custom_command(
    OUTPUT ${RESOURCES_CPP}
    COMMAND ${wxrc} -c -o ${RESOURCES_CPP} ${RESOURCES}
    DEPENDS ${RESOURCES}
    COMMENT "Compiling XRC resources"
)
 
file(GLOB HEADER_FILES 
"${PROJECT_SOURCE_DIR}/include/Calculations/*.h"
"${PROJECT_SOURCE_DIR}/include/Core/*.h"
"${PROJECT_SOURCE_DIR}/include/IOData/*.h"
"${PROJECT_SOURCE_DIR}/include/UAV/*.h"
"${PROJECT_SOURCE_DIR}/include/WeaponSystem/*.h"
"${PROJECT_SOURCE_DIR}/include/Database/*.h"
)

file(GLOB HEADER_FILES_3RDPARTY 
"${PROJECT_SOURCE_DIR}/3rdparty/nanoflann/include/*.h"
)

file(GLOB HEADERS_GUI_FILES 
"${PROJECT_SOURCE_DIR}/gui/include/*.h"
)

set (HEADERS_DIR 
"${PROJECT_SOURCE_DIR}/include/Core"
"${PROJECT_SOURCE_DIR}/include/Database"
"${PROJECT_SOURCE_DIR}/include/WeaponSystem"
"${PROJECT_SOURCE_DIR}/include/UAV"
"${PROJECT_SOURCE_DIR}/include/IOData"
"${PROJECT_SOURCE_DIR}/include/Calculations"
)

set (HEADERS_DIR_3RDPARTY 
"${PROJECT_SOURCE_DIR}/3rdparty/nanoflann/include"
"${PROJECT_SOURCE_DIR}/3rdparty/tinygltf"
)

set (HEADERS_GUI_DIR 
"${PROJECT_SOURCE_DIR}/gui/include"
)

set (HEADERS_ONLY_DIR 
"${PROJECT_SOURCE_DIR}/3rdparty/spdlog/include"
)

file(GLOB SOURCES
    "${PROJECT_SOURCE_DIR}/src/Core/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/Database/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/WeaponSystem/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/UAV/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/IOData/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/Calculations/*.cpp"
)

file(GLOB SOURCES_GUI_FILES
    "${PROJECT_SOURCE_DIR}/gui/src/*.cpp"
)



# Добавьте источник в исполняемый файл этого проекта.
add_executable ("EOCE" WIN32 
${PROJECT_SOURCE_DIR}/main.cpp
${SOURCES} 
${SOURCES_GUI_FILES} 
${HEADER_FILES}
${HEADER_FILES_3RDPARTY}
${HEADERS_GUI_FILES}
 "src/IOData/BallisticsParse.cpp" "include/IOData/BallisticsParse.h")

file(COPY ${PROJECT_SOURCE_DIR}/gui/xrc/ DESTINATION ${CMAKE_BINARY_DIR}/gui/xrc)

target_include_directories("EOCE" PUBLIC 
${HEADERS_DIR}
${HEADERS_DIR_3RDPARTY}
${HEADERS_GUI_DIR}
${HEADERS_ONLY_DIR}
)

target_link_libraries(
	"EOCE" 
	SQLiteCpp
	cereal
	Eigen3::Eigen
	OpenMP::OpenMP_CXX
    ${wxWidgets_LIBRARIES}
	)
    
target_include_directories("EOCE" PRIVATE ${wxWidgets_INCLUDE_DIRS})

target_sources("EOCE" PRIVATE ${RESOURCES_CPP})

find_package(OpenMP REQUIRED)

set(EOCE_INSTALL_BIN_DIR ${PROJECT_SOURCE_DIR}/bin)
set(EOCE_INSTALL_LIB_DIR ${PROJECT_SOURCE_DIR}/lib)

SET(CMAKE_INSTALL_PREFIX "${CMAKE_SOURCE_DIR}/install")
install(FILES ${RESOURCES} DESTINATION bin/gui/xrc)
install(FILES ${RESOURCES_CPP} DESTINATION bin/gui/xrc)
install(DIRECTORY "${CMAKE_SOURCE_DIR}/include/wxWidgets" DESTINATION bin/dll)
install(TARGETS EOCE DESTINATION bin)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET EOCE PROPERTY CXX_STANDARD 20)
endif()

add_subdirectory(tests)
# TODO: Добавьте тесты и целевые объекты, если это необходимо.
