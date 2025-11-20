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
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <syscall_def.h>

/* Write your highlevel I/O details */

/*
 * Application layer syscall wrapper functions
 * These functions use SVC (Supervisor Call) to invoke kernel services
 */

/* 
 * process_exit() - Terminate current process
 * Calls SYS_exit syscall
 */
void process_exit(void)
{
    __asm volatile (
        "mov r0, %0\n\t"     // Load SYS__exit into R0
        "svc #0\n\t"         // Supervisor call
        :
        : "i" (SYS__exit)
        : "r0"
    );
}

/*
 * getpid() - Get process ID of current task
 * Returns the task ID from TCB
 */
uint32_t getpid(void)
{
    uint32_t result;
    __asm volatile (
        "mov r0, %1\n\t"     // Load SYS_getpid into R0
        "svc #0\n\t"         // Supervisor call
        "mov %0, r0\n\t"     // Store result from R0
        : "=r" (result)
        : "i" (SYS_getpid)
        : "r0"
    );
    return result;
}

/*
 * read() - Read data from file descriptor
 * fd: file descriptor (STDIN_FILENO for console input)
 * buf: buffer to store read data
 * size: maximum number of bytes to read
 */
int read(int fd, char *buf, uint32_t size)
{
    int result;
    __asm volatile (
        "mov r1, %2\n\t"     // Load fd into R1
        "mov r2, %3\n\t"     // Load buf into R2
        "mov r3, %4\n\t"     // Load size into R3
        "mov r0, %1\n\t"     // Load SYS_read into R0 (after other args)
        "svc #0\n\t"         // Supervisor call
        "mov %0, r0\n\t"     // Store result from R0
        : "=r" (result)
        : "i" (SYS_read), "r" (fd), "r" (buf), "r" (size)
        : "r0", "r1", "r2", "r3"
    );
    return result;
}

// int read(int fd, char *buf, uint32_t size)
// {
//     register int r0 __asm__("r0") = SYS_read;
//     register int r1 __asm__("r1") = fd;
//     register char *r2 __asm__("r2") = buf;
//     register unsigned int r3 __asm__("r3") = size;
//     __asm volatile("SVC #0" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r3));
//     return r0;
// }

/*
 * write() - Write data to file descriptor
 * fd: file descriptor (STDOUT_FILENO for console output)
 * buf: buffer containing data to write
 * size: number of bytes to write
 */
int write(int fd, const char *buf, uint32_t size)
{
    int result;
    __asm volatile (
        "mov r1, %2\n\t"     // Load fd into R1
        "mov r2, %3\n\t"     // Load buf into R2
        "mov r3, %4\n\t"     // Load size into R3
        "mov r0, %1\n\t"     // Load SYS_write into R0 (after other args)
        "svc #0\n\t"         // Supervisor call
        "mov %0, r0\n\t"     // Store result from R0
        : "=r" (result)
        : "i" (SYS_write), "r" (fd), "r" (buf), "r" (size)
        : "r0", "r1", "r2", "r3"
    );
    return result;
}

/*
 * getSysTickTime() - Get current system time in milliseconds
 * Returns elapsed time from SysTick timer
 */
uint32_t getSysTickTime(void)
{
    uint32_t result;
    __asm volatile (
        "mov r0, %1\n\t"     // Load SYS___time into R0
        "svc #0\n\t"         // Supervisor call
        "mov %0, r0\n\t"     // Store result from R0
        : "=r" (result)
        : "i" (SYS___time)
        : "r0"
    );
    return result;
}

/*
 * reboot() - Restart the microcontroller
 * Performs controlled software reset
 */
void reboot(void)
{
    __asm volatile (
        "mov r0, %0\n\t"     // Load SYS_reboot into R0
        "svc #0\n\t"         // Supervisor call
        :
        : "i" (SYS_reboot)
        : "r0"
    );
}

/*
 * yield() - Voluntarily relinquish CPU to next task
 * Allows cooperative multitasking
 */
void yield(void)
{
    __asm volatile (
        "mov r0, %0\n\t"     // Load SYS_yield into R0
        "svc #0\n\t"         // Supervisor call
        :
        : "i" (SYS_yield)
        : "r0"
    );
}

