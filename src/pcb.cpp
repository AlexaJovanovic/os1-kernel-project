#include "pcb.h"

#include <iostream.h>
#include <dos.h>

#include "lists.h"
#include "intrpts.h"
#include "SCHEDULE.H"
#include "System.h"

int PCB::lastPID = 0;

PCB::PCB(Thread* myThread_, StackSize stackSize_, Time timeSlice_) {

	this->myThread = myThread_;
	this->timeSlice = timeSlice_;
	this->stackSize = stackSize_;
	this->id = PCB::lastPID++;
	this->unblockedBySignalOnSemaphore = FALSE;

	this->started = FALSE;
	this->finished = FALSE;
	this->ready = TRUE;

	this->ticksWaiting = 0;


	this->listOfPCBsWaiting = new PCBList();
	this->listOfForkChildren = new PCBList();

	if (this->myThread != 0) { // if pcb represents a user thread
		this->stack = new unsigned[this->stackSize];
		this->createNewContext();
		System::listOFAllPCBs->addToBack(this);
	}

}


PCB::~PCB(){
	if(this->myThread != 0) {
		delete[] this->stack;
	}
}

void PCB::start() {
	if (!this->finished && !this->started) {
		this->started = TRUE;
		this->ready = TRUE;
		System::putPCBInScheduler(this);
	}
}

void PCB::waitToComplete() {
	INTERRUPT_DISABLE;

	if(this->finished || !this->started || this == System::runningPCB) {
		INTERRUPT_ENABLE;
		return;
	}

	this->listOfPCBsWaiting->pushFront((PCB*)System::runningPCB);

	System::runningPCB->ready = FALSE;

	INTERRUPT_ENABLE;
	dispatch();
}


void PCB::waitForForkChildren() {
	PCBListNode* p = this->listOfForkChildren->getHead();

	while (p != 0) {
		p->pcb->waitToComplete();
		p = p->next;
	}
}

void PCB::createNewContext() {

	this->stack[this->stackSize - 1] = 0x200; // set I flag in initial PSW

	this->stack[this->stackSize - 2] = FP_SEG(System::launchNewProcess); // segment part of the first instruction
	this->stack[this->stackSize - 3] = FP_OFF(System::launchNewProcess); // offset part of the first instruction

	this->stack[this->stackSize - 12] = 0;  // first BP, last BP on stack to be changed during fork

	this->ss = FP_SEG(this->stack + this->stackSize - 12); // starting ss
	this->sp = FP_OFF(this->stack + this->stackSize - 12); // starting sp
}



MainPCB::MainPCB() : PCB(0, defaultStackSize, 0) {

}

