#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "IR.h"

extern volatile uint8_t ir_state;
extern volatile uint8_t ir_data[14];
extern volatile uint32_t ir_last_time;
extern volatile uint32_t EXTI_Num;
extern volatile uint32_t Num;
volatile uint8_t valid_mode = 1;
int main(void)
{

  OLED_Init();
  IR_Init();

  while (1)
  {
    if (ir_state == 1)
    {
        OLED_Clear();
        // uint8_t k;
        // uint8_t i;
        // for (k = 1; k <= 4; k++) {
        //   for (i = 0; i < 5; i++)
        //   {
        //     if ((k-1)*5+i >= 14)
        //     break;
        //     OLED_ShowHexNum(k, i*3+1, ir_data[(k-1)*5+i],2);
        //   }
        // }

        if (ir_data[5] == 0x20) { //按到了关机键，直接清屏
          OLED_Clear();
        }
        else { //开机
          switch (ir_data[6])
          {
          case 0x08:
            OLED_ShowString(1, 1, "Mode: AT");//自动
            switch (ir_data[7])
            {
              case 0xA7:
                OLED_ShowString(3, 1, "LVL:-2");
                break;
              case 0x27:
                OLED_ShowString(3, 1, "LVL:-1");
                break;
              case 0x07:
                OLED_ShowString(3, 1, "LVL: 0");
                break;
              case 0x17:
                OLED_ShowString(3, 1, "LVL: 1");
                break;
              case 0x97:
                OLED_ShowString(3, 1, "LVL: 2");
                break;
            }
            break;
          case 0x03:
            OLED_ShowString(1, 1, "Mode: RF");//制冷
            OLED_ShowString(3, 1, "LVL:  ");
            OLED_ShowNum(3, 5, 31 - ir_data[7], 2);
            break;
          case 0x02:
            OLED_ShowString(1, 1, "Mode: DH");//除湿
            OLED_ShowString(3, 1, "      ");
            break;
          case 0x07:
            OLED_ShowString(1, 1, "Mode: WD");//送风
            OLED_ShowString(3, 1, "      ");
            break;
          case 0x01:
            OLED_ShowString(1, 1, "Mode: HT");//制热
            OLED_ShowString(3, 1, "LVL:  ");
            OLED_ShowNum(3, 5, 31 - ir_data[7], 2);
            break;
          default:
            OLED_ShowString(1,1,"ERROR!");
            valid_mode = 0;
            break;
          }
          if (valid_mode) { //如果正确检测到了当前模式，则继续以下流程
            //强力模式判定
            if (ir_data[5] == 0x64 && (ir_data[8] & 0x40) == 0x40) {
              OLED_ShowString(1, 10, "STRONG");
            }
            else {
              OLED_ShowString(1, 10, "      ");
            }
            //摆风模式判定
            if ((ir_data[8] & 0x38) == 0x38) //如果ir_data[8]的3，4，5位都为1，则在摆风模式
            {
              OLED_ShowString(2, 1, "SW:ON ");
            }
            else {
              OLED_ShowString(2, 1, "SW:OFF");
            }
            //风速确定
            if ((ir_data[8] & 0x07) == 0) {
              OLED_ShowString(2, 8, "SPD:AT ");//自动风
            }
            else if ((ir_data[8] & 0x07) == 0x02) {//一级风速
              OLED_ShowString(2, 8, "SPD:1  ");
            }
            else if ((ir_data[8] & 0x07) == 0x03) {//二级风速
              OLED_ShowString(2, 8, "SPD:2  ");
            }
            else if ((ir_data[8] & 0x07) == 0x05) {//三级风速
              OLED_ShowString(2, 8, "SPD:3  ");
            }
            else {
              OLED_ShowString(2, 8, "SPD:SLP"); //睡眠模式
            }

          }

        }
        ir_state = 0;
    }
    //如果STM32许久没检测到跳变（认为信号接收已结束一段时间），并且EXTI_Num迟迟不被清零（不足228次的情况）或者清零后
    //又多收到几次跳变（大于228的情况），说明这次信号跳变次数有误，信号自然也是无效信号
    if ((Num*10 - ir_last_time) > 20000 && EXTI_Num != 0)
    {
      OLED_Clear();
      OLED_ShowString(2, 1, "ERROR!");
      EXTI_Num = 0;
    }
    OLED_ShowNum(4, 1, EXTI_Num, 3);
  }
}

