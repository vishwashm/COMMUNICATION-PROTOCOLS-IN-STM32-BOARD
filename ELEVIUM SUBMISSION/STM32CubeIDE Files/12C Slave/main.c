/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : I2C Slave with LCD Display
  ******************************************************************************
  */
/* USER CODE END Header */

#include "main.h"
#include <string.h>
#include <stdio.h>

/* Private variables */

I2C_HandleTypeDef hi2c1;

/* Receive buffer */

uint8_t rxData[6];

/* Function prototypes */

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);

/* LCD DEFINITIONS */

#define LCD_RS GPIO_PIN_0
#define LCD_EN GPIO_PIN_1

#define LCD_D4 GPIO_PIN_12
#define LCD_D5 GPIO_PIN_13
#define LCD_D6 GPIO_PIN_14
#define LCD_D7 GPIO_PIN_15

#define LCD_PORT GPIOB

/* LCD FUNCTION PROTOTYPES */

void LCD_Enable(void);
void LCD_Send4Bit(uint8_t data);
void LCD_Command(uint8_t cmd);
void LCD_Data(uint8_t data);
void LCD_Clear(void);
void LCD_Init(void);
void LCD_String(char *str);
void LCD_SetCursor(uint8_t row, uint8_t col);

/* MAIN FUNCTION */

int main(void)
{
    HAL_Init();

    SystemClock_Config();

    MX_GPIO_Init();
    MX_I2C1_Init();

    LCD_Init();

    LCD_SetCursor(0, 0);
    LCD_String("I2C SLAVE READY");

    LCD_SetCursor(1, 0);
    LCD_String("WAITING...");

    while (1)
    {
        memset(rxData, 0, sizeof(rxData));

        HAL_StatusTypeDef status;

        status = HAL_I2C_Slave_Receive(
            &hi2c1,
            rxData,
            5,
            HAL_MAX_DELAY
        );

        if (status == HAL_OK)
        {
            rxData[5] = '\0';

            LCD_Clear();

            LCD_SetCursor(0, 0);
            LCD_String("DATA RECEIVED");

            LCD_SetCursor(1, 0);
            LCD_String((char *)rxData);
        }
        else
        {
            uint32_t error = HAL_I2C_GetError(&hi2c1);

            char errorMessage[17];

            LCD_Clear();

            LCD_SetCursor(0, 0);
            LCD_String("I2C ERROR");

            LCD_SetCursor(1, 0);

            snprintf(
                errorMessage,
                sizeof(errorMessage),
                "ERR:%08lX",
                (unsigned long)error
            );

            LCD_String(errorMessage);

            HAL_Delay(500);
        }
    }
}

/* LCD ENABLE */

void LCD_Enable(void)
{
    HAL_GPIO_WritePin(LCD_PORT, LCD_EN, GPIO_PIN_SET);

    HAL_Delay(1);

    HAL_GPIO_WritePin(LCD_PORT, LCD_EN, GPIO_PIN_RESET);

    HAL_Delay(1);
}

/* LCD SEND 4 BIT */

void LCD_Send4Bit(uint8_t data)
{
    HAL_GPIO_WritePin(
        LCD_PORT,
        LCD_D4,
        (data & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET
    );

    HAL_GPIO_WritePin(
        LCD_PORT,
        LCD_D5,
        (data & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET
    );

    HAL_GPIO_WritePin(
        LCD_PORT,
        LCD_D6,
        (data & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET
    );

    HAL_GPIO_WritePin(
        LCD_PORT,
        LCD_D7,
        (data & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET
    );

    LCD_Enable();
}

/* LCD COMMAND */

void LCD_Command(uint8_t cmd)
{
    HAL_GPIO_WritePin(
        LCD_PORT,
        LCD_RS,
        GPIO_PIN_RESET
    );

    LCD_Send4Bit(cmd >> 4);

    LCD_Send4Bit(cmd & 0x0F);

    HAL_Delay(2);
}

/* LCD DATA */

void LCD_Data(uint8_t data)
{
    HAL_GPIO_WritePin(
        LCD_PORT,
        LCD_RS,
        GPIO_PIN_SET
    );

    LCD_Send4Bit(data >> 4);

    LCD_Send4Bit(data & 0x0F);

    HAL_Delay(2);
}

/* LCD CLEAR */

void LCD_Clear(void)
{
    LCD_Command(0x01);

    HAL_Delay(2);
}

/* LCD INITIALIZATION */

void LCD_Init(void)
{
    HAL_Delay(50);

    HAL_GPIO_WritePin(
        LCD_PORT,
        LCD_RS,
        GPIO_PIN_RESET
    );

    LCD_Send4Bit(0x03);

    HAL_Delay(5);

    LCD_Send4Bit(0x03);

    HAL_Delay(1);

    LCD_Send4Bit(0x03);

    HAL_Delay(1);

    LCD_Send4Bit(0x02);

    HAL_Delay(1);

    LCD_Command(0x28);

    LCD_Command(0x0C);

    LCD_Command(0x06);

    LCD_Command(0x01);

    HAL_Delay(5);
}

/* LCD STRING */

void LCD_String(char *str)
{
    while (*str)
    {
        LCD_Data((uint8_t)*str++);
    }
}

/* LCD CURSOR */

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    if (row == 0)
    {
        LCD_Command(0x80 + col);
    }
    else
    {
        LCD_Command(0xC0 + col);
    }
}

/* SYSTEM CLOCK CONFIGURATION */

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    __HAL_RCC_PWR_CLK_ENABLE();

    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType =
        RCC_CLOCKTYPE_HCLK |
        RCC_CLOCKTYPE_SYSCLK |
        RCC_CLOCKTYPE_PCLK1 |
        RCC_CLOCKTYPE_PCLK2;

    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
    {
        Error_Handler();
    }
}

/* I2C1 INITIALIZATION */

static void MX_I2C1_Init(void)
{
    hi2c1.Instance = I2C1;

    hi2c1.Init.ClockSpeed = 100000;
    hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;

    hi2c1.Init.OwnAddress1 = (0x08 << 1);

    hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;

    hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;

    hi2c1.Init.OwnAddress2 = 0;

    hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;

    hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;

    if (HAL_I2C_Init(&hi2c1) != HAL_OK)
    {
        Error_Handler();
    }
}

/* GPIO INITIALIZATION */

static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOH_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    /* LCD INITIAL OUTPUT STATE */

    HAL_GPIO_WritePin(
        GPIOB,
        GPIO_PIN_0 |
        GPIO_PIN_1 |
        GPIO_PIN_12 |
        GPIO_PIN_13 |
        GPIO_PIN_14 |
        GPIO_PIN_15,
        GPIO_PIN_RESET
    );

    /* LCD GPIO CONFIGURATION */

    GPIO_InitStruct.Pin =
        GPIO_PIN_0 |
        GPIO_PIN_1 |
        GPIO_PIN_12 |
        GPIO_PIN_13 |
        GPIO_PIN_14 |
        GPIO_PIN_15;

    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;

    GPIO_InitStruct.Pull = GPIO_NOPULL;

    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* PA8 CONFIGURATION RETAINED FROM ORIGINAL CODE */

    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);

    GPIO_InitStruct.Pin = GPIO_PIN_8;

    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;

    GPIO_InitStruct.Pull = GPIO_NOPULL;

    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

/* ERROR HANDLER */

void Error_Handler(void)
{
    __disable_irq();

    while (1)
    {
    }
}
