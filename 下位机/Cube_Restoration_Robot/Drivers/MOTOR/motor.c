#include "motor.h"

int Angle_0, Angle, Angle_Target, j;

/**
 * @brief    位置模式
 * @param    addr：电机地址
 * @param    dir ：方向        ，0为CW，其余值为CCW
 * @param    vel ：速度(RPM)   ，范围0 - 5000RPM
 * @param    acc ：加速度      ，范围0 - 255，注意：0是直接启动
 * @param    clk ：脉冲数      ，范围0- (2^32 - 1)个
 * @param    raF ：相位/绝对标志，false为相对运动，true为绝对值运动
 * @param    snF ：多机同步标志 ，false为不启用，true为启用
 * @retval   地址 + 功能码 + 命令状态 + 校验字节
 */
void Emm_V5_Pos_Control(uint8_t addr, uint8_t dir, uint16_t vel, uint8_t acc, uint32_t clk, bool raF, bool snF)
{

  uint8_t cmd[16] = {0};             // 旋转控制命令数组
  uint8_t s[3] = {addr, 0x36, 0x6B}; // 反馈位置命令数组
  uint8_t r[8];                      // 反馈位置接收数组

  Angle_0 = 0;                                     // 定义初始角度
  Angle = 0;                                       // 定义当前角度
  Angle_Target = 0;                                // 定义目标角度
  HAL_UART_Transmit(&huart2, s, 3, HAL_MAX_DELAY); // 发送反馈位置命令
  memset(r, 0, sizeof(r));                         // 清空接收数组
  HAL_UART_Receive(&huart2, r, 8, HAL_MAX_DELAY);  // 接收反馈位置数据

  // 反馈位置数据为八个字节，第5-8个字节为位置数据，但第一次接收时，位置数据为第3-6个字节，这是电机驱动板的bug
  // 反馈位置数据的第4个字节表示角度的正负，如果为1，则角度为负，需要取反。第一次接收时为第3个字节
  if (j == 0) // 判断是否为第一次接收
  {
    Angle_0 = (r[6] | r[5] << 8 | r[4] << 16 | r[3] << 24) / 182; // 获取位置数据，除以182，将反馈数据单位转换为角度，下同
    j++;
    if (r[2]) // 判断角度的正负
    {
      Angle_0 = -Angle_0;
    }
  }
  else
  {
    Angle_0 = (r[7] | r[6] << 8 | r[5] << 16 | r[4] << 24) / 182; // 除以182，将反馈数据单位转换为角度
    if (r[3])  // 判断角度的正负
    {
      Angle_0 = -Angle_0;
    }
  }
  // 装载命令
  cmd[0] = addr;                 // 地址
  cmd[1] = 0xFD;                 // 功能码
  cmd[2] = dir;                  // 方向
  cmd[3] = (uint8_t)(vel >> 8);  // 速度(RPM)高8位字节
  cmd[4] = (uint8_t)(vel >> 0);  // 速度(RPM)低8位字节
  cmd[5] = acc;                  // 加速度，注意：0是直接启动
  cmd[6] = (uint8_t)(clk >> 24); // 脉冲数(bit24 - bit31)
  cmd[7] = (uint8_t)(clk >> 16); // 脉冲数(bit16 - bit23)
  cmd[8] = (uint8_t)(clk >> 8);  // 脉冲数(bit8  - bit15)
  cmd[9] = (uint8_t)(clk >> 0);  // 脉冲数(bit0  - bit7 )
  cmd[10] = raF;                 // 相位/绝对标志，false为相对运动，true为绝对值运动
  cmd[11] = snF;                 // 多机同步运动标志，false为不启用，true为启用
  cmd[12] = 0x6B;                // 校验字节

  // 发送旋转控制命令
  HAL_UART_Transmit(&huart2, cmd, 13, HAL_MAX_DELAY);
  HAL_Delay(1); // 延时1ms

  // 不断获取位置数据，判断是否到达目标位置，如果未到达，则继续获取位置数据,直到到达目标位置
  do
  {

    HAL_UART_Transmit(&huart2, s, 3, HAL_MAX_DELAY);            // 发送反馈位置命令
    memset(r, 0, sizeof(r));                                    // 清空接收数组
    HAL_UART_Receive(&huart2, r, 8, HAL_MAX_DELAY);             // 接收反馈位置数据
    Angle = (r[7] | r[6] << 8 | r[5] << 16 | r[4] << 24) / 182; // 获取当前角度

    switch (clk) // 判断脉冲数，确定目标角度
    {
    case 1600: // 如果脉冲数为1600，则目标角度为初始角度加上180度，也就正转半圈
      Angle_Target = Angle_0 + 180;
      break;
    case 800:      // 如果脉冲数为800，则目标角度为初始角度加上或减去90度，也就正转或反转1/4圈
      switch (dir) // 判断方向
      {
      case 0: // 如果方向为0，则目标角度为初始角度加上90度
        Angle_Target = Angle_0 + 90;
        break;
      case 1: // 如果方向为1，则目标角度为初始角度减去90度
        Angle_Target = Angle_0 - 90;
        break;
      }
      break;
    }
  } while (Angle > Angle_Target + 3 || Angle < Angle_Target - 3); // 判断当前角度是否到达目标角度，如果未到达，则继续获取位置数据,直到到达目标位置，冗余量为±3°

  HAL_Delay(10); // 延时10ms
}
