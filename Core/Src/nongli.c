/*修改自 https://blog.csdn.net/qq_22529391/article/details/118576151  */
/*使用方法：
1.把nongli.c和nongli.h添加进STM32工程中。
2.在main.c中的* USER CODE BEGIN Includes* 中#include "nongli.h"
3.在main.c中* USER CODE BEGIN 2 *中定义结构体lunar_t lunar;
4.调用void nongli(year, month, day，&lunar)。输入公历得到农历，得到的农历存储在lunar数组中。lunar.month：农历月份。lunar.day：农历日*/

/*农历转换部分*/
#include "nongli.h"
#include "string.h"

unsigned int lunar200y[199] = // 把获得的数据按年份存起来。年份代表的日期什么的，没有负数。
    {
        0x04AE53, 0x0A5748, 0x5526BD, 0x0D2650, 0x0D9544, 0x46AAB9, 0x056A4D, 0x09AD42, 0x24AEB6, 0x04AE4A, /*1901-1910*/
        0x6A4DBE, 0x0A4D52, 0x0D2546, 0x5D52BA, 0x0B544E, 0x0D6A43, 0x296D37, 0x095B4B, 0x749BC1, 0x049754, /*1911-1920*/
        0x0A4B48, 0x5B25BC, 0x06A550, 0x06D445, 0x4ADAB8, 0x02B64D, 0x095742, 0x2497B7, 0x04974A, 0x664B3E, /*1921-1930*/
        0x0D4A51, 0x0EA546, 0x56D4BA, 0x05AD4E, 0x02B644, 0x393738, 0x092E4B, 0x7C96BF, 0x0C9553, 0x0D4A48, /*1931-1940*/
        0x6DA53B, 0x0B554F, 0x056A45, 0x4AADB9, 0x025D4D, 0x092D42, 0x2C95B6, 0x0A954A, 0x7B4ABD, 0x06CA51, /*1941-1950*/
        0x0B5546, 0x555ABB, 0x04DA4E, 0x0A5B43, 0x352BB8, 0x052B4C, 0x8A953F, 0x0E9552, 0x06AA48, 0x6AD53C, /*1951-1960*/
        0x0AB54F, 0x04B645, 0x4A5739, 0x0A574D, 0x052642, 0x3E9335, 0x0D9549, 0x75AABE, 0x056A51, 0x096D46, /*1961-1970*/
        0x54AEBB, 0x04AD4F, 0x0A4D43, 0x4D26B7, 0x0D254B, 0x8D52BF, 0x0B5452, 0x0B6A47, 0x696D3C, 0x095B50, /*1971-1980*/
        0x049B45, 0x4A4BB9, 0x0A4B4D, 0xAB25C2, 0x06A554, 0x06D449, 0x6ADA3D, 0x0AB651, 0x093746, 0x5497BB, /*1981-1990*/
        0x04974F, 0x064B44, 0x36A537, 0x0EA54A, 0x86B2BF, 0x05AC53, 0x0AB647, 0x5936BC, 0x092E50, 0x0C9645, /*1991-2000*/
        0x4D4AB8, 0x0D4A4C, 0x0DA541, 0x25AAB6, 0x056A49, 0x7AADBD, 0x025D52, 0x092D47, 0x5C95BA, 0x0A954E, /*2001-2010*/
        0x0B4A43, 0x4B5537, 0x0AD54A, 0x955ABF, 0x04BA53, 0x0A5B48, 0x652BBC, 0x052B50, 0x0A9345, 0x474AB9, /*2011-2020*/
        0x06AA4C, 0x0AD541, 0x24DAB6, 0x04B64A, 0x69573D, 0x0A4E51, 0x0D2646, 0x5E933A, 0x0D534D, 0x05AA43, /*2021-2030*/
        0x36B537, 0x096D4B, 0xB4AEBF, 0x04AD53, 0x0A4D48, 0x6D25BC, 0x0D254F, 0x0D5244, 0x5DAA38, 0x0B5A4C, /*2031-2040*/
        0x056D41, 0x24ADB6, 0x049B4A, 0x7A4BBE, 0x0A4B51, 0x0AA546, 0x5B52BA, 0x06D24E, 0x0ADA42, 0x355B37, /*2041-2050*/
        0x09374B, 0x8497C1, 0x049753, 0x064B48, 0x66A53C, 0x0EA54F, 0x06B244, 0x4AB638, 0x0AAE4C, 0x092E42, /*2051-2060*/
        0x3C9735, 0x0C9649, 0x7D4ABD, 0x0D4A51, 0x0DA545, 0x55AABA, 0x056A4E, 0x0A6D43, 0x452EB7, 0x052D4B, /*2061-2070*/
        0x8A95BF, 0x0A9553, 0x0B4A47, 0x6B553B, 0x0AD54F, 0x055A45, 0x4A5D38, 0x0A5B4C, 0x052B42, 0x3A93B6, /*2071-2080*/
        0x069349, 0x7729BD, 0x06AA51, 0x0AD546, 0x54DABA, 0x04B64E, 0x0A5743, 0x452738, 0x0D264A, 0x8E933E, /*2081-2090*/
        0x0D5252, 0x0DAA47, 0x66B53B, 0x056D4F, 0x04AE45, 0x4A4EB9, 0x0A4D4C, 0x0D1541, 0x2D92B5            /*2091-2099*/
};

// typedef struct _lunar // 储存农历相关信息
// {
//     int year;
//     int month;
//     int day;
//     int is_leap;
// } lunar_t;

int lunarLeapMonth(int y) // 判断当前年是否闰月，并得到闰的月份；不闰月就得到0。
{
    return ((lunar200y[y - 1901] & 0xf00000) >> 20); // 0xf00000：1111 0000 0000 0000 0000 0000；把储存的前四位数据取出来
}
int lunarMonthDays(int y, int m) // 由于农历朔望月30或29是不确定的，此处用来判断输出。看下指定年份在指定月是多少天。
{
    return ((lunar200y[y - 1901] & (0x80000 >> (m - 1))) ? 30 : 29); /*0x80000：1000 0000 0000 0000 0000；
             经过移位，可以把第m个月存的数据调用出来*/
}
int lunarLeapMonthDays(int y) // 如果闰月，得到闰月的大小，是30天还是29天。
{
    if (lunarLeapMonth(y))
    {
        return ((lunar200y[y - 1901] & (0x80000 >> (lunarLeapMonth(y) - 1))) ? 30 : 29); /*0x80000：1000 0000 0000 0000 0000；
                0x80000>>(lunarLeapMonth(y)-1)部分，移动1的位置 控制提取闰月在数据中的位置*/
    }
    else
    {
        return 0;
    }
}
int lunarSpringDate(int y, int *solar_m, int *solar_d) /*得到农历的春节，即正月初一在阳历中日期。
  在函数中，把数据提取出来，利用指针变量来储存在函数中得到的结果。*/
{
    if (!solar_m || !solar_d)
        return -1;
    *solar_m = (lunar200y[y - 1901] & 0x0060) >> 5; // 0x0060：0000 0000 0110 0000；调用储存的春节月份数据
    *solar_d = lunar200y[y - 1901] & 0x1f;          // 0x1f：0001 1111；调用储存的春节日期数据
    return 0;
}
int toLunar(int year, int month, int day, lunar_t *lunar) // 输入公历日期，得到对应的农历日期。
{
    int monthTotal[13] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365};
    // 平年，365天，相邻数据间隔代表月有多长，比如31-0=31，公历下1月31天。
    int bySpring, bySolar, daysPerMonth;
    // bySpring 记录春节离当年元旦的天数。
    // bySolar 记录阳历日离当年元旦的天数。
    int index, flag;
    // index 记录从哪个月开始来计算。
    // flag 是用来对闰月的特殊处理。
    int spring_solar_d;
    int spring_solar_m;
    lunarSpringDate(year, &spring_solar_m, &spring_solar_d);
    if (spring_solar_m == 1) // 春节在一月，与元旦1月1日一个月份，对日上处理就行
        bySpring = spring_solar_d - 1;
    else // 春节不在一月，就是在二月，不可能跑到三月去，中间差了一个完整的公历一月，还有在公历二月多出来那几天。
        bySpring = spring_solar_d - 1 + 31;
    bySolar = monthTotal[month - 1] + day - 1;
    // 阳历日到春节天数，利用上面之前定义的一个变量。先算差的整个月份的天数，再算上不到一个月的天数
    if ((!(year % 4)) && (month > 2)) /*上面是按平年来说的，如果是公历闰年，并且，月份超过了2月，就得在天数上再加上一天。
     因为公历闰年是在2月上做一个处理，天数加一，由28天到29天*/
        bySolar++;
    // 判断阳历日在春节前还是春节后
    if (bySolar >= bySpring) /*/阳历日在春节后（含春节那天）。*/
    {
        bySolar -= bySpring; // 这样以元旦为基准就得到了阳历日距离春节的天数
        index = 1;           /*春节开始，从农历正月开始判断，这个是对储存的数据中，月份对应的第几位的记录。*/
        month = 1;           // 初始化，记录月份，从正月开始。
        flag = 0;            // 初始化
        // 闰月，月份名字是不变的。只是在月份前加个闰字。所以引进index和month进行区分。
        daysPerMonth = lunarMonthDays(year, month); // daysPerMonth记录大小月的天数 29 或30
        while (bySolar >= daysPerMonth)             // 阳历日距离春节的天数大于等于农历月得到的天数的话
        {
            bySolar -= daysPerMonth;           // 距离天数减去已经知道的农历月的天数，不断逼近我们想要的结果
            if (month == lunarLeapMonth(year)) // 农历闰月的情况。判断当前月份是不是农历闰月闰的那个月
            {
                flag = ~flag; // 按位取反后由0变成-1；由-1变为0；利用这个情况， 对闰月进行了处理。
                if (flag == 0)
                {
                    month++;
                }
            }
            else // 不是闰月，月份加一，继续判断
            {
                month++;
            }
            index++;                                    // 在不是闰月的情况下，index和month是同时变换的。只有在闰月情况下，index会比month多了一个一。
            daysPerMonth = lunarMonthDays(year, index); // 判断一个新的月份的天数。
        }
        day = bySolar + 1;
    }
    else // 阳历日在春节前 ，这样就相当于用的上一个农历年的数据。一个公历年涉及到两个农历年
    {
        bySpring -= bySolar;           // 这样以元旦为基准就得到了阳历日距离春节的天数
        year--;                        // 这个时间段对应的是上一个农历年，这个农历年大部分时间是在上一个公历年，年份减一。
        month = 12;                    // 农历年最后一个月是腊月
        if (lunarLeapMonth(year) == 0) /*上面函数确定的，不闰月的返回0；
         由于上一年农历数据是在数据末尾储存，没有闰月，农历月总共是有12个月*/
            index = 12;
        else
            index = 13;                             // 有闰月的存在，农历年就有13个月
        flag = 0;                                   // 初始化
        daysPerMonth = lunarMonthDays(year, index); // daysPerMonth记录大小月的天数29或者30
        while (bySpring > daysPerMonth)             // 差值大于一个月，继续循环
        {
            bySpring -= daysPerMonth;          // 差值减掉那一个正月的天数
            index--;                           // 继续判断下一个月份天数
            if (flag == 0)                     // 代表不是闰月
                month--;                       // 月份继续减一判断
            if (month == lunarLeapMonth(year)) // 判断月份是不是闰月的那个月份
            {
                flag = !flag; // 对其进行处理，使得下次循环判断，月份不变。闰月，月份名字是不变的。只是在月份前加个闰字 比如，四月，闰四月
            }
            daysPerMonth = lunarMonthDays(year, index); // 接着判断大小月
        }
        day = daysPerMonth - bySpring + 1; // 那个月的天数减去那个差值再加上1，就是指定日期在这个月的日
    }
    lunar->day = day;
    lunar->month = month;
    lunar->year = year;                                  // 赋值，为了便于后续输出
    if (month == lunarLeapMonth(year) && index != month) // 对闰月的一个处理
        lunar->is_leap = 1;                              // 代表这个时候有闰月的情况，后续输出，多输出一个“闰”字
    else
        lunar->is_leap = 0; // 没闰月
    return 0;
}
/*求某年干支生肖部分*/
void gz_sx(int year) // 判断干支与生肖。
{
    int a, b, chazhi;
    char tgdz[6];                                                                                            // 天干地支
    static char tiangan[10][3] = {"甲", "乙", "丙", "丁", "戊", "己", "庚", "辛", "壬", "癸"};               // 天干
    static char dizhi[12][3] = {"子", "丑", "寅", "卯", "辰", "巳", "午", "未", "申", "酉", "戍", "亥"};     // 地支
    static char shengxiao[12][3] = {"鼠", "牛", "虎", "兔", "龙", "蛇", "马", "羊", "猴", "鸡", "狗", "猪"}; // 生肖
    chazhi = year - 2020;                                                                                    // 2020年农历年主要是庚子年,以其为基准，推算。
    a = (chazhi + 6) % 10;                                                                                   // 庚是定义天干数组中第七个汉字
    b = (chazhi + 0) % 12;                                                                                   // 子是定义地支数组中第一个汉字
    if (a < 0)
        a = a + 10;
    if (b < 0)
        b = b + 12;
    strcpy(tgdz, tiangan[a]);
    strcat(tgdz, dizhi[b]);
    // printf("%s%s年", tgdz, shengxiao[b]);
}

/* 输入想要判断的公历日期，得到农历并且输出。
year：输入公历年。month：输入公历月。day：输入公历日
输出的农历存储在lunar结构体中（需要在主函数中定义）
lunar.month：农历月份。lunar.day：农历日*/
void nongli(int year, int month, int day, lunar_t *lunar)
{
    const char *ChDay[] = // 农历月中日的叫法
        {"*", "初一", "初二", "初三", "初四", "初五",
         "初六", "初七", "初八", "初九", "初十",
         "十一", "十二", "十三", "十四", "十五",
         "十六", "十七", "十八", "十九", "二十",
         "廿一", "廿二", "廿三", "廿四", "廿五",
         "廿六", "廿七", "廿八", "廿九", "三十"};
    const char *ChMonth[] = {"*", "正", "二", "三", "四", "五", "六", "七", "八", "九", "十", "冬", "腊"}; // 农历月名称
    // int year, month, day;
    int year1, month1, day1;
    //  lunar_t lunar;
    //  printf("请按格式输入想要查询的公历日期:(例如2020年7月1日，输入2020-7-1) \n注意：范围为1901-2-19到2099-12-31\n");
    //  scanf("%d-%d-%d", &year, &month, &day);
    year1 = year;
    month1 = month;
    day1 = day;                             // 后续求春节日期，会改变储存的，year,month,day的值，先储存下，便于后面判断。
    lunarSpringDate(year1, &month1, &day1); // 得到春节日期，为了具体干支年的判断
    toLunar(year, month, day, lunar);

    // // printf("对应农历为 ");
    // if (month > month1) // 一个公历年有涉及到两个农历年；以春节为界限。之前为上一农历年。之后为下一农历年
    //     gz_sx(year);    // 用到下一个农历年干支
    // else if (month = month1 && day >= day1)
    //     gz_sx(year); // 用到下一个农历年干支
    // else
    //     gz_sx(year - 1); // 用到上一个农历年干支

    // if (lunar.is_leap == 1) // 对闰月的处理。
    //     printf("闰%s月%s\n", ChMonth[lunar.month], ChDay[lunar.day]);
    // else
    //     printf("%s月%s\n", ChMonth[lunar.month], ChDay[lunar.day]);
}

