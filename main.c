/*=======================================================
|   Четыре светодиода на порту B (PB3, PB2, PB1, PB0)   |
|---------------------------------VD6--VD7--VD4--VD5----|
|   Пять кнопок на портах:                              | 
|---------------------- SW2-(PB5) ----------------------|
|-------------------------------------------------------|
|------- SW4-(PE3) -----SW1-(PC2) ----- SW5-(PB6)-------|
|-------------------------------------------------------|
|---------------------- SW3-(PE1) ----------------------|
=======================================================*/
 #include <MDR32FxQI_port.h>
 #include <MDR32FxQI_rst_clk.h>

 // Прототип функции задержки, реализованной ниже
 void Delay(int waitTicks);
 int waitTicks = 50000;
 // Точка входа, отсюда начинается исполнение программы
 int main(void)
 {
     /*=======================================================
     |   Четыре светодиода на порту B (PB3, PB2, PB1, PB0)   |
     |---------------------------------VD6--VD7--VD4--VD5----|
     |   Пять кнопок на портах:                              | 
     |---------------------- SW2-(PB5) ----------------------|
     |-------------------------------------------------------|
     |------- SW4-(PE3) -----SW1-(PC2) ----- SW5-(PB6)-------|
     |-------------------------------------------------------|
     |---------------------- SW3-(PE1) ----------------------|
     =======================================================*/
     // Заводим структуру конфигурации вывода(-ов) порта GPIO
     PORT_InitTypeDef myLeds;
     PORT_InitTypeDef myButt1; //Центральная кнопка на PC2
     PORT_InitTypeDef myButt2; //Верхняя и правая кнопка на PB5,PB6
     PORT_InitTypeDef myButt3; //Левая и нижняя кнопка на PE3, PE1
     // Включаем тактирование портов B,C,E
     RST_CLK_PCLKcmd (RST_CLK_PCLK_PORTB|RST_CLK_PCLK_PORTC|RST_CLK_PCLK_PORTE, ENABLE);
     
     // Инициализируем структуру конфигурации выводов LEDS порта значениями по умолчанию
     PORT_StructInit(&myLeds);
     // Изменяем значения по умолчанию на необходимые нам настройки (Leds)
     myLeds.PORT_Pin = PORT_Pin_3|PORT_Pin_2|PORT_Pin_1|PORT_Pin_0;
     myLeds.PORT_OE = PORT_OE_OUT;
     myLeds.PORT_SPEED = PORT_SPEED_SLOW;
     myLeds.PORT_MODE = PORT_MODE_DIGITAL;
     // Применяем заполненную нами структуру для PORTB.
     PORT_Init(MDR_PORTB, &myLeds);
     
     //Центральная кнопка на PC2
     PORT_StructInit(&myButt1);
     // Изменяем значения по умолчанию на необходимые нам настройки (Buttons)
     myButt1.PORT_Pin = PORT_Pin_2;
     myButt1.PORT_OE = PORT_OE_IN;
     myButt1.PORT_SPEED = PORT_SPEED_FAST;
     myButt1.PORT_MODE = PORT_MODE_DIGITAL;
     // Применяем заполненную нами структуру для PORTC.
     PORT_Init(MDR_PORTC, &myButt1);
     
     //Верхняя и правая кнопка на PB5,PB6
     PORT_StructInit(&myButt2);
     myButt2.PORT_Pin = PORT_Pin_5|PORT_Pin_6;
     myButt2.PORT_OE = PORT_OE_IN;
     myButt2.PORT_SPEED = PORT_SPEED_FAST;
     myButt2.PORT_MODE = PORT_MODE_DIGITAL;
     // Применяем заполненную нами структуру для PORTB.
     PORT_Init(MDR_PORTB, &myButt2);
     
     //Левая и нижняя кнопка на PE3, PE1
     PORT_StructInit(&myButt3);
     myButt3.PORT_Pin = PORT_Pin_1|PORT_Pin_3;
     myButt3.PORT_OE = PORT_OE_IN;
     myButt3.PORT_SPEED = PORT_SPEED_FAST;
     myButt3.PORT_MODE = PORT_MODE_DIGITAL;
     // Применяем заполненную нами структуру для PORTE.
     PORT_Init(MDR_PORTE, &myButt3);  

     //Небольшой начальный цикл, чтоб было видно, что работает
     for (int k = 5; k > 0;k--)
     {
         PORT_SetBits(MDR_PORTB, PORT_Pin_3|PORT_Pin_1); // LED   
         PORT_ResetBits(MDR_PORTB, PORT_Pin_2|PORT_Pin_0); // LED
         Delay(waitTicks);// Задержка
         PORT_ResetBits(MDR_PORTB, PORT_Pin_3|PORT_Pin_1); 
         PORT_SetBits(MDR_PORTB, PORT_Pin_2|PORT_Pin_0);
         Delay(waitTicks);// Задержка 
     }

     while (1)
     {
         if (PORT_ReadInputDataBit(MDR_PORTC,PORT_Pin_2) == 0)
         {
                PORT_SetBits(MDR_PORTB, PORT_Pin_3|PORT_Pin_1); // LED   
                PORT_ResetBits(MDR_PORTB, PORT_Pin_2|PORT_Pin_0); // LED
                Delay(waitTicks);// Задержка
                PORT_ResetBits(MDR_PORTB, PORT_Pin_3|PORT_Pin_1); 
                PORT_SetBits(MDR_PORTB, PORT_Pin_2|PORT_Pin_0);
                Delay(waitTicks);// Задержка
         } 
         else if (PORT_ReadInputDataBit(MDR_PORTE,PORT_Pin_3) == 0)
         {
                PORT_SetBits(MDR_PORTB, PORT_Pin_3|PORT_Pin_1); // LED   
                Delay(waitTicks);// Задержка
                PORT_ResetBits(MDR_PORTB, PORT_Pin_3|PORT_Pin_1); 
                Delay(waitTicks);// Задержка
         } 
         else if (PORT_ReadInputDataBit(MDR_PORTB,PORT_Pin_5) == 0)
         {
                PORT_ResetBits(MDR_PORTB, PORT_Pin_2|PORT_Pin_0); // LED
                Delay(waitTicks);// Задержка
                PORT_SetBits(MDR_PORTB, PORT_Pin_2|PORT_Pin_0);
                Delay(waitTicks);// Задержка
         } 
         else if (PORT_ReadInputDataBit(MDR_PORTB,PORT_Pin_6) == 0)
         {
                PORT_ResetBits(MDR_PORTB, PORT_Pin_1|PORT_Pin_0); // LED
                Delay(waitTicks);// Задержка
                PORT_SetBits(MDR_PORTB, PORT_Pin_1|PORT_Pin_0);
                Delay(waitTicks);// Задержка
         } 
         else if (PORT_ReadInputDataBit(MDR_PORTE,PORT_Pin_1) == 0)
         {
                PORT_ResetBits(MDR_PORTB, PORT_Pin_2|PORT_Pin_3); // LED
                Delay(waitTicks);// Задержка
                PORT_SetBits(MDR_PORTB, PORT_Pin_2|PORT_Pin_3);
                Delay(waitTicks);// Задержка
         } 
         else
         {
             PORT_ResetBits(MDR_PORTB, PORT_Pin_3|PORT_Pin_1|PORT_Pin_2|PORT_Pin_0); 
         }
     }
 }

 // Простейшая функция задержки, позднее мы заменим ее на реализацию через таймер
 void Delay(int waitTicks)
 {
    int i;
    for (i = 0; i < waitTicks; i++)
    {
        __NOP();
    }
 }