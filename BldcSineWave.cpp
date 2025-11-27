#include "BldcSineWave.h"

/**
 * @brief BldcSineWaveクラスのコンストラクタ
 * @param u_h U相のハイサイドピン
 * @param v_h V相のハイサイドピン
 * @param w_h W相のハイサイドピン
 * @param u_l U相のローサイドピン
 * @param v_l V相のローサイドピン
 * @param w_l W相のローサイドピン
 * @param electrical_cycle 電気サイクル数
 * @param advance_timing 進角値（デフォルトは0.0）
 */
BldcSineWave::BldcSineWave(int u_h, int v_h, int w_h, int u_l, int v_l, int w_l,
                           int electrical_cycle, float advance_timing) {
  this->u_h = u_h;
  this->v_h = v_h;
  this->w_h = w_h;
  this->u_l = u_l;
  this->v_l = v_l;
  this->w_l = w_l;

  this->energize[0][0] = this->u_h;
  this->energize[0][1] = this->w_l;
  this->energize[1][0] = this->v_h;
  this->energize[1][1] = this->w_l;
  this->energize[2][0] = this->v_h;
  this->energize[2][1] = this->u_l;
  this->energize[3][0] = this->w_h;
  this->energize[3][1] = this->u_l;
  this->energize[4][0] = this->w_h;
  this->energize[4][1] = this->v_l;
  this->energize[5][0] = this->u_h;
  this->energize[5][1] = this->v_l;

  pinMode(this->u_h, OUTPUT);
  pinMode(this->v_h, OUTPUT);
  pinMode(this->w_h, OUTPUT);
  pinMode(this->u_l, OUTPUT);
  pinMode(this->v_l, OUTPUT);
  pinMode(this->w_l, OUTPUT);

  digitalWrite(this->u_h, LOW);
  digitalWrite(this->v_h, LOW);
  digitalWrite(this->w_h, LOW);
  digitalWrite(this->u_l, LOW);
  digitalWrite(this->v_l, LOW);
  digitalWrite(this->w_l, LOW);

  this->electrical_cycle = electrical_cycle;
  this->advance_timing = advance_timing;
}

/**
 * @brief BLDC120クラスのデストラクタ
 * ピンをLOWに設定して通電を停止します。
 */
BldcSineWave::~BldcSineWave() {
  digitalWrite(u_h, LOW);
  digitalWrite(v_h, LOW);
  digitalWrite(w_h, LOW);
  digitalWrite(u_l, LOW);
  digitalWrite(v_l, LOW);
  digitalWrite(w_l, LOW);
}

/**
 * @brief 角度を計算する関数
 * @param angle 現在の角度
 * @param change_val 変更値（進角など）
 * @return 更新された角度
 */
float BldcSineWave::calcAngle(float angle, float change_val) {
  angle += change_val;
  if (angle >= 360.0)
    angle -= 360.0;
  else if (angle < 0.0)
    angle += 360.0;

  return angle;
}

String BldcSineWave::getPwm() {
  return String(this->pwm_u) + "," + String(this->pwm_v) + "," +
         String(this->pwm_w);
}

/**
 * @brief フェーズを更新する関数
 * @param angle 電気角(ラジアン)
 */
void BldcSineWave::updatePwm(float angle) {
  int phase = 0;
  float angle_ele = fmod(angle * electrical_cycle, 360.0); // 電気角に換算
  float angle_pow =
      calcAngle(angle_ele, advance_timing); // 電気角に進角を加える

  // 各相のPWM値を計算
  angle_pow = calcAngle(angle_pow, -60.0);      // 回転方向にオフセット
  float angle_rad = angle_pow * M_PI / 180.0; // ラジアンに変換
  pwm_u = static_cast<int>(4096.0 * sin(angle_rad));
  pwm_v = static_cast<int>(4096.0 * sin(angle_rad - (2.0 * M_PI / 3.0)));
  pwm_w = static_cast<int>(4096.0 * sin(angle_rad - (4.0 * M_PI / 3.0)));

  if (pwm_u > 4095) {
    pwm_u = 4095;
  } else if (pwm_u < -4095) {
    pwm_u = -4095;
  }

  if (pwm_v > 4095) {
    pwm_v = 4095;
  } else if (pwm_v < -4095) {
    pwm_v = -4095;
  }

  if (pwm_w > 4095) {
    pwm_w = 4095;
  } else if (pwm_w < -4095) {
    pwm_w = -4095;
  }

  // U相のPWM制御
  if (pwm_u >= 0.0) {
    analogWrite(u_l, 0);
    analogWrite(u_h, pwm_u);
  } else {
    analogWrite(u_h, 0);
    analogWrite(u_l, -1 * pwm_u);
  }

  // V相のPWM制御
  if (pwm_v >= 0.0) {
    analogWrite(v_l, 0);
    analogWrite(v_h, pwm_v);
  } else {
    analogWrite(v_h, 0);
    analogWrite(v_l, -1 * pwm_v);
  }

  // W相のPWM制御
  if (pwm_w >= 0.0) {
    analogWrite(w_l, 0);
    analogWrite(w_h, pwm_w);
  } else {
    analogWrite(w_h, 0);
    analogWrite(w_l, -1 * pwm_w);
  }
}