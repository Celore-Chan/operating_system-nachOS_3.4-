// progtest.cc 
//	Test routines for demonstrating that Nachos can load
//	a user program and execute it.  
//
//	Also, routines for testing the Console hardware device.
//
// Copyright (c) 1992-1993 The Regents of the University of California.
// All rights reserved.  See copyright.h for copyright notice and limitation 
// of liability and disclaimer of warranty provisions.

#include "copyright.h"
#include "system.h"
#include "console.h"
#include "addrspace.h"
#include "synch.h"

//----------------------------------------------------------------------
// StartProcess
// 	Run a user program.  Open the executable, load it into
//	memory, and jump to it.
//----------------------------------------------------------------------
// 全局变量：用于存储从 Exec 系统调用传递的地址空间
static AddrSpace* execSpace = NULL;
static int childExitCode = 0;

//----------------------------------------------------------------------
// StartProcess (原有版本 - 用于主线程加载第一个应用程序)
//     运行一个用户程序。打开可执行文件，加载到内存，然后跳转执行。
//----------------------------------------------------------------------

void
StartProcess(char *filename)
{
    OpenFile *executable = fileSystem->Open(filename);
    AddrSpace *space;
    
    if (executable == NULL) {
        printf("Unable to open file %s\n", filename);
        return;
    }
    
    space = new AddrSpace(executable);
    currentThread->space = space;
    
    delete executable;  // 关闭文件
    
    space->InitRegisters();   // 设置初始寄存器值
    space->RestoreState();    // 加载页表寄存器
    
    machine->Run();           // 跳转到用户程序
    ASSERT(FALSE);            // machine->Run 永远不会返回
}

//----------------------------------------------------------------------
// StartProcess (重载版本 - 用于 Exec 系统调用创建的子进程)
//     以 SpaceId 作为参数，从全局变量中获取已创建的地址空间
//----------------------------------------------------------------------
void
StartProcess(int processId)
{
    DEBUG('a', "StartProcess: Starting process %d\n", processId);
    
    // 注意：当前线程的 space 已经在 Exec 中设置好了
    // 这里只需要检查并启动
    
    if (currentThread->space == NULL) {
        printf("StartProcess: No address space for process %d\n", processId);
        currentThread->Finish();
        return;
    }
    
    if (currentThread->UserProgramId != processId) {
        printf("StartProcess: Process ID mismatch! Expected %d, got %d\n", 
               processId, currentThread->UserProgramId);
    }
    
    DEBUG('f', "StartProcess: Starting process %d with thread \"%s\"\n", 
          processId, currentThread->getName());
    
    // 初始化寄存器并开始执行
    currentThread->space->InitRegisters();
    currentThread->space->RestoreState();
    
    machine->Run();
    ASSERT(FALSE);
}

// 辅助函数：获取子进程退出码
int GetChildExitCode() {
    return childExitCode;
}

//----------------------------------------------------------------------
// CreateProcessForExec - 为 Exec 系统调用创建新进程
//     这个函数由 Exec 系统调用调用，在子线程中执行
//----------------------------------------------------------------------
void
CreateProcessForExec(int spaceId)
{
    // 这个函数会被 Thread::Fork 调用
    StartProcess(spaceId);
}

//----------------------------------------------------------------------
// 辅助函数：设置要执行的进程的地址空间
//     供 Exec 系统调用使用
//----------------------------------------------------------------------
void
SetExecSpace(AddrSpace *space)
{
    execSpace = space;
}

// Data structures needed for the console test.  Threads making
// I/O requests wait on a Semaphore to delay until the I/O completes.

static Console *console;
static Semaphore *readAvail;
static Semaphore *writeDone;

//----------------------------------------------------------------------
// ConsoleInterruptHandlers
// 	Wake up the thread that requested the I/O.
//----------------------------------------------------------------------

static void ReadAvail(_int arg) { readAvail->V(); }
static void WriteDone(_int arg) { writeDone->V(); }

//----------------------------------------------------------------------
// ConsoleTest
// 	Test the console by echoing characters typed at the input onto
//	the output.  Stop when the user types a 'q'.
//----------------------------------------------------------------------

void 
ConsoleTest (char *in, char *out)
{
    char ch;

    console = new Console(in, out, ReadAvail, WriteDone, 0);
    readAvail = new Semaphore("read avail", 0);
    writeDone = new Semaphore("write done", 0);
    
    for (;;) {
	readAvail->P();		// wait for character to arrive
	ch = console->GetChar();
	console->PutChar(ch);	// echo it!
	writeDone->P() ;        // wait for write to finish
	if (ch == 'q') return;  // if q, quit
    }
}
