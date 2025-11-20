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
 
#ifndef _SYSCALL_H
#define _SYSCALL_H
#include <stdint.h>
void sys_exit(void);
uint32_t sys_getpid(void);
int sys_read(int fd, char *buf, uint32_t size);
int sys_write(int fd, const char *buf, uint32_t size);
uint32_t sys_time(void);
void sys_reboot(void);
void sys_yield(void);

/* Initialize syscall system */
void syscall_init(void);

/* --------------------------------------------------------------------------
 *  Syscall dispatcher invoked from SVC_Handler_C
 *  svc_number  : syscall ID (from R0)
 *  args        : pointer to argument array stacked by user context
 * --------------------------------------------------------------------------*/
uint32_t syscall_dispatch(uint32_t svc_number, uint32_t *args);

/* --------------------------------------------------------------------------
 *  Simple syscall dispatcher called directly from SVC handler
 *  syscall_num : syscall ID 
 *  arg1, arg2, arg3 : syscall arguments
 * --------------------------------------------------------------------------*/
uint32_t simple_syscall_dispatch(uint32_t syscall_num, uint32_t arg1, uint32_t arg2, uint32_t arg3);

/* --------------------------------------------------------------------------
 *  C portion of SVC handler - extracts syscall info from stack frame
 *  svc_args    : pointer to saved context (stack frame)
 * --------------------------------------------------------------------------*/
uint32_t SVC_Handler_C(uint32_t *svc_args);

#endif

