#include "MCConnectModules.h"

#include <mc_rbdyn/RobotLoader.h>

MCConnectModules::MCConnectModules(mc_rbdyn::RobotModulePtr rm, double dt, const mc_rtc::Configuration & config)
: mc_control::MCController(rm, dt)
{
  solver().addConstraintSet(contactConstraint);
  solver().addConstraintSet(kinematicsConstraint);
  // Remove PostureTask linked to MainRobot
  solver().setContacts({{}});

  mc_rtc::log::success("MCConnectModules init done ");
}

bool MCConnectModules::run()
{
  return mc_control::MCController::run();
}

void MCConnectModules::reset(const mc_control::ControllerResetData & reset_data)
{
  mc_control::MCController::reset(reset_data);

  auto robot_module = robot().module();
  auto connect_rm = mc_rbdyn::RobotLoader::get_robot_module("object/box");

  mc_rtc::log::info("Connecting robot module to robot {}", robot().name());
  // Connect two robot modules
  auto connect = robot_module.connect(*connect_rm, "wrist_3_link", "box", "",
                            mc_rbdyn::RobotModule::ConnectionParameters{}.X_other_connection(sva::RotZ(mc_rtc::constants::PI)));
  connect.name = robot().name() + "_connect";
  mc_rtc::log::info("Robot module connected to robot {}", robot().name());

  mc_rtc::log::info("Loading robot {}", robot().name());
  loadRobot(connect, connect.name);
  mc_rtc::log::info("Loaded robot {}", robot().name() + "_connect");
  mc_rtc::log::info("robot new name: {}", connect.name);

  // Here MainRobot is not deleted (cause segfault: known issue)
  // Note that zero constraints are attached to the new loaded robot, you need to manually define and add them to the solver. 

  gui()->removeElement({"Robots"}, robot().name());

  posture_task_ = std::make_shared<mc_tasks::PostureTask>(solver(), robots().robotIndex(connect.name));
  solver().addTask(posture_task_);  

  // robot_module.disconnect(...) method can be called to detach 
}

CONTROLLER_CONSTRUCTOR("MCConnectModules", MCConnectModules)
