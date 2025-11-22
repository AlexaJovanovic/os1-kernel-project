#include "intrpts.h"

#include <iostream.h>
#include <dos.h>

#include "KernSem.h"
#include "pcb.h"
#include "thread.h"
#include "SCHEDULE.H"
#include "System.h"


// Helper variables for saving stack pointers during context switching
volatile unsigned tsp;
volatile unsigned tss;

// Saving inital(old) timer interrupt address
unsigned oldTimerOFF, oldTimerSEG;

// Hijacking the timer interrupt to kernel code and relocating old isr to entry 60h
void inic(){
	asm{
		cli
		push es
		push ax

		mov ax,0   //  ; initialize isr
		mov es,ax

		mov ax, word ptr es:0022h //; save old isr
		mov word ptr oldTimerSEG, ax
		mov ax, word ptr es:0020h
		mov word ptr oldTimerOFF, ax

		mov word ptr es:0022h, seg timerInterrupt	 // set up new isr
		mov word ptr es:0020h, offset timerInterrupt 

		mov ax, oldTimerSEG	 //	relocate old timer isr to "int 60h"
		mov word ptr es:0182h, ax 
		mov ax, oldTimerOFF
		mov word ptr es:0180h, ax

		pop ax
		pop es
		sti
	}
}

// Restoring old timer isr when kernel has finished running
void restore(){
	asm {
		cli
		push es
		push ax

		mov ax,0
		mov es,ax


		mov ax, word ptr oldTimerSEG
		mov word ptr es:0022h, ax
		mov ax, word ptr oldTimerOFF
		mov word ptr es:0020h, ax

		pop ax
		pop es
		sti
	}
}

pInterrupt oldTimerISR;



void initializeTimerInterrupt() {
	inic();
}


void initializeDispatchInterrupt() {
	setvect(0x61, dispatchInterrupt);
}

void initializeForkInterrupt() {
	setvect(0x62, forkInterrupt);
}

void restoreTimerInterrupt() {
	restore();
}

// System tick
void tick();

void interrupt timerInterrupt(...){	// timmer isr
	tick();
	System::updateOnTick();
	
	// calling initial system isr
	asm int 60h;

	if(System::tickCounter > 0) {
		if (--System::tickCounter == 0) {
			if(System::preemptionEnabled) {
				// saving stack pointer
				asm{
					mov tsp, sp
					mov tss, ss
				}
				System::runningPCB->sp = tsp;
				System::runningPCB->ss = tss;

				System::changeRunningProcess();

				// restoring new stack pointer
				tsp = System::runningPCB->sp;
				tss = System::runningPCB->ss;
				asm{
					mov sp, tsp   // restore sp
					mov ss, tss
				}
			}
			else {
				System::contextSwitchRequested = TRUE;
			}
		}
	}

}



void interrupt dispatchInterrupt(...){	// isr
	// saving stack pointer
	asm {
		mov tsp, sp
		mov tss, ss
	}
	System::runningPCB->sp = tsp;
	System::runningPCB->ss = tss;

	// choosing next process
	System::changeRunningProcess();

	// restoring new stack pointer
	tsp = System::runningPCB->sp;
	tss = System::runningPCB->ss;
	asm {
		mov sp, tsp   // restore sp
		mov ss, tss
	}
}

void forkRunningPCB(){
	// we need to update childs stack up to this far
	unsigned parent_tss = tss;
	unsigned parent_tsp = tsp;

	INTERRUPT_ENABLE; // interrupts can now be enabled, info in tss and tsp is now stored locally


	// clone running thread and get new threads PCB
	PCB* parentPCB = (PCB*) System::runningPCB;
	PCB* childPCB = System::getThreadPCB(parentPCB->myThread->clone());

	parentPCB->listOfForkChildren->addToBack(childPCB);

	char* parentStack = (char*) parentPCB->stack;
	char* childStack = (char*) childPCB->stack;


	char *parentFarSP = (char*) MK_FP(tss, tsp); // we need to make child stack up to this point

	long childParentStackOffset = ((long)childStack) - ((long)parentStack);  // just adding this to pointer to parents stack converts it to pointer at childs stack

	long currFarSPoffset = parentFarSP - parentStack;
	long currStackSize = parentPCB->stackSize*sizeof(unsigned) - currFarSPoffset;

	char* childFarSP = (char*)((long)parentFarSP + childParentStackOffset);
	
	// copy parent stack

	for(int i = 0; i < currStackSize; i++) {
		childFarSP[i] = parentFarSP[i];
	}

	// change BPs on child stack

	i = 0;

	unsigned* parentFarBP = (unsigned*) parentFarSP;
	unsigned* childFarBP = (unsigned*) parentFarSP;

	while ((*parentFarBP) != 0) {
		parentFarBP = (unsigned *) MK_FP(FP_SEG(parentFarBP), *parentFarBP); // next BP

		i++;
		// translating BP from parents stack to childs stack
		*childFarBP = FP_OFF(((long)parentFarBP) + childParentStackOffset);

		childFarBP = (unsigned *) MK_FP(FP_SEG(childFarBP), *childFarBP);  // nakon sto podmetnemo vrednost
	}

	
	// set child PCB params

	childPCB->started = TRUE;

	childPCB->ss = FP_SEG(childFarSP);
	childPCB->sp = FP_OFF(childFarSP);

	// set parent and child return values
	parentPCB->forkReturnValue = childPCB->id;
	childPCB->forkReturnValue = 0;

	INTERRUPT_DISABLE; // blocking interrupts because we are preparing to retrun to user code in parents context

	System::putPCBInScheduler(childPCB);

	tss = parent_tss;
	tsp = parent_tsp;

}

void interrupt forkInterrupt(...){
	asm {
		// saving stack pointer
		mov tsp, sp
		mov tss, ss
	}

	// actual fork

	forkRunningPCB();

	asm {
		mov sp, tsp   // restore stack pointer
		mov ss, tss
	}
}


