#pragma once

#include <mc_control/mc_controller.h>
#include <mc_tasks/PostureTask.h>


#include "api.h"

struct MCConnectModules_DLLAPI MCConnectModules : public mc_control::MCController
{
  MCConnectModules(mc_rbdyn::RobotModulePtr rm, double dt, const mc_rtc::Configuration & config);

  bool run() override;

  /**
   * @brief 
   * 
   * @param reset_data 
   */
  void reset(const mc_control::ControllerResetData & reset_data) override;

  private:
    std::shared_ptr<mc_tasks::PostureTask> posture_task_;
};