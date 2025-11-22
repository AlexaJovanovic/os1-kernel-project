#include "KernSem.h"

#include <iostream.h>

#include "thread.h"
#include "intrpts.h"
#include "pcb.h"

#include "System.h"


KernelSem::KernelSem(int initialValue) {
	this->blockedPCBs = new BlockedOnSemPCBList;

	this->val = initialValue;

	System::listOfAllSemaphores->pushFront(this);
}

KernelSem::~KernelSem() {

	System::listOfAllSemaphores->deleteKernelSem(this);

	delete this->blockedPCBs;

}


int KernelSem::synchronizedWait(Time maxTimeToWait) {
	System::preemptionEnabled = FALSE;

	if(--(this->val) < 0) {
		this->blockedPCBs->blockRunning(maxTimeToWait);
	}
	else {
		System::runningPCB->unblockedBySignalOnSemaphore = TRUE;
	}

	int ret = System::runningPCB->unblockedBySignalOnSemaphore;

	System::preemptionEnabled = TRUE;

	if(System::contextSwitchRequested) dispatch();

	return ret;
}

void KernelSem::synchronizedSignal() {
	System::preemptionEnabled = FALSE;

	if (++(this->val) <= 0) this->blockedPCBs->unblock();

	System::preemptionEnabled = TRUE;

	if(System::contextSwitchRequested) dispatch();
}

void KernelSem::updateOnTick() volatile {
	this->blockedPCBs->updateOnTick();
}


