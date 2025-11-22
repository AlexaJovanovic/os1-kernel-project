#include "KernelEv.h"

#include "IVTEntry.h"
#include "pcb.h"
#include "System.h"


extern IVTEntry* IVTEntries[];

KernelEv::KernelEv(IVTNo ivtNo) {
	this->creatingThreadPCB = (PCB*) System::runningPCB;
	this->val = 0;
	this->threadBlockedOnThisEvent = FALSE;

	this->ivtEntryNo = ivtNo;

	// registering at IVTEntry

	IVTEntries[this->ivtEntryNo]->registerEvent(this);
}

KernelEv::~KernelEv() {
	IVTEntries[this->ivtEntryNo]->unregisterEvent(this);
}

void KernelEv::wait() {
	if (System::runningPCB == this->creatingThreadPCB) {
		INTERRUPT_DISABLE;
		if(this->val == 1) {
			this->val = 0;
		}
		else {

			this->threadBlockedOnThisEvent = TRUE;

			System::runningPCB->ready = FALSE;

			INTERRUPT_ENABLE;

			dispatch();
		}
		INTERRUPT_ENABLE;
	}
}

void KernelEv::signal() {
	if(this->val == 0) {
		if(this->threadBlockedOnThisEvent) {
			this->unblock();
		}
		else {
			this->val = 1;
		}
	}
}

void KernelEv::unblock() {
	this->creatingThreadPCB->ready = TRUE;
	System::putPCBInScheduler(this->creatingThreadPCB);
}
