#include "main.h"
#include <string.h>

/* SPI Handle */
SPI_HandleTypeDef hspi1;

/* SPI Buffers */
uint8_t txData[5] = {'W','O','R','L','D'};
uint8_t rxData[6] = {0};

/* Function Prototypes */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
void Error_Handler(void);

/* LCD Functions */
void LCD_Init(void);
void LCD_Command(uint8_t cmd);
void LCD_Data(uint8_t data);
void LCD_String(char *str);
void LCD_Enable(void);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row, uint8_t col);


/* MAIN PROGRAM */
int main(void)
{
    HAL_Init();

    SystemClock_Config();

    MX_GPIO_Init();

    MX_SPI1_Init();

    /* Initialize LCD */
    LCD_Init();

    LCD_Clear();

    LCD_SetCursor(0,0);
    LCD_String("SPI SLAVE READY");

    HAL_Delay(1000);

    while(1)
    {
        memset(rxData, 0, sizeof(rxData));

        /* Receive and Transmit SPI Data */
        if(HAL_SPI_TransmitReceive(
                &hspi1,
                txData,
                rxData,
                5,
                HAL_MAX_DELAY
            ) == HAL_OK)
        {
            rxData[5] = '\0';

            /* Display Received Data */
            LCD_Clear();

            LCD_SetCursor(0,0);
            LCD_String("DATA RECEIVED");

            LCD_SetCursor(1,0);
            LCD_String((char *)rxData);
        }
        else
        {
            Error_Handler();
        }
    }
}


/* SYSTEM CLOCK CONFIGURATION */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue =
        RCC_HSICALIBRATION_DEFAULT;

    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;

    if(HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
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

    if(HAL_RCC_ClockConfig(&RCC_ClkInitStruct,
                           FLASH_LATENCY_0) != HAL_OK)
    {
        Error_Handler();
    }
}


/* SPI1 INITIALIZATION - SLAVE */
static void MX_SPI1_Init(void)
{
    hspi1.Instance = SPI1;

    hspi1.Init.Mode = SPI_MODE_SLAVE;
    hspi1.Init.Direction = SPI_DIRECTION_2LINES;
    hspi1.Init.DataSize = SPI_DATASIZE_8BIT;

    hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
    hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;

    hspi1.Init.NSS = SPI_NSS_HARD_INPUT;

    hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;

    hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
    hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
    hspi1.Init.CRCPolynomial = 10;

    if(HAL_SPI_Init(&hspi1) != HAL_OK)
    {
        Error_Handler();
    }
}


/* GPIO INITIALIZATION */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    __HAL_RCC_SPI1_CLK_ENABLE();

    /* LCD pins: PB0, PB1, PB12-PB15 */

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

    /* SPI pins PA4, PA5, PA6, PA7 */

    GPIO_InitStruct.Pin =
        GPIO_PIN_4 |
        GPIO_PIN_5 |
        GPIO_PIN_6 |
        GPIO_PIN_7;

    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF5_SPI1;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}


/* LCD ENABLE PULSE */
void LCD_Enable(void)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);

    HAL_Delay(1);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);

    HAL_Delay(1);
}


/* LCD SEND 4-BIT DATA */
void LCD_Data(uint8_t data)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12,
        (data >> 4) & 1);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13,
        (data >> 5) & 1);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14,
        (data >> 6) & 1);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15,
        (data >> 7) & 1);

    LCD_Enable();

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12,
        data & 1);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13,
        (data >> 1) & 1);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14,
        (data >> 2) & 1);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15,
        (data >> 3) & 1);

    LCD_Enable();
}


/* LCD SEND COMMAND */
void LCD_Command(uint8_t cmd)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12,
        (cmd >> 4) & 1);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13,
        (cmd >> 5) & 1);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14,
        (cmd >> 6) & 1);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15,
        (cmd >> 7) & 1);

    LCD_Enable();

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12,
        cmd & 1);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13,
        (cmd >> 1) & 1);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14,
        (cmd >> 2) & 1);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15,
        (cmd >> 3) & 1);

    LCD_Enable();

    HAL_Delay(2);
}


/* LCD INITIALIZATION */
void LCD_Init(void)
{
    HAL_Delay(50);

    LCD_Command(0x02);
    LCD_Command(0x28);
    LCD_Command(0x0C);
    LCD_Command(0x06);
    LCD_Command(0x01);

    HAL_Delay(5);
}


/* LCD CLEAR */
void LCD_Clear(void)
{
    LCD_Command(0x01);
    HAL_Delay(2);
}


/* LCD STRING */
void LCD_String(char *str)
{
    while(*str)
    {
        LCD_Data((uint8_t)*str);
        str++;
    }
}


/* LCD CURSOR POSITION */
void LCD_SetCursor(uint8_t row, uint8_t col)
{
    if(row == 0)
        LCD_Command(0x80 + col);
    else
        LCD_Command(0xC0 + col);
}


/* ERROR HANDLER */
void Error_Handler(void)
{
    __disable_irq();

    while(1)
    {
    }
}

#ifdef USE_FULL_ASSERT

void assert_failed(uint8_t *file, uint32_t line)
{
}

#endif
