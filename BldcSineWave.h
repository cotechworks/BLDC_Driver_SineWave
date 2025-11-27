#pragma once

#include <Arduino.h>
#include <math.h>

class BldcSineWave {
private:
  int energize[6][2];
  int electrical_cycle;
  int u_h, v_h, w_h, u_l, v_l, w_l;
  int pwm_u, pwm_v, pwm_w;
  float advance_timing;

public:
  BldcSineWave(int u_h, int v_h, int w_h, int u_l, int v_l, int w_l,
               int electrical_cycle, float advance_timing = 0.0);
  ~BldcSineWave();
  float calcAngle(float angle, float change_val);
  void updatePwm(float angle);
  String getPwm();
};