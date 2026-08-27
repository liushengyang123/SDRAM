#include "bsp_sdram.h"
#include "stm32h7xx_hal.h"
#include "main.h"

static FMC_SDRAM_CommandTypeDef Command;
SDRAM_HandleTypeDef hsdram1;
#define sdramHandle hsdram1

static void SDRAM_delay(__IO uint32_t nCount) {
    __IO uint32_t index = 0;
    for (index = (100000 * nCount); index != 0; index--) {
    }
}

static void SDRAM_GPIO_Config(void) {
    GPIO_InitTypeDef GPIO_InitStructure;

    FMC_A0_GPIO_CLK();
    FMC_A1_GPIO_CLK();
    FMC_A2_GPIO_CLK();
    FMC_A3_GPIO_CLK();
    FMC_A4_GPIO_CLK();
    FMC_A5_GPIO_CLK();
    FMC_A6_GPIO_CLK();
    FMC_A7_GPIO_CLK();
    FMC_A8_GPIO_CLK();
    FMC_A9_GPIO_CLK();
    FMC_A10_GPIO_CLK();
    FMC_A11_GPIO_CLK();
    FMC_A12_GPIO_CLK();

    FMC_D0_GPIO_CLK();
    FMC_D1_GPIO_CLK();
    FMC_D2_GPIO_CLK();
    FMC_D3_GPIO_CLK();
    FMC_D4_GPIO_CLK();
    FMC_D5_GPIO_CLK();
    FMC_D6_GPIO_CLK();
    FMC_D7_GPIO_CLK();
    FMC_D8_GPIO_CLK();
    FMC_D9_GPIO_CLK();
    FMC_D10_GPIO_CLK();
    FMC_D11_GPIO_CLK();
    FMC_D12_GPIO_CLK();
    FMC_D13_GPIO_CLK();
    FMC_D14_GPIO_CLK();
    FMC_D15_GPIO_CLK();

    FMC_CS_GPIO_CLK();
    FMC_BA0_GPIO_CLK();
    FMC_BA1_GPIO_CLK();
    FMC_WE_GPIO_CLK();
    FMC_RAS_GPIO_CLK();
    FMC_CAS_GPIO_CLK();
    FMC_CLK_GPIO_CLK();
    FMC_CKE_GPIO_CLK();
    FMC_UDQM_GPIO_CLK();
    FMC_LDQM_GPIO_CLK();

    GPIO_InitStructure.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStructure.Pull = GPIO_PULLUP;
    GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStructure.Alternate = GPIO_AF12_FMC;

    GPIO_InitStructure.Pin = FMC_A0_GPIO_PIN;
    HAL_GPIO_Init(FMC_A0_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_A1_GPIO_PIN;
    HAL_GPIO_Init(FMC_A1_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_A2_GPIO_PIN;
    HAL_GPIO_Init(FMC_A2_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_A3_GPIO_PIN;
    HAL_GPIO_Init(FMC_A3_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_A4_GPIO_PIN;
    HAL_GPIO_Init(FMC_A4_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_A5_GPIO_PIN;
    HAL_GPIO_Init(FMC_A5_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_A6_GPIO_PIN;
    HAL_GPIO_Init(FMC_A6_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_A7_GPIO_PIN;
    HAL_GPIO_Init(FMC_A7_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_A8_GPIO_PIN;
    HAL_GPIO_Init(FMC_A8_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_A9_GPIO_PIN;
    HAL_GPIO_Init(FMC_A9_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_A10_GPIO_PIN;
    HAL_GPIO_Init(FMC_A10_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_A11_GPIO_PIN;
    HAL_GPIO_Init(FMC_A11_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_A12_GPIO_PIN;
    HAL_GPIO_Init(FMC_A12_GPIO_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.Pin = FMC_D0_GPIO_PIN;
    HAL_GPIO_Init(FMC_D0_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_D1_GPIO_PIN;
    HAL_GPIO_Init(FMC_D1_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_D2_GPIO_PIN;
    HAL_GPIO_Init(FMC_D2_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_D3_GPIO_PIN;
    HAL_GPIO_Init(FMC_D3_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_D4_GPIO_PIN;
    HAL_GPIO_Init(FMC_D4_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_D5_GPIO_PIN;
    HAL_GPIO_Init(FMC_D5_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_D6_GPIO_PIN;
    HAL_GPIO_Init(FMC_D6_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_D7_GPIO_PIN;
    HAL_GPIO_Init(FMC_D7_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_D8_GPIO_PIN;
    HAL_GPIO_Init(FMC_D8_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_D9_GPIO_PIN;
    HAL_GPIO_Init(FMC_D9_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_D10_GPIO_PIN;
    HAL_GPIO_Init(FMC_D10_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_D11_GPIO_PIN;
    HAL_GPIO_Init(FMC_D11_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_D12_GPIO_PIN;
    HAL_GPIO_Init(FMC_D12_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_D13_GPIO_PIN;
    HAL_GPIO_Init(FMC_D13_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_D14_GPIO_PIN;
    HAL_GPIO_Init(FMC_D14_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_D15_GPIO_PIN;
    HAL_GPIO_Init(FMC_D15_GPIO_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.Pin = FMC_CS_GPIO_PIN;
    HAL_GPIO_Init(FMC_CS_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_BA0_GPIO_PIN;
    HAL_GPIO_Init(FMC_BA0_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_BA1_GPIO_PIN;
    HAL_GPIO_Init(FMC_BA1_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_WE_GPIO_PIN;
    HAL_GPIO_Init(FMC_WE_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_RAS_GPIO_PIN;
    HAL_GPIO_Init(FMC_RAS_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_CAS_GPIO_PIN;
    HAL_GPIO_Init(FMC_CAS_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_CLK_GPIO_PIN;
    HAL_GPIO_Init(FMC_CLK_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_CKE_GPIO_PIN;
    HAL_GPIO_Init(FMC_CKE_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_UDQM_GPIO_PIN;
    HAL_GPIO_Init(FMC_UDQM_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.Pin = FMC_LDQM_GPIO_PIN;
    HAL_GPIO_Init(FMC_LDQM_GPIO_PORT, &GPIO_InitStructure);
}

static void SDRAM_InitSequence(SDRAM_HandleTypeDef *hsdram) {
    Command.CommandMode = FMC_SDRAM_CMD_CLK_ENABLE;
    Command.CommandTarget = FMC_COMMAND_TARGET_BANK;
    Command.AutoRefreshNumber = 1;
    Command.ModeRegisterDefinition = 0;
    if (HAL_SDRAM_SendCommand(hsdram, &Command, SDRAM_TIMEOUT) != HAL_OK) {
        Error_Handler();
    }
    HAL_Delay(1);

    Command.CommandMode = FMC_SDRAM_CMD_PALL;
    Command.CommandTarget = FMC_COMMAND_TARGET_BANK;
    Command.AutoRefreshNumber = 1;
    Command.ModeRegisterDefinition = 0;
    if (HAL_SDRAM_SendCommand(hsdram, &Command, SDRAM_TIMEOUT) != HAL_OK) {
        Error_Handler();
    }

    Command.CommandMode = FMC_SDRAM_CMD_AUTOREFRESH_MODE;
    Command.CommandTarget = FMC_COMMAND_TARGET_BANK;
    Command.AutoRefreshNumber = 4;
    Command.ModeRegisterDefinition = 0;
    if (HAL_SDRAM_SendCommand(hsdram, &Command, SDRAM_TIMEOUT) != HAL_OK) {
        Error_Handler();
    }

    uint32_t mode_reg = SDRAM_MODEREG_BURST_LENGTH_1 |
                        SDRAM_MODEREG_BURST_TYPE_SEQUENTIAL |
                        SDRAM_MODEREG_CAS_LATENCY_3 |
                        SDRAM_MODEREG_OPERATING_MODE_STANDARD |
                        SDRAM_MODEREG_WRITEBURST_MODE_SINGLE;
    Command.CommandMode = FMC_SDRAM_CMD_LOAD_MODE;
    Command.CommandTarget = FMC_COMMAND_TARGET_BANK;
    Command.AutoRefreshNumber = 1;
    Command.ModeRegisterDefinition = mode_reg;
    if (HAL_SDRAM_SendCommand(hsdram, &Command, SDRAM_TIMEOUT) != HAL_OK) {
        Error_Handler();
    }

    if (HAL_SDRAM_ProgramRefreshRate(hsdram, 917) != HAL_OK) {
        Error_Handler();
    }
}

void SDRAM_Init(void) {
    FMC_SDRAM_TimingTypeDef SdramTiming = {0};
    SDRAM_GPIO_Config();
    __HAL_RCC_FMC_CLK_ENABLE();

    hsdram1.Instance = FMC_SDRAM_DEVICE;
    hsdram1.Init.SDBank = FMC_SDRAM_BANK2;
    hsdram1.Init.ColumnBitsNumber = FMC_SDRAM_COLUMN_BITS_NUM_9;
    hsdram1.Init.RowBitsNumber = FMC_SDRAM_ROW_BITS_NUM_13;
    hsdram1.Init.MemoryDataWidth = SDRAM_MEMORY_WIDTH;
    hsdram1.Init.InternalBankNumber = FMC_SDRAM_INTERN_BANKS_NUM_4;
    hsdram1.Init.CASLatency = FMC_SDRAM_CAS_LATENCY_3;
    hsdram1.Init.WriteProtection = FMC_SDRAM_WRITE_PROTECTION_DISABLE;
    hsdram1.Init.SDClockPeriod = FMC_SDRAM_CLOCK_PERIOD_2;
    hsdram1.Init.ReadBurst = FMC_SDRAM_RBURST_ENABLE;
    hsdram1.Init.ReadPipeDelay = FMC_SDRAM_RPIPE_DELAY_1;

    SdramTiming.LoadToActiveDelay = 2;
    SdramTiming.ExitSelfRefreshDelay = 8;
    SdramTiming.SelfRefreshTime = 5;
    SdramTiming.RowCycleDelay = 8;
    SdramTiming.WriteRecoveryTime = 2;
    SdramTiming.RPDelay = 2;
    SdramTiming.RCDDelay = 2;

    if (HAL_SDRAM_Init(&hsdram1, &SdramTiming) != HAL_OK) {
        Error_Handler();
    }
    SDRAM_InitSequence(&hsdram1);
}
