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

#include <sys_init.h>
#include <cm4.h>
#include <kmain.h>
#include <stdint.h>
#include <sys_usart.h>
#include <kstdio.h>
#include <sys_rtc.h>
#include <kstring.h>
#include <unistd.h>  // Include user-level syscall wrappers
#include <kunistd.h> // Include kernel-level functions
#include <ktimes.h>  // Include kernel time functions

static inline void drop_to_unprivileged_mode(void) {
    __asm volatile (
        "mrs r0, control\n\t"        
        "orr r0, r0, #1\n\t"         
        "msr control, r0\n\t"        
        "isb\n\t"                    
        ::: "r0", "memory"
    );
}

// Function to check current privilege level
static inline uint32_t get_privilege_level(void) {
    uint32_t control;
    __asm volatile (
        "mrs %0, control\n\t"
        : "=r" (control)
    );
    return (control & 0x1); // bit 0: 0=privileged, 1=unprivileged
}

#ifndef DEBUG
#define DEBUG 1
#endif

// Define types if not available
typedef uint32_t pid_t;
typedef uint32_t time_t;
int counter = 0;
int reboot_iterations = 3;
void test_syscalls(void)
{
    kprintf("\nhere");
    kprintf("\nTesting syscalls...\n");

    // Test read syscall

    // Test getpid syscall
    kprintf("\nCalling getpid...\r\n");
    uint32_t pid = getpid();
    kprintf("\nProcess ID: %d\r\n", pid);

    // Test time syscall
    kprintf("\nCalling getSysTickTime...\r\n");
    uint32_t time = getSysTickTime();
    kprintf("\nSystem time: %d ms\r\n", time);

    // Test write syscall
    kprintf("\nTesting syswrite: ");
    write(STDOUT_FILENO, "Wrote this using system call\n", 30);
    // kprintf("The current process will yield now\n");
    // ms_delay(2000);
    // yield();
    // ms_delay(2000);
    // process_exit();
    kprintf("\nTesting read syscall - Type a string (max 256) and press Enter: ");
    ms_delay(50);
    char input_buffer[256];
    int bytes_read = 0;
    bytes_read = read(STDIN_FILENO, input_buffer, sizeof(input_buffer));
    if (bytes_read > 0)
    {
        input_buffer[bytes_read] = '\0'; // Null terminate
        kprintf("\r\nRead %d bytes: '%s'\r\n", bytes_read, input_buffer);
    }
    else
    {
        kprintf("\r\nRead syscall returned error: %d\r\n", bytes_read);
    }
    kprintf("\nRead call is complete\n");
    if (counter == reboot_iterations)
    {
        kprintf("\n%d iterations have been done. Will reboot after 5 seconds using sys_reboot.\n", reboot_iterations);
        ms_delay(5000);
        // reboot();
    }
}


void test_syscalls2(void)
{
    kprintf("\nTesting syscalls...\n");

    // Test read syscall

    // Test getpid syscall
    // kprintf("\nCalling getpid...\r\n");
    // uint32_t pid = getpid();
    // kprintf("\nProcess ID: %d\r\n", pid);

    // // Test time syscall
    // kprintf("\nCalling getSysTickTime...\r\n");
    // uint32_t time = getSysTickTime();
    // kprintf("\nSystem time: %d ms\r\n", time);

    // Test write syscall
    kprintf("\nTesting syswrite: ");
    int a = write(STDOUT_FILENO, "Wrote this using system call\n", 30);
    kprintf("written is %d'\n", a);
    // kprintf("The current process will yield now\n");
    // ms_delay(2000);
    // yield();
    // ms_delay(2000);
    // process_exit();
    kprintf("\nTesting read syscall - Type a string (max 256) and press Enter: ");
    ms_delay(50);
    char input_buffer[256];
    int bytes_read = 0;
    bytes_read = read(STDIN_FILENO, input_buffer, sizeof(input_buffer));
    if (bytes_read > 0)
    {
        input_buffer[bytes_read] = '\0'; // Null terminate
        kprintf("\r\nRead %d bytes: '%s'\r\n", bytes_read, input_buffer);
    }
    else
    {
        kprintf("\r\nRead syscall returned error: %d\r\n", bytes_read);
    }
    kprintf("\nRead call is complete\n");
    if (counter == reboot_iterations)
    {
        kprintf("\n%d iterations have been done. Will reboot after 5 seconds using sys_reboot.\n", reboot_iterations);
        ms_delay(5000);
        reboot();
    }
}


void test_syscalls3(void)
{
    kprintf("\nTesting read...\n");
    ms_delay(100);
    char input_buffer[256];
    uint32_t priv_level = get_privilege_level();
    ms_delay(100);
    kprintf("============Mode: %d===========\n", priv_level);
    ms_delay(100);
    int bytes_read = read(STDIN_FILENO, input_buffer, sizeof(input_buffer));
    ms_delay(50);
    if (bytes_read > 0)
    {
        input_buffer[bytes_read] = '\0'; 
        kprintf("read() returned %d bytes: '%s'\n", bytes_read, input_buffer);
    }
    else
    {
        kprintf("read() returned error: %d\n", bytes_read);
    }

    ms_delay(1000);
    kprintf("\nTesting syswrite: ");
    priv_level = get_privilege_level();
    kprintf("============Mode: %d===========\n", priv_level);
    int a = write(STDOUT_FILENO, "Wrote this using system call\n", 30);
    kprintf("written is %d'\n", a);
    ms_delay(1000);
    uint32_t pid = getpid();
    kprintf("\nProcess ID: %d\r\n", pid);
    ms_delay(1000);
    uint32_t time = getSysTickTime();
    kprintf("\nSystem time: %d ms\r\n", time);
    kprintf("\nSyscall test complete.\n");
    reboot();

}


void kmain(void)
{
    __sys_init();
    
    // After system initialization, we're in privileged mode
    kprintf("\n=== DUOS Kernel Started ===\n");
    kprintf("System initialization complete\n");
    
    // Check current privilege level (should be 0 = privileged)
    uint32_t priv_level = get_privilege_level();
    kprintf("priv level: %d(its privileged mode)\n", priv_level);
    ms_delay(1000);
    drop_to_unprivileged_mode();
    priv_level = get_privilege_level();
    kprintf("changed mode: %d(it's unprivileged mode)\n", priv_level);
    ms_delay(1000);
    // Verify we're now unprivileged
    priv_level = get_privilege_level();
    while (1)
    {
        ms_delay(1000);
        test_syscalls3();
        ms_delay(3000);
        kprintf("ENDED");
        process_exit();
        }
}