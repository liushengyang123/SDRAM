###   STM32 单片机 / ARM 嵌入式项目：必须配 arm-toolchain.cmake，这是交叉编译刚需；

# 清空系统默认编译参数，屏蔽Mac -arch 参数
set(CMAKE_C_FLAGS "" CACHE STRING "C Flags" FORCE)
set(CMAKE_CXX_FLAGS "" CACHE STRING "CXX Flags" FORCE)
set(CMAKE_ASM_FLAGS "" CACHE STRING "ASM Flags" FORCE)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR ARM)

# ARM交叉编译器路径
set(TOOLCHAIN_ROOT "/Users/liuyang/arm-gnu-toolchain-13.2.Rel1-darwin-arm64-arm-none-eabi/bin")
set(CMAKE_C_COMPILER ${TOOLCHAIN_ROOT}/arm-none-eabi-gcc)
set(CMAKE_CXX_COMPILER ${TOOLCHAIN_ROOT}/arm-none-eabi-g++)
set(CMAKE_ASM_COMPILER ${TOOLCHAIN_ROOT}/arm-none-eabi-gcc)
set(CMAKE_AR ${TOOLCHAIN_ROOT}/arm-none-eabi-ar)
set(CMAKE_OBJCOPY ${TOOLCHAIN_ROOT}/arm-none-eabi-objcopy)
set(CMAKE_OBJDUMP ${TOOLCHAIN_ROOT}/arm-none-eabi-objdump)

# 禁用主机链接器，仅静态库测试
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# ===== 新增 Cortex-M7 内核参数 =====
set(CPU_FLAGS "-mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${CPU_FLAGS}" CACHE STRING "" FORCE)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${CPU_FLAGS}" CACHE STRING "" FORCE)
set(CMAKE_ASM_FLAGS "${CMAKE_ASM_FLAGS} ${CPU_FLAGS}" CACHE STRING "" FORCE)
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${CPU_FLAGS}" CACHE STRING "" FORCE)