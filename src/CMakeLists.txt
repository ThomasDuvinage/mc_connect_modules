set(controller_SRC
  MCConnectModules.cpp
)

set(controller_HDR
  MCConnectModules.h
)

add_controller(${PROJECT_NAME} ${controller_SRC} ${controller_HDR})
set_target_properties(${PROJECT_NAME} PROPERTIES COMPILE_FLAGS "-DMCConnectModules_EXPORTS")

