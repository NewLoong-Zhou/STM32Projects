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
        // 注释部分功能为OLED直接读取解码后的红外信号，解码后的数据共14个字节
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
        //前五个字节为固定的设备ID码，用于避免遥控器的红外信号误被不相干设备接收
        //由于本项目只有一个STM32芯片和一个空调遥控器，故不考虑多设备接收同一红外信号并过滤的情形，从第六个解码数据开始分析
        //经解码，ir_data[5]字节用于控制空调的开机（非强力模式0x24，强力模式0x64），关机（0x20）
        if (ir_data[5] == 0x20) { //按到了关机键，直接清屏
          OLED_Clear();
        }
        else { //开机
          //ir_data[6]字节用于控制空调的功能模式，0x08自动，0x03制冷，0x02除湿，0x07送风，0x01制热
          switch (ir_data[6])
          {
          case 0x08:
            OLED_ShowString(1, 1, "Mode: AT");//自动
            switch (ir_data[7])//ir_data[7]用于控制每个模式的档位，自动模式有5个档位（-2，-1，0，1，2）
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
            OLED_ShowNum(3, 5, 31 - ir_data[7], 2);//制冷模式下，ir_data[7]取值为0x00到0x0F，对应16到31摄氏度
            break;
          case 0x02:
            OLED_ShowString(1, 1, "Mode: DH");//除湿
            OLED_ShowString(3, 1, "      ");//除湿没有档位之分
            break;
          case 0x07:
            OLED_ShowString(1, 1, "Mode: WD");//送风
            OLED_ShowString(3, 1, "      ");//送风没有档位之分
            break;
          case 0x01:
            OLED_ShowString(1, 1, "Mode: HT");//制热
            OLED_ShowString(3, 1, "LVL:  ");
            OLED_ShowNum(3, 5, 31 - ir_data[7], 2);//制冷模式下，ir_data[7]取值为0x00到0x0F，对应16到31摄氏度
            break;
          default:
            OLED_ShowString(1,1,"ERROR!");
            valid_mode = 0;//该标志位用于检测有没有接收到无法识别的模式，有则报错
            break;
          }
          if (valid_mode) { //如果正确检测到了当前模式，则继续以下流程
            //ir_data[8]用于检测强力模式，风速，是否摆风，是否睡眠等
            //强力模式判定，如果ir_data[5]为0x64，且ir_data[8]的位6置1，则说明开启了强力模式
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
          //ir_data[9]到ir_data[12]固定为0x00，推测为保留位
          //ir_data[13]为前面所有数据的校验和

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

