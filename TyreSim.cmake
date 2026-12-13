set(TYRESIM_NAME TyreSim)

file(GLOB_RECURSE TYRESIM_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_LIST_DIR}/src/*.cpp)
file(GLOB_RECURSE TYRESIM_INCS CONFIGURE_DEPENDS ${CMAKE_CURRENT_LIST_DIR}/src/*.h)
set(TYRESIM_PLIST  ${CMAKE_CURRENT_LIST_DIR}/src/Info.plist)
file(GLOB TYRESIM_INC_TD  ${NATID_SDK_INC}/td/*.h)
file(GLOB TYRESIM_INC_GUI ${NATID_SDK_INC}/gui/*.h)

# add executable
add_executable(${TYRESIM_NAME} ${TYRESIM_INCS} ${TYRESIM_SOURCES} ${TYRESIM_INC_TD}  ${TYRESIM_INC_GUI})
source_group("inc"            FILES ${TYRESIM_INCS})
source_group("src"            FILES ${TYRESIM_SOURCES})
source_group("inc\\td"        FILES ${TYRESIM_INC_TD})
source_group("inc\\gui"        FILES ${TYRESIM_INC_GUI})

target_link_libraries(${TYRESIM_NAME} debug ${MU_LIB_DEBUG} debug ${NATGUI_LIB_DEBUG} optimized ${MU_LIB_RELEASE}  optimized ${NATGUI_LIB_RELEASE})

setTargetPropertiesForGUIApp(${TYRESIM_NAME} ${TYRESIM_PLIST})

setIDEPropertiesForGUIExecutable(${TYRESIM_NAME} ${CMAKE_CURRENT_LIST_DIR})

setPlatformDLLPath(${TYRESIM_NAME})
