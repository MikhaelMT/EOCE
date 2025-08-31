# CMakeList.txt: проект CMake дл€ EOCE; включите исходный код и определени€,
# укажите здесь логику дл€ конкретного проекта.
cmake_minimum_required (VERSION 3.12)

# ¬ключение гор€чей перезагрузки дл€ компил€торов MSVC, если поддерживаетс€.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

#project(EOCE_tests)

set(gtest_force_shared_crt on)

add_subdirectory(lib/googletest)

enable_testing()

include_directories(lib/googletest/googletest/include)

include_directories(${CMAKE_SOURCE_DIR}/3rdparty/glm)
include_directories(${CMAKE_SOURCE_DIR}/3rdparty/Serialization)

set(SOURCE_FILES "main_test.cpp" "src/core_tests.cpp" "src/TestsShootingModel.cpp" "src/TestsUtilities.cpp" "src/TestsRWS.cpp" 
"src/SplittingIntoIntervals.cpp" "src/SplittingIntoIntervals.h" "src/TestsAmmo.cpp" "src/TestsExternalBallistics.cpp" "src/TestsFCS.cpp" "src/transformTests.cpp"  "src/TestsScenario.cpp" ${SOURCES} ${HEADER_FILES})

set (HEADERS_DIR_3RDPARTY 
"${CMAKE_SOURCE_DIR}/3rdparty/nanoflann/include"
"${CMAKE_SOURCE_DIR}/3rdparty/tinygltf"
)

file(GLOB HEADER_FILES_3RDPARTY 
"${CMAKE_SOURCE_DIR}/3rdparty/nanoflann/include/*.h"
)

add_executable(EOCE_tests 
${SOURCE_FILES}
${HEADER_FILES_3RDPARTY}
)

target_include_directories(EOCE_tests PUBLIC 
${HEADERS_DIR}
${HEADERS_DIR_3RDPARTY}
${HEADERS_ONLY_DIR}
)

target_link_libraries(EOCE_tests 
SQLiteCpp
cereal
Eigen3::Eigen
OpenMP::OpenMP_CXX
gtest_main
gmock_main)



#install(TARGETS EOCE_tests DESTINATION bin)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET EOCE_tests PROPERTY CXX_STANDARD 20)
endif()
