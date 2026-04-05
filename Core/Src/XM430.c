//
// Created by zzj60 on 2026/3/29.
//
#include "header.h"


//定义数据发送流程
void XM430_SendCommand(uint8_t ID,uint16_t Param_length,uint8_t * Param)
{
    //数据包分为4字长度的Header,1字长度的ID,2字长度的Length,1字长度的Inst,长度等于Param_length的命令Param和2字长度的CRC

    //计算Length的长度:将16位的长度Param_Length+3后，拆分位高8位和低8位,在Length段发送
    uint16_t Length = Param_length+3;
    uint8_t Low_Length = Length & 0xFF;
    uint8_t High_Length = Length >> 8;
    //创建数据包:由数据包组成可知,除了自定义的Param行长度外其余部分的字数均固定,总和为10,故数据包总长为10+Param_length
    uint16_t Packet_Length = Param_length + 10;
    uint8_t Packet[Packet_Length];
    //定义数据包各部分组成
    //Header部分为固定格式,前两位为0xFF,第三位为0xFD,第四位为0x00
    Packet[0] = 0xFF;
    Packet[1] = 0xFF;
    Packet[2] = 0xFD;
    Packet[3] = 0x00;
    //ID部分填入输入函数的舵机ID即可
    Packet[4] = ID;
    //Length部分为先发送低8位,再发送高8位
    Packet[5] = Low_Length;
    Packet[6] = High_Length;
    //Inst部分为选择串口读写模式,在这里默认选择只写入
    Packet[7] = Ins_Write;
    //命令输入部分,将表示命令的数据包Param中的参数逐个输入
    for (int i = 0;i < Param_length;i++)
    {
        Packet[i+8] = Param[i];
    }
    //crc计算部分,由于官方计算函数得到的是16位二进制数,故需要将其拆分为高8位和低8位,并加入数据包结尾进行发送
    unsigned short crc = update_crc(0x00,Packet,Packet_Length - 2);
    Packet[Packet_Length - 2] = crc & 0x00FF;
    Packet[Packet_Length - 1] = (crc >> 8) & 0x00FF;
    //HAL_HalfDuplex_EnableTransmitter(&huart2);
    HAL_UART_Transmit_IT(&huart2,Packet,Packet_Length);


    while (!__HAL_UART_GET_FLAG(&huart2,UART_FLAG_TC));

}

//以下为外设控制函数
//数据包的PARAM段需要将指令目标地址拆分为高低8位发送,之后再输入指令数据

//力矩控制函数:发送的数据为固定的2位地址和1位力矩状态
void XM430_SetTorque(uint8_t ID,uint8_t Torque_status)
{
    uint8_t Address_low = (uint8_t)Torque_enable & 0xFF;
    uint8_t Address_high = (uint8_t)Torque_enable >> 8;
    uint8_t Param[3] = {Address_low,Address_high,Torque_status};
    XM430_SendCommand(ID,3,Param);
}
//衍生函数:直接控制力矩输出开启与关闭
void XM430_SetTorque_on(uint8_t ID)
{
    XM430_SetTorque(ID,Servo_Torque_enable);
}

void XM430_SetTorque_off(uint8_t ID)
{
    XM430_SetTorque(ID,Servo_Torque_disable);
}

//LED控制函数:发送的数据为固定的2位地址和1位LED状态
void XM430_SetLED(uint8_t ID,uint8_t LED_status)
{
    uint8_t Address_low = (uint8_t)LED & 0xFF;
    uint8_t Address_high = (uint8_t)LED >> 8;
    uint8_t Param[3] = {Address_low,Address_high,LED_status};
    XM430_SendCommand(ID,3,Param);
}
//衍生函数:直接控制LED点亮与关闭
void XM430_SetLED_on(uint8_t ID)
{
    XM430_SetLED(ID,LED_ON);
}

void XM430_SetLED_off(uint8_t ID)
{
    XM430_SetLED(ID,LED_OFF);
}

//设置工作模式,此处为通用函数,在初始化时需用此函数设置为电流模式或PWM模式
//发送的数据同样为固定的2位地址和1位工作模式
void XM430_SetOperationMode(uint8_t ID,uint8_t Operate_mode)
{
    uint8_t Address_low = (uint8_t)Operating_mode & 0xFF;
    uint8_t Address_high = (uint8_t)Operating_mode >> 8;
    uint8_t Param[3] = {Address_low,Address_high,Operate_mode};
    XM430_SendCommand(ID,3,Param);
}

//设置电流大小参数上限,最高为1193
//发送的数据为固定的2位地址和2位电流大小参数上限
void XM430_SetCurrent_max(uint8_t ID,uint16_t Current_max)
{
    if (Current_max <= 1193)
    {
        uint8_t Address_low = (uint8_t)Current_limit & 0xFF;
        uint8_t Address_high = (uint8_t)Current_limit >> 8;
        uint8_t Current_max_low = (uint8_t)Current_max & 0xFF;
        uint8_t Current_max_high = (uint8_t)Current_max >> 8;
        uint8_t Param[4] = {Address_low,Address_high,Current_max_low,Current_max_high};
        XM430_SendCommand(ID,4,Param);
    }
}

//PWM模式下发送目标PWM大小,使舵机开始转动
//发送的数据为固定的2位地址和2位电流大小参数
//目标电流为负时夹爪张开,为正时夹爪收紧,不得超出-885到+885
void XM430_SetPWM(uint8_t ID,int PWM)
{
    uint8_t Address_low = (uint8_t)Goal_PWM & 0xFF;
    uint8_t Address_high = (uint8_t)Goal_PWM >> 8;
    uint8_t Current_low,Current_high;
    if (PWM >= 0)
    {
        Current_low = (uint8_t)PWM & 0xFF;
        Current_high = (uint8_t)PWM >> 8;
    }
    else
    {
        PWM = 0 - PWM;
        uint16_t temp = (0xFFFF - PWM) + 0x0001;
        Current_low = (uint8_t)(temp & 0xFF);
        Current_high = (uint8_t)(temp >> 8);
    }
    uint8_t Param[4] = {Address_low,Address_high,Current_low,Current_high};
    XM430_SendCommand(ID,4,Param);
}


//电流模式下发送目标电流大小,使舵机开始转动
//发送的数据为固定的2位地址和2位电流大小参数
//目标电流为负时夹爪张开,为正时夹爪收紧,输出的参数不得超过设定的电流大小参数上限,否则不会发送
void XM430_SetCurrent(uint8_t ID,int Current)
{
    uint8_t Address_low = (uint8_t)Goal_current & 0xFF;
    uint8_t Address_high = (uint8_t)Goal_current >> 8;
    uint8_t Current_low,Current_high;
    if (Current >= 0)
    {
        Current_low = (uint8_t)Current & 0xFF;
        Current_high = (uint8_t)Current >> 8;
    }
    else
    {
        Current = 0 - Current;
        uint16_t temp = (0xFFFF - Current) + 0x0001;
        Current_low = (uint8_t)(temp & 0xFF);
        Current_high = (uint8_t)(temp >> 8);
    }
    uint8_t Param[4] = {Address_low,Address_high,Current_low,Current_high};
    XM430_SendCommand(ID,4,Param);
}

//舵机初始化函数
void XM430_Init_Current(uint8_t ID)                      //电流模式初始化
{
    //XM430_SetTorque_off(ID);                             //首先关闭力矩输出使得工作模式可以修改
    XM430_SetOperationMode(ID,0x00);         //将工作模式设置为电流模式(0x00)或PWM模式(0x10),目前设置为电流模式
    XM430_SetTorque_on(ID);                              //打开力矩输出
    XM430_SetLED_on(ID);                                 //打开LED
}

void XM430_Init_PWM(uint8_t ID)                          //PWM模式初始化
{
    //XM430_SetTorque_off(ID);                             //首先关闭力矩输出使得工作模式可以修改
    XM430_SetOperationMode(ID,0x10);         //将工作模式设置为电流模式(0x00)或PWM模式(0x10),目前设置为PWM模式
    XM430_SetTorque_on(ID);                              //打开力矩输出
    XM430_SetLED_off(ID);                                //关闭LED
}

//同时控制舵机旋转和led闪烁
void XM430_Set_Current_LED(uint8_t ID,int Current,uint8_t LED_Status)
{
    uint8_t Address_low = (uint8_t)Goal_current & 0xFF;
    uint8_t Address_high = (uint8_t)Goal_current >> 8;
    uint8_t Current_low,Current_high;
    if (Current >= 0)
    {
        Current_low = (uint8_t)Current & 0xFF;
        Current_high = (uint8_t)Current >> 8;
    }
    else
    {
        Current = 0 - Current;
        uint16_t temp = (0xFFFF - Current) + 0x0001;
        Current_low = (uint8_t)(temp & 0xFF);
        Current_high = (uint8_t)(temp >> 8);
    }

    uint8_t LED_low = (uint8_t)LED & 0xFF;
    uint8_t LED_high = (uint8_t)LED >> 8;
    //uint8_t Param[3] = {Address_low,Address_high,LED_Status};
    //XM430_SendCommand(ID,3,Param);

    uint8_t Param[7] = {Address_low,Address_high,Current_low,Current_high,LED_low,LED_high,LED_Status};
    XM430_SendCommand(ID,7,Param);
}


//当前问题总结:
//1.main函数中，一次只能发送一段信息.若要同时控制多个外设(LED,舵机旋转),可能需要同时在一个数据包中写入多条指令
//2.PWM控制(已解决)
//3.红色夹爪电机和黄黑色夹爪电机,其张开和合拢的状态反了(已解决)
//4.看算法组目前的需求
