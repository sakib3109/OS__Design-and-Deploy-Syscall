# System Initialization and Reboot Explained

This document provides detailed explanations of critical system initialization and reboot functions in DUOS.

---

## Table of Contents
1. [sys_reboot() - System Reset Function](#sys_reboot---system-reset-function)
2. [Serial Initialization Sequence](#serial-initialization-sequence)
3. [Hardware Details](#hardware-details)

---

## sys_reboot() - System Reset Function

### Overview
`sys_reboot()` performs a complete system reset of the STM32F446RE microcontroller by writing to the ARM Cortex-M4 System Control Block (SCB) registers.

### Function Code
```c
void sys_reboot(void)
{
    // Disable interrupts
    INTERRUPT_DISABLE();

    // Trigger system reset via SCB->AIRCR register
    // Write VECTKEY (0x5FA) and set SYSRESETREQ bit
    SCB->AIRCR = (0x5FA << 16) | (1 << 2);

    // Data synchronization barrier
    __DSB();

    // Wait for reset (should not reach here)
    while (1)
    {
        __NOP();
    }
}
```

### Line-by-Line Explanation

#### 1. `INTERRUPT_DISABLE();`
- **Purpose**: Disables all maskable interrupts globally
- **Effect**: Sets the PRIMASK register, preventing any interrupt handlers from executing
- **Why**: Ensures a clean shutdown without interruption during the reset sequence
- **Hardware**: Uses `CPSID i` (ARM assembly: Change Processor State - Interrupt Disable)

#### 2. `SCB->AIRCR = (0x5FA << 16) | (1 << 2);`
This is the actual reset trigger. Let's break it down:

**SCB->AIRCR**: Application Interrupt and Reset Control Register
- Address: `0xE000ED0C`
- 32-bit register controlling interrupt priority grouping and system reset

**VECTKEY (0x5FA << 16)**: Write Protection Key
- Bits [31:16] must be `0x05FA` for any write to AIRCR to take effect
- This is a safety mechanism to prevent accidental resets
- Without this key, the write is ignored
- Value: `0x05FA0000`

**SYSRESETREQ (1 << 2)**: System Reset Request bit
- Bit 2 of AIRCR
- When set to 1, requests a system reset
- Value: `0x00000004`

**Combined value**: `0x05FA0004`

**Hardware Effect**:
- The Cortex-M4 core asserts a reset signal to the entire system
- All registers (except debug registers) are reset to their default values
- The CPU re-fetches the initial stack pointer from address `0x00000000`
- The CPU re-fetches the reset vector from address `0x00000004`
- Execution restarts from `Reset_Handler` in `stm32_startup.c`

#### 3. `__DSB();`
**Data Synchronization Barrier**
- **Purpose**: Ensures the AIRCR write completes before proceeding
- **Effect**: Blocks instruction execution until all memory writes before this point are completed
- **Why needed**: The reset might take a few clock cycles to propagate; DSB ensures the write isn't sitting in a write buffer
- **ARM instruction**: `dsb` (Data Synchronization Barrier)

#### 4. `while (1) { __NOP(); }`
**Infinite wait loop with No Operation**
- **Purpose**: Prevents the CPU from executing random code while waiting for reset
- **Effect**: CPU executes harmless NOP instructions in a tight loop
- **Why needed**: The reset might take 1-10 microseconds to actually occur; this prevents undefined behavior
- **Should never exit**: If this loop exits, something is seriously wrong (bad AIRCR write, debugger interference)

---

## Serial Initialization Sequence

### Overview
DUOS initializes two USART peripherals during system startup:
- **USART2** (`huart2`): Primary console (stdin/stdout)
- **USART6** (`huart6`): Secondary serial port

The initialization happens in `__sys_init()` located in `kern/lib/kern/sys_init.c`.

### Initialization Code
```c
SerialLin2_init(__CONSOLE, 0);
SerialLin6_init(&huart6, 0);
Ringbuf_init(__CONSOLE);
Ringbuf_init(&huart6);
```

### Function Breakdown

---

### 1. `SerialLin2_init(__CONSOLE, 0);`

**Purpose**: Initialize USART2 hardware peripheral

**Parameters**:
- `__CONSOLE`: Pointer to `UART_HandleTypeDef huart2` (defined as `&huart2` in `system_config.h`)
- `0`: Baud rate selector (0 typically means default/9600 or configured value)

**What it does** (from `kern/lib/kern/serial_lin.c`):
1. **Configures GPIO pins** for USART2:
   - TX pin: PA2 (Alternate Function AF7)
   - RX pin: PA3 (Alternate Function AF7)
   - Sets pins to alternate function mode with pull-up resistors
   
2. **Enables peripheral clocks**:
   - `RCC->APB1ENR |= RCC_APB1ENR_USART2EN;` - Enable USART2 clock
   - USART2 is on APB1 bus (typically 45 MHz on STM32F446RE)

3. **Configures USART2 registers**:
   - Sets baud rate (divider calculation based on APB1 clock)
   - Enables transmitter (TE bit) and receiver (RE bit)
   - Sets 8-bit data, 1 stop bit, no parity (typical)
   - Enables USART (`UE` bit in CR1)

4. **Enables USART2 interrupt** in NVIC:
   - `NVIC_EnableIRQ(USART2_IRQn);`
   - Priority set according to system configuration
   - ISR handler: `USART2_Handler()` in vector table

**Result**: USART2 hardware is ready to transmit/receive, interrupts enabled

---

### 2. `SerialLin6_init(&huart6, 0);`

**Purpose**: Initialize USART6 hardware peripheral

**Parameters**:
- `&huart6`: Pointer to `UART_HandleTypeDef huart6`
- `0`: Baud rate selector

**What it does** (from `kern/lib/kern/serial_lin.c`):
1. **Configures GPIO pins** for USART6:
   - TX pin: PC6 (Alternate Function AF8)
   - RX pin: PC7 (Alternate Function AF8)
   - Sets pins to alternate function mode with pull-up resistors

2. **Enables peripheral clocks**:
   - `RCC->APB2ENR |= RCC_APB2ENR_USART6EN;` - Enable USART6 clock
   - USART6 is on APB2 bus (typically 90 MHz on STM32F446RE)

3. **Configures USART6 registers**: Same as USART2

4. **Enables USART6 interrupt** in NVIC:
   - `NVIC_EnableIRQ(USART6_IRQn);`
   - ISR handler: `USART6_Handler()` in vector table

**Result**: USART6 hardware is ready to transmit/receive, interrupts enabled

---

### 3. `Ringbuf_init(__CONSOLE);`

**Purpose**: Initialize interrupt-driven ring buffers for USART2

**Parameter**: `__CONSOLE` (pointer to `huart2`)

**What it does** (from `kern/lib/UsartRingBuffer.c`):

1. **Allocates ring buffer memory**:
   ```c
   static uint8_t rx_buffer_2[Rx_Buf_Size];
   static uint8_t tx_buffer_2[Tx_Buf_Size];
   static ring_buffer rx_ring_2 = {{0}, 0, 0};
   static ring_buffer tx_ring_2 = {{0}, 0, 0};
   ```
   - `Rx_Buf_Size` and `Tx_Buf_Size` typically 256-1024 bytes
   - Separate buffers for receive and transmit

2. **Initializes ring buffer structure**:
   ```c
   rx_ring_2.head = 0;
   rx_ring_2.tail = 0;
   tx_ring_2.head = 0;
   tx_ring_2.tail = 0;
   ```
   - Empty buffer: `head == tail`
   - `head`: write index (producer)
   - `tail`: read index (consumer)

3. **Links buffers to UART handle**:
   ```c
   uart->pRxBuffPtr = &rx_ring_2;
   uart->pTxBuffPtr = &tx_ring_2;
   ```

4. **Enables USART interrupts**:
   ```c
   __UART_ENABLE_IT(uart, UART_IT_RXNE);  // RX Not Empty interrupt
   __UART_ENABLE_IT(uart, UART_IT_ERR);   // Error interrupt
   ```
   - Sets RXNEIE bit in USART_CR1 (enables RX interrupt)
   - Sets EIE bit in USART_CR3 (enables error interrupts)
   - **Note**: TX interrupt (TXE) is NOT enabled yet - it's enabled on-demand when data is written

**Result**: 
- Ring buffers allocated and initialized
- RX interrupt enabled (will call `USART2_Handler` → `Uart_isr` when data arrives)
- TX interrupt disabled (will be enabled by `Uart_write()` when needed)

---

### 4. `Ringbuf_init(&huart6);`

**Purpose**: Initialize interrupt-driven ring buffers for USART6

**Same as above, but for USART6**:
- Allocates separate `rx_buffer_6` and `tx_buffer_6`
- Links to `huart6` handle
- Enables RXNE and error interrupts

---

## Hardware Details

### Interrupt Flow for USART2

1. **Byte arrives at RX pin (PA3)**
   - USART2 hardware shifts it into shift register
   - RXNE flag set in USART_SR register
   - NVIC triggers `USART2_IRQn` interrupt

2. **CPU jumps to `USART2_Handler()`** (in `serial_lin.c`)
   ```c
   void USART2_Handler(void)
   {
       Uart_isr(&huart2);
   }
   ```

3. **`Uart_isr()` handles the interrupt** (in `UsartRingBuffer.c`)
   ```c
   if (isrflags & UART_FLAG_RXNE)  // RX data available
   {
       uint8_t c = (uint8_t)(huart->Instance->DR);  // Read data register
       store_char(c, huart->pRxBuffPtr);            // Store in ring buffer
   }
   ```

4. **`store_char()` adds byte to ring buffer**
   ```c
   void store_char(unsigned char c, ring_buffer *buffer)
   {
       int i = (buffer->head + 1) % Rx_Buf_Size;
       if (i != buffer->tail) {  // Buffer not full
           buffer->buffer[buffer->head] = c;
           buffer->head = i;
       }
       // If full, drop the byte (no error reported)
   }
   ```

5. **Application reads via `sys_read()` or `Uart_read()`**
   - Extracts bytes from `tail` index
   - Increments `tail` (wraps around at buffer size)

---

### Interrupt Flow for USART2 Transmit

1. **Application calls `sys_write()` → `Uart_write(c, __CONSOLE)`**

2. **`Uart_write()` stores byte in TX ring buffer**
   ```c
   int i = (uart->pTxBuffPtr->head + 1) % Tx_Buf_Size;
   while (i == uart->pTxBuffPtr->tail);  // Wait if buffer full (BLOCKING!)
   
   uart->pTxBuffPtr->buffer[uart->pTxBuffPtr->head] = c;
   uart->pTxBuffPtr->head = i;
   
   __UART_ENABLE_IT(uart, UART_IT_TXE);  // Enable TX Empty interrupt
   ```

3. **USART2 hardware has empty TX shift register**
   - TXE flag set in USART_SR
   - NVIC triggers `USART2_IRQn` interrupt

4. **`Uart_isr()` handles TX interrupt**
   ```c
   if ((isrflags & UART_FLAG_TXE) && (cr1its & USART_CR1_TXEIE))
   {
       if (huart->pTxBuffPtr->head != huart->pTxBuffPtr->tail)
       {
           // Buffer not empty - send next byte
           uint8_t c = huart->pTxBuffPtr->buffer[huart->pTxBuffPtr->tail];
           huart->pTxBuffPtr->tail = (huart->pTxBuffPtr->tail + 1) % Tx_Buf_Size;
           huart->Instance->DR = c;  // Write to data register
       }
       else
       {
           // Buffer empty - disable TX interrupt
           __UART_DISABLE_IT(huart, UART_IT_TXE);
       }
   }
   ```

---

## Initialization Order and Why It Matters

The correct order in `__sys_init()` is crucial:

```c
// 1. Hardware initialization
SerialLin2_init(__CONSOLE, 0);   // Configure GPIO, USART registers, enable NVIC
SerialLin6_init(&huart6, 0);     // Configure GPIO, USART registers, enable NVIC

// 2. Buffer and interrupt setup
Ringbuf_init(__CONSOLE);         // Allocate buffers, enable RX interrupt
Ringbuf_init(&huart6);           // Allocate buffers, enable RX interrupt

// 3. Now safe to use kprintf() and other UART functions
syscall_init();
kprintf("DUOS booting...\n");
```

**Why this order?**
1. **SerialLinX_init first**: Must configure hardware before enabling interrupts
2. **Ringbuf_init second**: Links buffers to UART handle and enables RX interrupt
3. **If reversed**: Interrupt could fire before buffer is linked → crash (null pointer dereference)

**Known Issue**: 
- After `Ringbuf_init()`, TX interrupt is still disabled
- First call to `Uart_write()` enables it, but if TX never fires, data sits in buffer
- **Workaround**: Early boot uses polling `noIntSendString()` to bypass this issue

---

## Common Pitfalls

### 1. TX Deadlock
```c
while (i == uart->pTxBuffPtr->tail);  // BLOCKS if buffer full AND TX interrupt not firing
```
- If TX interrupt never starts, this busy-waits forever
- Solution: Manual kick (write first byte to DR), or use polling for critical early prints

### 2. Buffer Overflow (RX)
- If application doesn't read fast enough, `store_char()` silently drops bytes
- No error indication to application
- Solution: Monitor buffer usage, increase buffer size, or use flow control

### 3. Interrupt Priority Issues
- If USART interrupt priority is too low, high-priority handlers can starve it
- Could cause RX buffer overflow or TX stalls
- Solution: Set USART priority appropriately (typically medium priority)

### 4. Clock Configuration
- USART2 uses APB1 clock, USART6 uses APB2 clock
- If system clock misconfigured, baud rate will be wrong
- Symptom: Garbage characters on serial terminal
- Solution: Verify clock tree matches baud rate calculation

---

## Summary

### sys_reboot()
- Disables interrupts for clean shutdown
- Writes magic key (0x5FA) + SYSRESETREQ to SCB->AIRCR
- Uses DSB barrier to ensure write completes
- Waits in NOP loop for hardware reset to occur
- System restarts from Reset_Handler

### Serial Initialization
1. **SerialLin2_init/SerialLin6_init**: Configure GPIO, USART hardware, enable NVIC
2. **Ringbuf_init**: Allocate buffers, link to UART handle, enable RX interrupts
3. **Order matters**: Hardware first, then buffers/interrupts
4. **TX starts on-demand**: First write to buffer enables TXE interrupt

### Interrupt-Driven I/O
- **RX**: Always enabled, fills ring buffer automatically
- **TX**: Enabled on first write, disabled when buffer empty
- **ISR**: Single handler (`Uart_isr`) for both RX and TX events
- **Application**: Reads from RX buffer tail, writes to TX buffer head

---

## References

- ARM Cortex-M4 Technical Reference Manual (SCB, AIRCR, DSB)
- STM32F446RE Reference Manual (USART registers, RCC, GPIO)
- DUOS source files:
  - `kern/syscall/syscall.c` (sys_reboot)
  - `kern/lib/kern/serial_lin.c` (SerialLinX_init, USART handlers)
  - `kern/lib/UsartRingBuffer.c` (Ringbuf_init, Uart_isr, ring buffer logic)
  - `kern/arch/stm32f446re/sys_lib/stm32_startup.c` (vector table, Reset_Handler)

