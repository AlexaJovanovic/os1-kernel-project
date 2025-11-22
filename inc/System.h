#ifndef SYSTEM_H_
#define SYSTEM_H_

#include "lists.h"

typedef unsigned int Time;

typedef unsigned long StackSize;

// sizes are in sizeof(unsigned)

const StackSize defaultStackSize = 4096;

const StackSize maxStackSize = 32764;

const StackSize minStackSize = 512;

typedef unsigned int Time; // time, x 55ms

const Time defaultTimeSlice = 2; // default = 2*55ms


typedef int ID;


#define TRUE 1
#define FALSE 0

#define INTERRUPT_DISABLE asm cli
#define INTERRUPT_ENABLE asm sti

class Thread;
class MainUserThread;
class Semaphore;

class System {
public:

	static void initialize();

	static void updateOnTick();

	// should only be called during context switches
	static void changeRunningProcess();

	static void launchNewProcess();
	static void killRunningProcess();


	static void putPCBInScheduler(PCB* pcb);
	static PCB* getPCBFromScheduler();

	static PCB* getThreadPCB(Thread* t);


	static void shutDown();

	static int preemptionEnabled;
	static int contextSwitchRequested;

	static volatile int tickCounter;

	static PCB* volatile runningPCB;
	static PCB* volatile mainPCB;

	static Thread* idleThread;
	static MainUserThread* mainUserThread;

	static PCBList* listOFAllPCBs;

	static KernSemList* listOfAllSemaphores;

	static volatile int numberOfPCBsInScheduler;

	static Semaphore* testSem1;
};


#endif /* SYSTEM_H_ */
