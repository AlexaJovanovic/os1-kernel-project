#include "IVTEntry.h"

#include <dos.h>

#include "KernelEv.h"


IVTEntry* IVTEntries[256];


IVTEntry::IVTEntry(IVTNo ivtEntryNumber, pInterrupt newISR) {
	this->ivtEntryNo = ivtEntryNumber;

	IVTEntries[this->ivtEntryNo] = this;

	// save old ISR
	this->oldISR = getvect(this->ivtEntryNo);
	setvect(this->ivtEntryNo, newISR);

	this->registeredEvents = 0;

}


IVTEntry::~IVTEntry() {
	// restoring old ISR
	setvect(this->ivtEntryNo, this->oldISR);
}


void IVTEntry::callOldISR() {
	this->oldISR();
}

void IVTEntry::signal() {

	// signalizing that interrupt has occured to all registered events
	KernelEvNode* p = this->registeredEvents;

	while (p != 0) {
		p->kernelEv->signal();
		p = p->next;
	}


}

void IVTEntry::registerEvent(KernelEv* ev) {
	System::preemptionEnabled = FALSE;

	KernelEvNode* p = new KernelEvNode(ev, this->registeredEvents);
	this->registeredEvents = p;

	System::preemptionEnabled = TRUE;

	if(System::contextSwitchRequested) dispatch();
}

void IVTEntry::unregisterEvent(KernelEv* ev) {
	System::preemptionEnabled = FALSE;

	KernelEvNode* prev = 0;
	KernelEvNode* curr = this->registeredEvents;

	while (curr != 0 && curr->kernelEv != ev) {
		prev = curr;
		curr = curr->next;
	}

	if(curr != 0) {
		if(prev == 0) {
			this->registeredEvents = curr->next;
		}
		else {
			prev->next = curr->next;
		}
		delete curr;
	}

	System::preemptionEnabled = TRUE;

	if(System::contextSwitchRequested) dispatch();
}
