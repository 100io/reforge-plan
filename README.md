# 旨在打造一套实用高效，可拓展性强的Robomaster基础代码

为了适用于robomaster的机器人复杂系统（要求实时性极高），我决定放弃使用api函数指针调用模式

## 用到的硬件
- [ ] key
- [x] buzzer
- [x] ist8310磁力计
- [x] BMI088六轴姿态传感器
- [x] CAN控制电机
- [ ] 遥控器(uart)
- [ ] 

### 硬件接线
- **key**:
> PA0
- **buzzer**:
>PD14
- **ist8310**:
>I2C3_SCL-PA8
>I2C3_SDA-PC9
>RSTN_IST8310-PG6
>DRDY_IST8310-PG3

- **bmi0880**:
>SPI1_CLK-PB3
>SPI1_MISO-PB4
>SPI1_MOSI-PA7
>CS1_Accel-PA4
>CS1_Gyro-PB0
>>INT1_Accel-PC4
>>INT1_Gyro-PC5
>>TIM8_CH1-PC6(heat)

- **CAN**:
>CAN2_RX-PB5
>CAN2_TX-PB6
>CAN1_RX-PD0
>CAN1_TX-PD1

- **LED**
>LED_B-PH10
>LED_G-PH11
>LED_R-PH12

- **数字摄像头**:
>PCLK_OUT-PA6(摄像头时钟)
>DCMI_HREF-PH8
>DCMI_D0-PH9
>DCMI_VSYNC-PI5
>DCMI_D1-PC7
>DCMI_D2-PE0
>DCMI_D3-PE1
>DCMI_D4-PE4
>DCMI_D5-PI4
>DCMI_D6-PE5
>DCMI_D7-PE6
>>外接摄像头I2C
>>I2C1_SCL-PB8
>>I2C1_SDA-PB9

- **DJIDT遥控器**
>UART3_TX-PC10
>UART3_RX-PC11

- **用户I2C**:
>I2C2_SDA-PF0
>I2C2_SCL-PF1

- **用户SPI**:
>SPI2_CS-PB12
>SPI2_CLK-PB13
>SPI2_MISO-PB14
>SPI2_MOSI-PB15

- **用户PWM**:
>TIM1_CH1-PE9
>TIM1_CH2-PE11
>TIM1_CH3-PE13
>TIM1_CH4-PE14
>TIM4_CH3-PD14
>TIM8_CH2-PI6
>TIM8_CH3-PI7
>TIM10_CH1-PF6

- **USART**:
>UART1_TX-PA9
>UART1_RX-PB7
>UART6_RX-PG9
>UART6_TX-PG14

- **USB**:
>USB_OTG-PA10
>USB_DM-PA11
>USB_DP-PA12

- **ADC**:
>ADC_BAT-PF10

- **SW_download**:
>SWDIO-PA13
>SWCLK-PA14

## 代码架构
