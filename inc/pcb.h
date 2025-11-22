#ifndef PCB_H_
#define PCB_H_

#include "thread.h"

class PCBList;

class PCB {
public:

	PCB(Thread* myThread_, StackSize stackSize_, Time timeSlice_);
	~PCB();

	void start();

	void waitToComplete();
	void waitForForkChildren();

	unsigned sp;
	unsigned ss;

	StackSize stackSize;
	unsigned * stack;

	int started;
	int finished;
	int ready;

	int unblockedBySignalOnSemaphore;
	ID forkReturnValue;

	int ticksWaiting;

	int timeSlice;

	Thread* myThread;
	ID id;


	PCBList* listOfPCBsWaiting;
	PCBList* listOfForkChildren;

	void createNewContext();

	static ID lastPID;

	static PCBListNode* listOfAllPCBs;
	static void launchNewThread();
};


class MainPCB : public PCB {
public:
	MainPCB();
};


#endif /* PCB_H_ */
