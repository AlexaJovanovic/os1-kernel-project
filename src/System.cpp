#include "System.h"

#include "intrpts.h"
#include "pcb.h"
#include "SCHEDULE.H"
#include "thread.h"

// TESTING
Semaphore* System::testSem1 = 0;
// !TESTING

int System::preemptionEnabled = 0;
int System::contextSwitchRequested = 0;

volatile int System::tickCounter = 0;

PCBList* System::listOFAllPCBs = 0;
KernSemList* System::listOfAllSemaphores = 0;

PCB* volatile System::runningPCB = 0;
PCB* volatile System::mainPCB = 0;

Thread* System::idleThread = 0;
MainUserThread* System::mainUserThread = 0; // initialized in main because arguments are unknown


volatile int System::numberOfPCBsInScheduler = 0;


void System::initialize() {
	initializeTimerInterrupt();
	initializeDispatchInterrupt();
	initializeForkInterrupt();

	System::preemptionEnabled = TRUE;
	System::contextSwitchRequested = FALSE;


	System::listOFAllPCBs = new PCBList();
	System::listOfAllSemaphores = new KernSemList();

	System::mainPCB = new MainPCB();	// context for the initial thread that starts the kernel
	System::runningPCB = System::mainPCB;

	System::idleThread = new IdleThread();
	System::idleThread->myPCB->ready = FALSE; // so that idle thread is never put in Scheduler

}

void System::updateOnTick() {
	System::listOfAllSemaphores->updateAllOnTick();
}

void System::changeRunningProcess() {
	if(!System::runningPCB->finished && System::runningPCB->ready) {
		System::putPCBInScheduler((PCB*)System::runningPCB);
	}

	if(numberOfPCBsInScheduler == 0) {
		System::runningPCB = System::idleThread->myPCB;
	}
	else {
		System::runningPCB = System::getPCBFromScheduler();
	}

	System::tickCounter = System::runningPCB->timeSlice;
}


void dispatch() {
	System::contextSwitchRequested = FALSE;
	asm int 61h;
}

void System::launchNewProcess() {
	
	System::runningPCB->myThread->run();

	System::killRunningProcess();
}

void System::killRunningProcess() {
	INTERRUPT_DISABLE;

	System::runningPCB->finished = TRUE;
	System::runningPCB->ready = FALSE;

	PCB* waitingPCB = System::runningPCB->listOfPCBsWaiting->popFront();

	while (waitingPCB != 0) {
		waitingPCB->ready = TRUE;
		System::putPCBInScheduler(waitingPCB);
		waitingPCB = System::runningPCB->listOfPCBsWaiting->popFront();
	}

	INTERRUPT_ENABLE;
	dispatch();
}

void System::putPCBInScheduler(PCB* pcb) {
	Scheduler::put(pcb);
	System::numberOfPCBsInScheduler++;
}

PCB* System::getPCBFromScheduler() {
	System::numberOfPCBsInScheduler--;
	return Scheduler::get();
}

PCB* System::getThreadPCB(Thread* t) {
	return t->myPCB;
}

void System::shutDown() {
	delete System::listOFAllPCBs;
	delete System::listOfAllSemaphores;

	delete System::mainPCB;

	delete System::idleThread;


	restoreTimerInterrupt();
}
