#include "MyRTC.h"
#include <time.h>

uint16_t MyRTC_Time[] = {2023, 1, 1, 23, 59, 55};
void MyRTC_Init(void)
{
    //打开电源控制器，备用寄存器时钟，选择低速外部时钟作为RTC时钟源，使能对备用区和RTC的访问
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_BKP, ENABLE);

    PWR_BackupAccessCmd(ENABLE);
    
    if (BKP_ReadBackupRegister(BKP_DR1) != INITILIZED) //如果是第一回初始化
    {
        RCC_LSEConfig(RCC_LSE_ON);							//开启LSE时钟
		while (RCC_GetFlagStatus(RCC_FLAG_LSERDY) != SET);
        RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);
        RCC_RTCCLKCmd(ENABLE);

        RTC_WaitForSynchro();       //等待同步
        RTC_WaitForLastTask();      

        RTC_SetPrescaler(32768 - 1);
        RTC_WaitForLastTask();//对每个RTC寄存器写入操作后都要用这个

        MyRTC_SetTime();

        BKP_WriteBackupRegister(BKP_DR1, INITILIZED);//写入其中一个备份数据寄存器，起到已初始化的标志位的作用
    }
    else
    {
        RTC_WaitForSynchro();       //等待同步
        RTC_WaitForLastTask();      
    }
}

void MyRTC_SetTime(void)
{
    time_t time_cnt;
    struct tm time_date;
    time_date.tm_year = MyRTC_Time[0] - 1900;
    time_date.tm_mon = MyRTC_Time[1] - 1;
    time_date.tm_mday = MyRTC_Time[2];
    time_date.tm_hour = MyRTC_Time[3];
    time_date.tm_min = MyRTC_Time[4];
    time_date.tm_sec = MyRTC_Time[5];

    time_cnt = mktime(&time_date) - 8*60*60;

    RTC_SetCounter(time_cnt);
    RTC_WaitForLastTask();
}

void MyRTC_ReadTime(void)
{
    time_t time_cnt;
    struct tm time_date;
    time_cnt = RTC_GetCounter() + 8 * 60 * 60;
    time_date = *localtime(&time_cnt);

    MyRTC_Time[0] = time_date.tm_year + 1900;
    MyRTC_Time[1] = time_date.tm_mon + 1;
    MyRTC_Time[2] = time_date.tm_mday;
    MyRTC_Time[3] = time_date.tm_hour;
    MyRTC_Time[4] = time_date.tm_min;
    MyRTC_Time[5] = time_date.tm_sec;

}
