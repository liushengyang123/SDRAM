/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "rng.h"
#include "usart.h"
#include "gpio.h"
#include "fmc.h"
#include "stdio.h"
#include "ltdc.h"
#include "dma2d.h"
#include "string.h"
#include "./led/bsp_led.h"
#include "./sdram/bsp_sdram.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "./touch/bsp_touch_gtxx.h"
#include "./lcd/bsp_lcd.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
void Delay(__IO uint32_t nCount);

void SDRAM_Check(void);

// #define SDRAM_SIZE (IS42S16400J_SIZE/4)
#define SDRAM_SIZE 10000
uint32_t RadomBuffer[SDRAM_SIZE];

uint32_t ReadBuffer[SDRAM_SIZE];

uint32_t *pSDRAM;

long long count = 0, sdram_count = 0;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);

static void MPU_Config(void);

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void LTDC_demo(void);

void LCD_Test(void);

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void) {
    /* USER CODE BEGIN 1 */

    /* USER CODE END 1 */

    /* MPU Configuration--------------------------------------------------------*/
    MPU_Config();

    /* MCU Configuration--------------------------------------------------------*/

    /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
    HAL_Init();

    /* USER CODE BEGIN Init */

    /* USER CODE END Init */

    /* Configure the system clock */
    SystemClock_Config();

    /* USER CODE BEGIN SysInit */

    /* USER CODE END SysInit */

    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_FMC_Init();
    SDRAM_InitSequence(&hsdram2);
    MX_USART1_UART_Init();
    MX_RNG_Init();
    MX_LTDC_Init();
    MX_DMA2D_Init();
    /* USER CODE BEGIN 2 */

    // SDRAM_Check();

    // LTDC控制LCD
    LTDC_demo();
    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    // while (1) {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    // }
    /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void) {
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /** Supply configuration update enable
    */
    HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);

    /** Configure the main internal regulator output voltage
    */
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

    while (!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {
    }

    /** Initializes the RCC Oscillators according to the specified parameters
    * in the RCC_OscInitTypeDef structure.
    */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM = 5;
    RCC_OscInitStruct.PLL.PLLN = 192;
    RCC_OscInitStruct.PLL.PLLP = 2;
    RCC_OscInitStruct.PLL.PLLQ = 4;
    RCC_OscInitStruct.PLL.PLLR = 2;
    RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;
    RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
    RCC_OscInitStruct.PLL.PLLFRACN = 0;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
        Error_Handler();
    }

    /** Initializes the CPU, AHB and APB buses clocks
    */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                  | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2
                                  | RCC_CLOCKTYPE_D3PCLK1 | RCC_CLOCKTYPE_D1PCLK1;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
    RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK) {
        Error_Handler();
    }
}

/* USER CODE BEGIN 4 */
void SDRAM_Check(void) {
    pSDRAM = (uint32_t *) SDRAM_BANK_ADDR;
    count = 0;
    printf("开始写入SDRAM\r\n");
    for (sdram_count = 0; sdram_count < SDRAM_SIZE; sdram_count++) {
        *pSDRAM = RadomBuffer[count];
        count++;
        pSDRAM++;
        if (count >= SDRAM_SIZE) {
            count = 0;
        }
    }
    printf("写入总字节数:%d\r\n", (uint32_t) pSDRAM - SDRAM_BANK_ADDR);
    count = 0;
    pSDRAM = (uint32_t *) SDRAM_BANK_ADDR;
    printf("开始读取SDRAM并与原随机数比较\r\n");
    sdram_count = 0;
    for (; sdram_count < SDRAM_SIZE; sdram_count++) {
        if (*pSDRAM != RadomBuffer[count]) {
            printf("比对错误! idx=%ld, SDRAM_VAL=%08X, BUF_VAL=%08X\r\n", sdram_count, *pSDRAM, RadomBuffer[count]);
            printf("数据比较错误――退出~\r\n");
            break;
        }
        count++;
        pSDRAM++;
        if (count >= SDRAM_SIZE) {
            count = 0;
        }
    }

    printf("比较通过总字节数:%d\r\n", (uint32_t) pSDRAM - SDRAM_BANK_ADDR);

    if (sdram_count == SDRAM_SIZE) {
        LED_GREEN;
        printf("SDRAM测试成功\r\n");
    } else {
        LED_RED;
        printf("SDRAM测试失败\r\n");
    }
}

/**
 * STM32H743IIT6 开发板 屏幕是RGB屏幕，像素800 * 480。
 * 野火视频课程第24讲第六节是这个屏幕的课程
 */
void LTDC_demo() {
    printf("\r\n 欢迎使用野火  STM32 H743 开发板。\r\n");
    printf("\r\n野火STM32H743 LTDC液晶显示英文测试例程\r\n");
    /*蓝灯亮*/
    LED_BLUE;
    /* 必须先初始化触摸屏, 读取触摸芯片ID以判断不同尺寸类型的屏幕 */
    GTP_Init_ReadID();

    printf("\r\n提示：\r\n"
        "如果是4.3寸/5寸的RGB屏幕，使用的触摸芯片可能是GT1151QM。\r\n"
        "如果触摸或显示异常，请确认使用的屏幕触摸芯片型号，"
        "在“bsp_i2c_touch.h”文件修改宏定义 LCD_TOUCH_IC_GT1151QM。\r\n\r\n");

    /* LCD 端口初始化 */
    LCD_Init();
    /* 第 0 层用 RGB565，带宽约为 RGB888 的一半 */
    LCD_LayerInit(0, LCD_FB_START_ADDRESS, RGB565);
    /* 第 1 层只在透明演示时打开，显存紧挨着第 0 层 */
    LCD_LayerInit(1, LCD_FB_START_ADDRESS + (LCD_GetXSize() * LCD_GetYSize() * 2), ARGB8888);
    /* 使能LCD，包括开背光 */
    LCD_DisplayOn();

    /* 选择LCD第一层 */
    LCD_SelectLayer(0);

    /* 第一层清屏，显示全黑 */
    LCD_Clear(LCD_COLOR_BLACK);

    /* 选择LCD第二层 */
    LCD_SelectLayer(1);

    /* 第二层清屏，显示全黑 */
    LCD_Clear(LCD_COLOR_TRANSPARENT);

    /* 配置第一和第二层的透明度,最小值为0，最大值为255*/
    LCD_SetTransparency(0, 255);
    LCD_SetTransparency(1, 0);
    /* 第 1 层不用时关掉，避免 LTDC 空读一整层显存 */
    LCD_SetLayerVisible(1, DISABLE);

    while (1) {
        LCD_Test();
    }
}

/*用于测试各种液晶的函数*/
void LCD_Test(void) {
    /*演示显示变量*/
    static uint8_t testCNT = 0;
    char dispBuff[100];

    /* 选择LCD第一层 */
    LCD_SelectLayer(0);

    /* 清屏，显示全黑 */
    LCD_Clear(LCD_COLOR_BLACK);
    /*设置字体颜色及字体的背景颜色(此处的背景不是指LCD的背景层！注意区分)*/
    LCD_SetColors(LCD_COLOR_WHITE,LCD_COLOR_BLACK);
    /*选择字体*/
    LCD_SetFont(&LCD_DEFAULT_FONT);

    LCD_DisplayStringLine(1, (uint8_t *) "BH 7.0 inch LCD para:");
    LCD_DisplayStringLine(2, (uint8_t *) "Image resolution:800x480 px");
    LCD_DisplayStringLine(3, (uint8_t *) "Touch pad:5 point touch supported");
    LCD_DisplayStringLine(4, (uint8_t *) "Use STM32-LTDC directed driver,");
    LCD_DisplayStringLine(5, (uint8_t *) "no need extern driver,RGB888,24bits data bus");
    LCD_DisplayStringLine(6, (uint8_t *) "Touch pad use IIC to communicate");
    //while(1)
    {
        testCNT++;
        memset(dispBuff, 0, 100);
        /*使用c标准库把变量转化成字符串*/
        sprintf(dispBuff, "Display value demo: testCount = %d ", testCNT);
        LCD_ClearLine(7);
        /*设置字体颜色及字体的背景颜色(此处的背景不是指LCD的背景层！注意区分)*/
        LCD_SetColors(LCD_COLOR_WHITE,LCD_COLOR_BLACK);
        /*然后显示该字符串即可，其它变量也是这样处理*/
        LCD_DisplayStringLine(7, (uint8_t *) dispBuff);


        /* 画直线 */
        LCD_SetTextColor(LCD_COLOR_BLUE);

        LCD_ClearLine(8);
        LCD_DisplayStringLine(8, (uint8_t *) "Draw line:");

        LCD_SetColors(LCD_COLOR_RED,LCD_COLOR_BLACK);
        LCD_DrawLine(50, 250, 750, 250);
        LCD_DrawLine(50, 300, 750, 300);

        LCD_SetColors(LCD_COLOR_GREEN,LCD_COLOR_BLACK);
        LCD_DrawLine(300, 250, 400, 400);
        LCD_DrawLine(600, 250, 600, 400);

        HAL_Delay(100);

        LCD_SetColors(LCD_COLOR_BLACK,LCD_COLOR_BLACK);
        LCD_FillRect(0, 200,LCD_PIXEL_WIDTH,LCD_PIXEL_HEIGHT - 200);


        /*画矩形*/
        LCD_SetTextColor(LCD_COLOR_BLUE);
        LCD_ClearLine(8);
        LCD_DisplayStringLine(8, (uint8_t *) "Draw Rect:");

        LCD_SetColors(LCD_COLOR_RED,LCD_COLOR_BLACK);
        LCD_DrawRect(200, 250, 200, 100);

        LCD_SetColors(LCD_COLOR_GREEN,LCD_COLOR_BLACK);
        LCD_DrawRect(350, 250, 200, 50);

        LCD_SetColors(LCD_COLOR_BLUE,LCD_COLOR_BLACK);
        LCD_DrawRect(200, 350, 50, 200);

        HAL_Delay(100);

        LCD_SetColors(LCD_COLOR_BLACK,LCD_COLOR_BLACK);
        LCD_FillRect(0, 200,LCD_PIXEL_WIDTH,LCD_PIXEL_HEIGHT - 200);


        /*填充矩形*/
        LCD_SetTextColor(LCD_COLOR_BLUE);
        LCD_ClearLine(8);
        LCD_DisplayStringLine(8, (uint8_t *) "Draw Full Rect:");

        LCD_SetColors(LCD_COLOR_RED,LCD_COLOR_BLACK);
        LCD_FillRect(200, 250, 200, 100);

        LCD_SetColors(LCD_COLOR_GREEN,LCD_COLOR_BLACK);
        LCD_FillRect(350, 250, 200, 50);

        LCD_SetColors(LCD_COLOR_BLUE,LCD_COLOR_BLACK);
        LCD_FillRect(200, 350, 50, 200);

        HAL_Delay(100);

        LCD_SetColors(LCD_COLOR_BLACK,LCD_COLOR_BLACK);
        LCD_FillRect(0, 200,LCD_PIXEL_WIDTH,LCD_PIXEL_HEIGHT - 200);

        /* 画圆 */
        LCD_SetTextColor(LCD_COLOR_BLUE);
        LCD_ClearLine(8);
        LCD_ClearLine(8);
        LCD_DisplayStringLine(8, (uint8_t *) "Draw circle:");

        LCD_SetColors(LCD_COLOR_RED,LCD_COLOR_RED);
        LCD_DrawCircle(200, 350, 50);

        LCD_SetColors(LCD_COLOR_GREEN,LCD_COLOR_GREEN);
        LCD_DrawCircle(350, 350, 75);

        HAL_Delay(100);

        LCD_SetColors(LCD_COLOR_BLACK,LCD_COLOR_BLACK);
        LCD_FillRect(0, 200,LCD_PIXEL_WIDTH,LCD_PIXEL_HEIGHT - 200);


        /*填充圆*/
        LCD_SetTextColor(LCD_COLOR_BLUE);
        LCD_ClearLine(8);
        LCD_DisplayStringLine(8, (uint8_t *) "Draw full circle:");

        LCD_SetColors(LCD_COLOR_RED,LCD_COLOR_BLACK);
        LCD_FillCircle(300, 350, 50);

        LCD_SetColors(LCD_COLOR_GREEN,LCD_COLOR_BLACK);
        LCD_FillCircle(450, 350, 75);

        HAL_Delay(100);

        LCD_SetColors(LCD_COLOR_BLACK,LCD_COLOR_BLACK);
        LCD_FillRect(0, 200,LCD_PIXEL_WIDTH,LCD_PIXEL_HEIGHT - 200);

        LCD_ClearLine(8);

        /*透明效果 前景层操作*/
        LCD_SetTextColor(LCD_COLOR_BLUE);
        LCD_ClearLine(8);
        LCD_DisplayStringLine(8, (uint8_t *) "Transparency effect:");

        /* 只在这一帧打开前景层 */
        LCD_SetLayerVisible(1, ENABLE);
        /*设置前景层不透明度*/
        LCD_SetTransparency(1, 128);

        /* 选择LCD第一层 */
        LCD_SelectLayer(1);

        /* 清屏，显示全黑 */
        LCD_Clear(LCD_COLOR_BLACK);
        /*在前景画一个红色圆*/
        LCD_SetColors(LCD_COLOR_RED,LCD_COLOR_TRANSPARENT);
        LCD_FillCircle(400, 350, 75);

        HAL_Delay(100);

        /*透明效果 背景层操作*/

        /* 选择LCD背景层 */
        LCD_SelectLayer(0);
        LCD_Clear(LCD_COLOR_BLACK);
        /* 前景层恢复全透明并关闭，后面的圆只画在第 0 层 */
        LCD_SetTransparency(1, 0);
        LCD_SetLayerVisible(1, DISABLE);


        /*在背景画一个绿色圆*/
        LCD_SetColors(LCD_COLOR_GREEN,LCD_COLOR_BLACK);
        LCD_FillCircle(450, 350, 75);

        /*在背景画一个蓝色圆*/
        LCD_SetColors(LCD_COLOR_BLUE,LCD_COLOR_BLACK);
        LCD_FillCircle(350, 350, 75);

        HAL_Delay(100);
        LCD_SetColors(LCD_COLOR_BLACK,LCD_COLOR_BLACK);
        LCD_FillRect(0, 200,LCD_PIXEL_WIDTH,LCD_PIXEL_HEIGHT - 200);
    }
}

/* USER CODE END 4 */

/* MPU Configuration */

void MPU_Config(void) {
    MPU_Region_InitTypeDef MPU_InitStruct = {0};

    /* Disables the MPU */
    HAL_MPU_Disable();

    /** Initializes and configures the Region and the memory to be protected
    */
    MPU_InitStruct.Enable = MPU_REGION_ENABLE;
    MPU_InitStruct.Number = MPU_REGION_NUMBER0;
    MPU_InitStruct.BaseAddress = 0x0;
    MPU_InitStruct.Size = MPU_REGION_SIZE_4GB;
    MPU_InitStruct.SubRegionDisable = 0x87;
    MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
    MPU_InitStruct.AccessPermission = MPU_REGION_NO_ACCESS;
    MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
    MPU_InitStruct.IsShareable = MPU_ACCESS_SHAREABLE;
    MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
    MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;
    HAL_MPU_ConfigRegion(&MPU_InitStruct);

    // Region1：SDRAM 0xD0000000 32MB
    MPU_InitStruct.Enable = MPU_REGION_ENABLE;
    MPU_InitStruct.Number = MPU_REGION_NUMBER1;
    MPU_InitStruct.BaseAddress = 0xD0000000;
    MPU_InitStruct.Size = MPU_REGION_SIZE_32MB;
    MPU_InitStruct.SubRegionDisable = 0x00;
    MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
    MPU_InitStruct.AccessPermission = MPU_REGION_FULL_ACCESS;
    MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
    MPU_InitStruct.IsShareable = MPU_ACCESS_NOT_SHAREABLE;
    MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
    MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;
    HAL_MPU_ConfigRegion(&MPU_InitStruct);
    /* Enables the MPU */
    HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void) {
    /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while (1) {
    }
    /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line) {
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
