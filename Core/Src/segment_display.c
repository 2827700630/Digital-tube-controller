#include "segment_display.h"
#include <stdio.h> //拆分数字需要用

// 数码管显示数字的段组合
const uint8_t seg_code[NUM_DIGITS][7] = {
    {1, 1, 1, 1, 1, 1, 0}, // 数字0
    {0, 1, 1, 0, 0, 0, 0}, // 数字1
    {1, 1, 0, 1, 1, 0, 1}, // 数字2
    {1, 1, 1, 1, 0, 0, 1}, // 数字3
    {0, 1, 1, 0, 0, 1, 1}, // 数字4
    {1, 0, 1, 1, 0, 1, 1}, // 数字5
    {1, 0, 1, 1, 1, 1, 1}, // 数字6
    {1, 1, 1, 0, 0, 0, 0}, // 数字7
    {1, 1, 1, 1, 1, 1, 1}, // 数字8
    {1, 1, 1, 1, 0, 1, 1}, // 数字9
    {0, 0, 0, 0, 0, 0, 0}  // 空白
};

/*共阳极数码管显示
digit：要显示的数字
segment_type：数码管类型。输入0共阳极，输入1共阴极*/
void display_digit(uint8_t digit, uint8_t segment_type)
{
        if (segment_type == 0)
        {
                // 根据数字设置各个段的亮灭状态，此为共阳极
                HAL_GPIO_WritePin(A_GPIO_Port, A_Pin, seg_code[digit][0] ? GPIO_PIN_RESET : GPIO_PIN_SET);
                HAL_GPIO_WritePin(B_GPIO_Port, B_Pin, seg_code[digit][1] ? GPIO_PIN_RESET : GPIO_PIN_SET);
                HAL_GPIO_WritePin(C_GPIO_Port, C_Pin, seg_code[digit][2] ? GPIO_PIN_RESET : GPIO_PIN_SET);
                HAL_GPIO_WritePin(D_GPIO_Port, D_Pin, seg_code[digit][3] ? GPIO_PIN_RESET : GPIO_PIN_SET);
                HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, seg_code[digit][4] ? GPIO_PIN_RESET : GPIO_PIN_SET);
                HAL_GPIO_WritePin(F_GPIO_Port, F_Pin, seg_code[digit][5] ? GPIO_PIN_RESET : GPIO_PIN_SET);
                HAL_GPIO_WritePin(G_GPIO_Port, G_Pin, seg_code[digit][6] ? GPIO_PIN_RESET : GPIO_PIN_SET);
        }
        else
        {
                // 根据数字设置各个段的亮灭状态，共阴极逻辑与共阳极相反，此为共阴极
                HAL_GPIO_WritePin(A_GPIO_Port, A_Pin, seg_code[digit][0] ? GPIO_PIN_SET : GPIO_PIN_RESET);
                HAL_GPIO_WritePin(B_GPIO_Port, B_Pin, seg_code[digit][1] ? GPIO_PIN_SET : GPIO_PIN_RESET);
                HAL_GPIO_WritePin(C_GPIO_Port, C_Pin, seg_code[digit][2] ? GPIO_PIN_SET : GPIO_PIN_RESET);
                HAL_GPIO_WritePin(D_GPIO_Port, D_Pin, seg_code[digit][3] ? GPIO_PIN_SET : GPIO_PIN_RESET);
                HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, seg_code[digit][4] ? GPIO_PIN_SET : GPIO_PIN_RESET);
                HAL_GPIO_WritePin(F_GPIO_Port, F_Pin, seg_code[digit][5] ? GPIO_PIN_SET : GPIO_PIN_RESET);
                HAL_GPIO_WritePin(G_GPIO_Port, G_Pin, seg_code[digit][6] ? GPIO_PIN_SET : GPIO_PIN_RESET);
        }
}

/* 控制小数点的显示状态
state：显示小数点。0不显示，1显示
segment_type：数码管类型。输入0共阳极，输入1共阴极*/
void set_dp(uint8_t state, uint8_t segment_type)
{
        if (segment_type == 0) // 共阳极数码管
        {
                HAL_GPIO_WritePin(DP_GPIO_Port, DP_Pin, state ? GPIO_PIN_RESET : GPIO_PIN_SET);
        }
        else // 共阴极数码管
        {
                HAL_GPIO_WritePin(DP_GPIO_Port, DP_Pin, state ? GPIO_PIN_SET : GPIO_PIN_RESET);
        }
}

// 设置显示通道
typedef struct
{
        GPIO_TypeDef *GPIO_Port;
        uint16_t GPIO_Pin;
} ChannelConfig;

// 选择显示通道。#if defined可以是在cubeMX界面中的定义更简单。如果多加通道的话添加switch-case就可以了
ChannelConfig switch_channel(uint8_t channel)
{
        ChannelConfig config = {NULL, 0}; // 默认设置为NULL，表示未定义

        switch (channel)
        {
        case 1:
#if defined(channel1_Pin)
                config.GPIO_Port = channel1_GPIO_Port;
                config.GPIO_Pin = channel1_Pin;
#endif
                break;
        case 2:
#if defined(channel2_Pin)
                config.GPIO_Port = channel2_GPIO_Port;
                config.GPIO_Pin = channel2_Pin;
#endif
                break;
        case 3:
#if defined(channel3_Pin)
                config.GPIO_Port = channel3_GPIO_Port;
                config.GPIO_Pin = channel3_Pin;
#endif
                break;
        case 4:
#if defined(channel4_Pin)
                config.GPIO_Port = channel4_GPIO_Port;
                config.GPIO_Pin = channel4_Pin;
#endif
                break;
        case 5:
#if defined(channel5_Pin)
                config.GPIO_Port = channel5_GPIO_Port;
                config.GPIO_Pin = channel5_Pin;
#endif
                break;
        case 6:
#if defined(channel6_Pin)
                config.GPIO_Port = channel6_GPIO_Port;
                config.GPIO_Pin = channel6_Pin;
#endif
                break;
        case 7:
#if defined(channel7_Pin)
                config.GPIO_Port = channel7_GPIO_Port;
                config.GPIO_Pin = channel7_Pin;
#endif
                break;
        case 8:
#if defined(channel8_Pin)
                config.GPIO_Port = channel8_GPIO_Port;
                config.GPIO_Pin = channel8_Pin;
#endif
                break;
        case 9:
#if defined(channel9_Pin)
                config.GPIO_Port = channel9_GPIO_Port;
                config.GPIO_Pin = channel9_Pin;
#endif
                break;
        case 10:
#if defined(channel10_Pin)
                config.GPIO_Port = channel10_GPIO_Port;
                config.GPIO_Pin = channel10_Pin;
#endif
                break;
        case 11:
#if defined(channel11_Pin)
                config.GPIO_Port = channel11_GPIO_Port;
                config.GPIO_Pin = channel11_Pin;
#endif
                break;
        case 12:
#if defined(channel12_Pin)
                config.GPIO_Port = channel12_GPIO_Port;
                config.GPIO_Pin = channel12_Pin;
#endif
                break;
        case 13:
#if defined(channel13_Pin)
                config.GPIO_Port = channel13_GPIO_Port;
                config.GPIO_Pin = channel13_Pin;
#endif
                break;
        case 14:
#if defined(channel14_Pin)
                config.GPIO_Port = channel14_GPIO_Port;
                config.GPIO_Pin = channel14_Pin;
#endif
                break;
        case 15:
#if defined(channel15_Pin)
                config.GPIO_Port = channel15_GPIO_Port;
                config.GPIO_Pin = channel15_Pin;
#endif
                break;
        case 16:
#if defined(channel16_Pin)
                config.GPIO_Port = channel16_GPIO_Port;
                config.GPIO_Pin = channel16_Pin;
#endif
                break;
        case 17:
#if defined(channel17_Pin)
                config.GPIO_Port = channel17_GPIO_Port;
                config.GPIO_Pin = channel17_Pin;
#endif
                break;
        case 18:
#if defined(channel18_Pin)
                config.GPIO_Port = channel18_GPIO_Port;
                config.GPIO_Pin = channel18_Pin;
#endif
                break;
        case 19:
#if defined(channel19_Pin)
                config.GPIO_Port = channel19_GPIO_Port;
                config.GPIO_Pin = channel19_Pin;
#endif
                break;
        case 20:
#if defined(channel20_Pin)
                config.GPIO_Port = channel20_GPIO_Port;
                config.GPIO_Pin = channel20_Pin;
#endif
                break;
        case 21:
#if defined(channel21_Pin)
                config.GPIO_Port = channel21_GPIO_Port;
                config.GPIO_Pin = channel21_Pin;
#endif
                break;
        case 22:
#if defined(channel22_Pin)
                config.GPIO_Port = channel22_GPIO_Port;
                config.GPIO_Pin = channel22_Pin;
#endif
                break;
        case 23:
#if defined(channel23_Pin)
                config.GPIO_Port = channel23_GPIO_Port;
                config.GPIO_Pin = channel23_Pin;
#endif
                break;
        case 24:
#if defined(channel24_Pin)
                config.GPIO_Port = channel24_GPIO_Port;
                config.GPIO_Pin = channel24_Pin;
#endif
                break;
        case 25:
#if defined(channel25_Pin)
                config.GPIO_Port = channel25_GPIO_Port;
                config.GPIO_Pin = channel25_Pin;
#endif
                break;
        case 26:
#if defined(channel26_Pin)
                config.GPIO_Port = channel26_GPIO_Port;
                config.GPIO_Pin = channel26_Pin;
#endif
                break;
        case 27:
#if defined(channel27_Pin)
                config.GPIO_Port = channel27_GPIO_Port;
                config.GPIO_Pin = channel27_Pin;
#endif
                break;
        case 28:
#if defined(channel28_Pin)
                config.GPIO_Port = channel28_GPIO_Port;
                config.GPIO_Pin = channel28_Pin;
#endif
                break;
        case 29:
#if defined(channel29_Pin)
                config.GPIO_Port = channel29_GPIO_Port;
                config.GPIO_Pin = channel29_Pin;
#endif
                break;
        case 30:
#if defined(channel30_Pin)
                config.GPIO_Port = channel30_GPIO_Port;
                config.GPIO_Pin = channel30_Pin;
#endif
                break;
        case 31:
#if defined(channel31_Pin)
                config.GPIO_Port = channel31_GPIO_Port;
                config.GPIO_Pin = channel31_Pin;
#endif
                break;
        case 32:
#if defined(channel32_Pin)
                config.GPIO_Port = channel32_GPIO_Port;
                config.GPIO_Pin = channel32_Pin;
#endif
                break;
        case 33:
#if defined(channel33_Pin)
                config.GPIO_Port = channel33_GPIO_Port;
                config.GPIO_Pin = channel33_Pin;
#endif
                break;
        case 34:
#if defined(channel34_Pin)
                config.GPIO_Port = channel34_GPIO_Port;
                config.GPIO_Pin = channel34_Pin;
#endif
                break;
        case 35:
#if defined(channel35_Pin)
                config.GPIO_Port = channel35_GPIO_Port;
                config.GPIO_Pin = channel35_Pin;
#endif
                break;
        case 36:
#if defined(channel36_Pin)
                config.GPIO_Port = channel36_GPIO_Port;
                config.GPIO_Pin = channel36_Pin;
#endif
                break;
        case 37:
#if defined(channel37_Pin)
                config.GPIO_Port = channel37_GPIO_Port;
                config.GPIO_Pin = channel37_Pin;
#endif
                break;
        case 38:
#if defined(channel38_Pin)
                config.GPIO_Port = channel38_GPIO_Port;
                config.GPIO_Pin = channel38_Pin;
#endif
                break;
        case 39:
#if defined(channel39_Pin)
                config.GPIO_Port = channel39_GPIO_Port;
                config.GPIO_Pin = channel39_Pin;
#endif
                break;
        case 40:
#if defined(channel40_Pin)
                config.GPIO_Port = channel40_GPIO_Port;
                config.GPIO_Pin = channel40_Pin;
#endif
                break;
        case 41:
#if defined(channel41_Pin)
                config.GPIO_Port = channel41_GPIO_Port;
                config.GPIO_Pin = channel41_Pin;
#endif
                break;
        case 42:
#if defined(channel42_Pin)
                config.GPIO_Port = channel42_GPIO_Port;
                config.GPIO_Pin = channel42_Pin;
#endif
                break;
        case 43:
#if defined(channel43_Pin)
                config.GPIO_Port = channel43_GPIO_Port;
                config.GPIO_Pin = channel43_Pin;
#endif
                break;
        case 44:
#if defined(channel44_Pin)
                config.GPIO_Port = channel44_GPIO_Port;
                config.GPIO_Pin = channel44_Pin;
#endif
                break;
        case 45:
#if defined(channel45_Pin)
                config.GPIO_Port = channel45_GPIO_Port;
                config.GPIO_Pin = channel45_Pin;
#endif
                break;
        case 46:
#if defined(channel46_Pin)
                config.GPIO_Port = channel46_GPIO_Port;
                config.GPIO_Pin = channel46_Pin;
#endif
                break;
        case 47:
#if defined(channel47_Pin)
                config.GPIO_Port = channel47_GPIO_Port;
                config.GPIO_Pin = channel47_Pin;
#endif
                break;
        case 48:
#if defined(channel48_Pin)
                config.GPIO_Port = channel48_GPIO_Port;
                config.GPIO_Pin = channel48_Pin;
#endif
                break;
        case 49:
#if defined(channel49_Pin)
                config.GPIO_Port = channel49_GPIO_Port;
                config.GPIO_Pin = channel49_Pin;
#endif
                break;
        case 50:
#if defined(channel50_Pin)
                config.GPIO_Port = channel50_GPIO_Port;
                config.GPIO_Pin = channel50_Pin;
#endif
                break;
        case 51:
#if defined(channel51_Pin)
                config.GPIO_Port = channel51_GPIO_Port;
                config.GPIO_Pin = channel51_Pin;
#endif
                break;
        case 52:
#if defined(channel52_Pin)
                config.GPIO_Port = channel52_GPIO_Port;
                config.GPIO_Pin = channel52_Pin;
#endif
                break;
        case 53:
#if defined(channel53_Pin)
                config.GPIO_Port = channel53_GPIO_Port;
                config.GPIO_Pin = channel53_Pin;
#endif
                break;
        case 54:
#if defined(channel54_Pin)
                config.GPIO_Port = channel54_GPIO_Port;
                config.GPIO_Pin = channel54_Pin;
#endif
                break;
        case 55:
#if defined(channel55_Pin)
                config.GPIO_Port = channel55_GPIO_Port;
                config.GPIO_Pin = channel55_Pin;
#endif
                break;
        case 56:
#if defined(channel56_Pin)
                config.GPIO_Port = channel56_GPIO_Port;
                config.GPIO_Pin = channel56_Pin;
#endif
                break;
        case 57:
#if defined(channel57_Pin)
                config.GPIO_Port = channel57_GPIO_Port;
                config.GPIO_Pin = channel57_Pin;
#endif
                break;
        case 58:
#if defined(channel58_Pin)
                config.GPIO_Port = channel58_GPIO_Port;
                config.GPIO_Pin = channel58_Pin;
#endif
                break;
        case 59:
#if defined(channel59_Pin)
                config.GPIO_Port = channel59_GPIO_Port;
                config.GPIO_Pin = channel59_Pin;
#endif
                break;
        case 60:
#if defined(channel60_Pin)
                config.GPIO_Port = channel60_GPIO_Port;
                config.GPIO_Pin = channel60_Pin;
#endif
                break;

        default:
                // 通道号不正确时，不做任何操作，保持config为{NULL, 0}
                break;
        }

        return config;
}

/*在指定通道上显示指定数字
channel：通道
number：要显示的数字。输入0-9显示0-9，输入10不显示,输入11显示小数点
segment_type：数码管类型。共阳极数码管输入0，共阴极数码管输入1*/
void display_digit_on_channel(uint8_t channel, uint8_t number, uint8_t segment_type)
{
        ChannelConfig config = switch_channel(channel);

        if (config.GPIO_Port == NULL || config.GPIO_Pin == 0)
        {
                // 如果通道未定义或未初始化，直接返回
                return;
        }

        // 以下是控制GPIO和显示数字的代码
        if (segment_type == 0) // 共阳极数码管
        {
                //需要先切换显示数字再切换通道来防止残影
                display_digit(number, segment_type);                                  // 显示数字
                HAL_GPIO_WritePin(config.GPIO_Port, config.GPIO_Pin, GPIO_PIN_SET);   // 开启对应通道
                HAL_Delay(0.001);                                                     // 如果数码管出现闪烁，把括号里的数改小
                HAL_GPIO_WritePin(config.GPIO_Port, config.GPIO_Pin, GPIO_PIN_RESET); // 关闭对应通道
        }
        else
        {
                //需要先切换显示数字再切换通道来防止残影
                display_digit(number, segment_type);                                  // 显示数字
                HAL_GPIO_WritePin(config.GPIO_Port, config.GPIO_Pin, GPIO_PIN_RESET); // 开启对应通道
                //display_digit(number, segment_type);                                  // 显示数字
                HAL_Delay(0.001);                                                     // 如果数码管出现闪烁，把括号里的数改小
                HAL_GPIO_WritePin(config.GPIO_Port, config.GPIO_Pin, GPIO_PIN_SET);   // 关闭对应通道
        }
}

void display_dp_on_channel(uint8_t channel, uint8_t number, uint8_t segment_type)
{
        ChannelConfig config = switch_channel(channel);
        if (config.GPIO_Port == NULL || config.GPIO_Pin == 0)
        {
                // 如果通道未定义或未初始化，直接返回
                return;
        }
        HAL_GPIO_WritePin(config.GPIO_Port, config.GPIO_Pin, GPIO_PIN_SET); // 开启对应通道
        set_dp(number, segment_type);
        HAL_Delay(1);
        HAL_GPIO_WritePin(config.GPIO_Port, config.GPIO_Pin, GPIO_PIN_RESET); // 关闭对应通道
}

/*将number拆分成单个数字存储在digit数组中。使用时需要定义数组。例如int digits[10]，输入165，输出digit[1]=1，digit[2]=6，digit[3]=5。如果输入0，输出为didgit[0]=0。
number：输入的数字
digits：数组。用来存储拆分的数字 */
void splitNumber(int number, int *digits)
{
        int count = 0;
        if (number > 0)
        {
                while (number > 0)
                {
                        digits[count++] = number % 10; // 取余得到最低位的数字
                        number /= 10;                  // 移除最低位的数字
                }

                // 由于数字是逆序存储的，需要反转数组
                for (int i = 0; i < count / 2; i++)
                {
                        int temp = digits[i];
                        digits[i] = digits[count - 1 - i];
                        digits[count - 1 - i] = temp;
                }
        }
        else // 假设输入为0或负数，输出0
        {
                digits[0] = 0;
        }
}