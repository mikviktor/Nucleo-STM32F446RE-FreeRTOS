/**
 * @file uart_debug.h
 * @brief Функции для вывода отладочной информации через UART
 * 
 * Содержит удобные функции для отправки текстовой информации
 * через USART2 на скорости 115200 бод.
 * 
 * @author mikviktor
 * @date 2026-06-07
 */

#ifndef INC_UART_DEBUG_H_
#define INC_UART_DEBUG_H_

#include "main.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

/* ==================== Определения ==================== */

/**
 * @def DEBUG_UART_TIMEOUT
 * @brief Timeout для UART операций (миллисекунды)
 */
#define DEBUG_UART_TIMEOUT          100

/**
 * @def DEBUG_BUFFER_SIZE
 * @brief Размер буфера для форматирования строк
 */
#define DEBUG_BUFFER_SIZE           256

/* ==================== Функции вывода ==================== */

/**
 * @brief Инициализация UART для отладки
 * 
 * @details
 * Проверяет доступность UART и готовит его к работе.
 * Должна быть вызвана один раз при запуске приложения.
 * 
 * @param huart Указатель на структуру UART_HandleTypeDef
 * @return HAL_OK если инициализация успешна, иначе HAL_ERROR
 * 
 * @example
 * @code
 * DEBUG_Init(&huart2);
 * @endcode
 */
HAL_StatusTypeDef DEBUG_Init(UART_HandleTypeDef *huart);

/**
 * @brief Отправка строки через UART
 * 
 * @details
 * Отправляет текстовую строку в UART (обычно заканчивается на "\r\n").
 * Функция блокирующая, ждёт завершения передачи.
 * 
 * @param str Указатель на строку для отправки (NUL-terminated)
 * 
 * @return HAL_OK если отправка успешна, иначе HAL_ERROR или HAL_TIMEOUT
 * 
 * @example
 * @code
 * DEBUG_SendString("Hello, World!\r\n");
 * @endcode
 */
HAL_StatusTypeDef DEBUG_SendString(const char *str);

/**
 * @brief Отправка форматированной строки через UART (как printf)
 * 
 * @details
 * Форматирует строку как printf и отправляет в UART.
 * Поддерживает следующие форматы:
 * - %d - целое число (int)
 * - %u - целое число без знака (unsigned int)
 * - %x, %X - шестнадцатеричное число
 * - %f - число с плавающей точкой (float)
 * - %s - строка
 * - %c - один символ
 * - %% - символ '%'
 * 
 * @param format Строка форматирования (как в printf)
 * @param ... Переменное количество аргументов
 * 
 * @return HAL_OK если отправка успешна, иначе HAL_ERROR или HAL_TIMEOUT
 * 
 * @note Максимальная длина форматированной строки - DEBUG_BUFFER_SIZE
 * 
 * @example
 * @code
 * int value = 42;
 * float voltage = 1.65f;
 * DEBUG_Printf("Value: %d, Voltage: %.2f V\r\n", value, voltage);
 * @endcode
 */
HAL_StatusTypeDef DEBUG_Printf(const char *format, ...);

/**
 * @brief Отправка данных через UART
 * 
 * @details
 * Отправляет блок данных (не обязательно текст) через UART.
 * 
 * @param data Указатель на данные для отправки
 * @param size Размер данных в байтах
 * 
 * @return HAL_OK если отправка успешна, иначе HAL_ERROR или HAL_TIMEOUT
 */
HAL_StatusTypeDef DEBUG_SendData(const uint8_t *data, uint16_t size);

/**
 * @brief Отправка одного символа через UART
 * 
 * @param ch Символ для отправки
 * @return HAL_OK если отправка успешна, иначе HAL_ERROR или HAL_TIMEOUT
 */
HAL_StatusTypeDef DEBUG_SendChar(char ch);

/**
 * @brief Вывод новой строки (CR+LF)
 * 
 * @return HAL_OK если отправка успешна, иначе HAL_ERROR или HAL_TIMEOUT
 */
HAL_StatusTypeDef DEBUG_SendNewLine(void);

/* ==================== Функции приёма ==================== */

/**
 * @brief Получение одного символа из UART (блокирующая операция)
 * 
 * @details
 * Ждёт поступления одного символа из UART.
 * Может заблокировать выполнение на DEBUG_UART_TIMEOUT миллисекунд.
 * 
 * @param ch Указатель на переменную для сохранения символа
 * 
 * @return HAL_OK если символ получен, иначе HAL_ERROR или HAL_TIMEOUT
 */
HAL_StatusTypeDef DEBUG_GetChar(char *ch);

/**
 * @brief Получение строки из UART (блокирующая операция)
 * 
 * @details
 * Ждёт поступления строки из UART (заканчивается на '\r' или '\n').
 * Может заблокировать выполнение.
 * 
 * @param str Буфер для сохранения строки
 * @param len Максимальная длина строки (включая NUL-terminator)
 * 
 * @return HAL_OK если строка получена, иначе HAL_ERROR или HAL_TIMEOUT
 * 
 * @note Символы '\r' и '\n' в конце строки удаляются
 */
HAL_StatusTypeDef DEBUG_GetString(char *str, uint16_t len);

/* ==================== Служебные функции ==================== */

/**
 * @brief Вывод информации о системе
 * 
 * @details
 * Выводит полную информацию о системе:
 * - Частота CPU
 * - Размер SRAM
 * - Размер Flash
 * - Версия FreeRTOS
 * - Свободная память в Heap
 */
void DEBUG_PrintSystemInfo(void);

/**
 * @brief Вывод информации о задачах FreeRTOS
 * 
 * @details
 * Выводит список всех созданных задач с информацией:
 * - Имя задачи
 * - Состояние
 * - Приоритет
 * - Использование Heap
 */
void DEBUG_PrintTaskInfo(void);

/**
 * @brief Тестирование UART
 * 
 * @details
 * Отправляет тестовую строку и ожидает эхо-ответа.
 * Используется для проверки работоспособности UART.
 * 
 * @return HAL_OK если тест пройден успешно, иначе HAL_ERROR
 */
HAL_StatusTypeDef DEBUG_Test(void);

#endif /* INC_UART_DEBUG_H_ */
