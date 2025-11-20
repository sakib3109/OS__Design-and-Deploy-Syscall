/*
 * Copyright (c) 2022
 * Computer Science and Engineering, University of Dhaka
 * Credit: CSE Batch 25 (starter) and Prof. Mosaddek Tushar
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE UNIVERSITY AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE UNIVERSITY OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */
#include "syscall.h"
#include "syscall_def.h"
#include <string.h>
#include <errno.h>
#include <errmsg.h>
#include <types.h>
#include <kunistd.h>
#include <UsartRingBuffer.h>
#include <system_config.h>
#include <cm4.h>
#include <kmain.h>
#include <kstdio.h>

// Global variables for process management
static TCB_TypeDef tasks[MAX_TASKS];
static uint16_t current_task_id = 1000;
static uint16_t current_task_index = 0;

#define UART_TX_READY (1U << 7)
#define UART_RX_READY (1U << 5)
#define UART_BASE 0x40004400U
#define UART_SR   (*(volatile uint32_t*)(UART_BASE + 0x00))
#define UART_DR   (*(volatile uint32_t*)(UART_BASE + 0x04))

// Helper to check privilege level
static inline uint32_t get_privilege_level(void) {
    uint32_t control;
    __asm volatile ("mrs %0, control\n\t" : "=r" (control));
    return (control & 0x1); // 0=privileged, 1=unprivileged
}

static inline void up_to_privileged_mode(void) {
    __asm volatile (
        "mrs r0, control\n\t"        // Read CONTROL register
        "bic r0, r0, #1\n\t"         // Clear bit 0 (nPRIV=0) to enter privileged mode
        "msr control, r0\n\t"        // Write back to CONTROL
        "isb\n\t"                     // Instruction sync barrier
        ::: "r0", "memory"
    );
}

/*
 * Simple syscall dispatcher - called directly from SVC handler
 */
uint32_t simple_syscall_dispatch(uint32_t syscall_num, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    switch (syscall_num)
    {
    case SYS_getpid:
        return (uint32_t)sys_getpid();

    case SYS___time:
        return (uint32_t)sys_time();

    case SYS_write:
        return (uint32_t)sys_write((int)arg1, (const char *)arg2, (uint32_t)arg3);

    case SYS_read:
        return (uint32_t)sys_read((int)arg1, (char *)arg2, (uint32_t)arg3);

    case SYS_yield:
        sys_yield();
        return 0;

    case SYS_reboot:
        sys_reboot();
        return 0; // Should not reach here

    case SYS__exit:
        sys_exit();
        return 0; // Should not reach here

    default:
        return 0xFFFFFFFF; // Invalid syscall
    }
}

/*
 * Initialize the syscall system and task control blocks
 */
void syscall_init(void)
{
    // Initialize all task control blocks
    for (int i = 0; i < MAX_TASKS; i++)
    {
        tasks[i].magic_number = 0xFECABAA0;
        tasks[i].task_id = 0;
        tasks[i].psp = NULL;
        tasks[i].status = TASK_BLOCKED_STATE;
        tasks[i].execution_time = 0;
        tasks[i].waiting_time = 0;
        tasks[i].digital_sinature = 0x00000001;
    }

    // Initialize the first task (kernel/idle task)
    tasks[0].task_id = current_task_id;
    tasks[0].status = TASK_READY_STATE;
    current_task_index = 0;
    kprintf("Task created");
}

/*
 * SVC_Handler_C - C portion of SVC handler
 * Extracts syscall number and arguments from stack, then calls syscall_dispatch
 */
// uint32_t SVC_Handler_C(uint32_t *svc_args)
// {
//     // ARM Cortex-M4 exception stack frame:
//     // svc_args[0] = R0 (syscall number)
//     // svc_args[1] = R1 (arg1)
//     // svc_args[2] = R2 (arg2)
//     // svc_args[3] = R3 (arg3)
//     // svc_args[4] = R12
//     // svc_args[5] = LR
//     // svc_args[6] = PC
//     // svc_args[7] = xPSR

//     uint32_t syscall_id = svc_args[0];
//     uint32_t args[3] = {svc_args[1], svc_args[2], svc_args[3]};

//     // Call the syscall dispatcher
//     uint32_t result = syscall_dispatch(syscall_id, args);

//     // Store result in R0 of the stack frame for return to caller
//     svc_args[0] = result;

//     return result;
// }

// uint32_t syscall_dispatch(uint32_t svc_number, uint32_t *args)
// {
//     switch (svc_number) {

//         case SYS__exit:
//             sys_exit();
//             return 0;

//         case SYS_getpid:
//             return (uint32_t) sys_getpid();

//         case SYS_read:
//             return (uint32_t) sys_read((int)args[0],
//                                        (char*)args[1],
//                                        (uint32_t)args[2]);

//         case SYS_write:
//             return (uint32_t) sys_write((int)args[0],
//                                         (const char*)args[1],
//                                         (uint32_t)args[2]);

//         case SYS___time:
//             return (uint32_t) sys_time();

//         case SYS_reboot:
//             sys_reboot();
//             return 0;

//         case SYS_yield:
//             sys_yield();
//             return 0;

//         default:
//             // Unknown or unsupported system call
//             return (uint32_t)-1;
//     }
// }

/*
 * SYS_exit: Terminate a process and call SYS_yield() function
 * Changes the process state to 'terminated' and calls yield()
 */
void sys_exit(void)
{
    // Change current task state to terminated
    if (current_task_index < MAX_TASKS)
    {
        tasks[current_task_index].status = TASK_BLOCKED_STATE; // Use blocked state as terminated
    }

    // Call yield to switch to next task
    sys_yield();
}

/*
 * SYS_getpid: Return task ID of the current task
 */
uint32_t sys_getpid(void)
{
    if (current_task_index < MAX_TASKS)
    {
        return (uint32_t)tasks[current_task_index].task_id;
    }
    return current_task_id; // Return current task ID if no valid task
}

/*
 * SYS_read: Read data from file descriptor
 * For STDIN_FILENO, read from USART
 */


static char uart_recv_char(void)
{
    while (!(UART_SR & UART_RX_READY));  // Wait until data received
    return (char)(UART_DR & 0xFF);       // Read received byte
}
int sys_read(int fd, char *buf, uint32_t size)
{
    if (buf == NULL || size == 0)
    {
        return -1;
    }

    if (fd == STDIN_FILENO)
    {
        // // // Read from USART (console input)
        int bytes_read = 0;
        int max_size = (size > 256) ? 256 : size; // Limit to 256 bytes
        // //kprintf("\n%d\n", max_size);
        // // for (int i = 0; i < 31; i++)
        // // {
        // //     kprintf("\ni hocche %d\n", i);
        // // }
        for (int i = 0; i < max_size; i++)
        {
            // for (uint32_t i = 0; i < max_size; i++)
            // {
            //     int c=-1;
            //     c=Uart_read(__CONSOLE);
            //     if(c==-1){
            //         i--;
            //     }
            // }
            // kprintf("\ni hocche: %d\n",i);
            // Wait for data to be available (busy-wait polling)
            // while (!IsDataAvailable(__CONSOLE))
            // {
            //     // Busy wait - no WFI to avoid sleep issues
            //     // The USART interrupt will fill the ring buffer
            // }

            int c = uart_recv_char();
            if (c == -1)
            {
                break;
            }

            buf[i] = (char)c;
            bytes_read++;

            // Check for termination character
            if (c == '\n' || c == '\r' || c == '\0')
            {
                break;
            }
        }
        // //kprintf("\nCall hoise\n");
        return (int)bytes_read;
        // kscanf("%s",buf);
        // return 5;
    }

    // if (fd != 0)  // only STDIN supported
    //     return -1;

    // for (unsigned int i = 0; i < size; i++) {
    //     char c = uart_recv_char();  // Wait and read one char
    //     buf[i] = c;
    //     if (c == '\r' || c == '\n') {  // stop on Enter key
    //         buf[i] = '\0';
    //         break;
    //     }
    // }

    // return (int)size;
    // For other file descriptors, return error (not implemented)
    return -1;
}

/*
 * SYS_write: Write data to file descriptor
 * For STDOUT_FILENO, write to USART
 */
int sys_write(int fd, const char *buf, uint32_t size)
{
    if (buf == NULL || size == 0)
    {
        return -1;
    }

    if (fd == STDOUT_FILENO || fd == STDERR_FILENO)
    {
        // Write to USART (console output)

        for (uint32_t i = 0; i < size; i++)
        {
            Uart_write(buf[i], __CONSOLE);
        }
        return (int)size;
    }

    // For other file descriptors, return error (not implemented)
    return -1;
}

/*
 * SYS_time: Return current elapsed time of SysTick in milliseconds
 */
uint32_t sys_time(void)
{
    return __getTime(); // Return SysTick elapsed time in milliseconds
}

/*
 * SYS_reboot: Reboot/restart the microcontroller
 */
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

/*
 * SYS_yield: Voluntarily relinquish CPU to next ready task
 * Triggers PendSV exception for context switching
 */
void sys_yield(void)
{
    // kprintf("The current process is pausing now, allowing the processor to run another process\n");
    // Set PendSV interrupt to trigger context switch
    SCB->ICSR |= (1 << 28); // Set PendSV bit (PENDSVSET)

    // Use data synchronization barrier to ensure write completes
    __DSB();

    // Instruction synchronization barrier
    __ISB();
}