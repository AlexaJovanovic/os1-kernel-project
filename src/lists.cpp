#include "lists.h"

#include "pcb.h"
#include "thread.h"
#include "KernSem.h"


void PCBList::pushFront(PCB* pcb) {
	System::preemptionEnabled = FALSE;

	PCBListNode* p = new PCBListNode(pcb, this->head);

	this->head = p;

	if (this->tail == 0) this->tail = p;

	System::preemptionEnabled = TRUE;
	if (System::contextSwitchRequested) dispatch();

}

PCB* PCBList::popFront() {
	PCB* ret = 0;
	System::preemptionEnabled = FALSE;

	if(this->head != 0) {
		ret = this->head->pcb;

		PCBListNode* old = this->head;
		this->head = this->head->next;

		if (this->head == 0) this->tail = 0;
		delete old;
	}
	System::preemptionEnabled = TRUE;
	if (System::contextSwitchRequested) dispatch();

	return ret;
}

void PCBList::addToBack(PCB* pcb) {
	System::preemptionEnabled = FALSE;

	PCBListNode* p = new PCBListNode(pcb);

	if (this->tail == 0) {
		this->head = p;
	}
	else {
		tail->next = p;
	}
	this->tail = p;

	System::preemptionEnabled = TRUE;
	if (System::contextSwitchRequested) dispatch();

}

PCBList::PCBList() {
	this->head = 0;
	this->tail = 0;
}

PCBList::~PCBList() {
	while(this->popFront() != 0);
}

PCB* PCBList::searchListForID(ID id) {
	System::preemptionEnabled = FALSE;
	PCBListNode* p = this->head;
	while (p) {
		if (p->pcb->id == id){
			System::preemptionEnabled = TRUE;
			if (System::contextSwitchRequested) dispatch();
			return p->pcb;
		}
	}
	System::preemptionEnabled = TRUE;
	if (System::contextSwitchRequested) dispatch();
	return 0;
}

void KernSemList::pushFront(KernelSem* semaphore) {
	System::preemptionEnabled = FALSE;

	KernSemListNode* p = new KernSemListNode(semaphore, this->head);

	this->head = p;

	if (this->tail == 0) this->tail = p;

	System::preemptionEnabled = TRUE;
	if (System::contextSwitchRequested) dispatch();
}

KernSemList::KernSemList() {
	this->head = 0;
	this->tail = 0;
}

void KernSemList::deleteKernelSem(KernelSem* sem) {
	System::preemptionEnabled = FALSE;

	KernSemListNode* prev = 0;
	KernSemListNode* curr = this->head;
	while(curr != 0 && curr->semaphore != sem) {
		prev = curr;
		curr = curr->next;
	}
	if(curr == 0) return;

	if (prev == 0) {
		this->popFront();
	}
	else {
		this->deleteAfter(prev);
	}

	System::preemptionEnabled = TRUE;
	if (System::contextSwitchRequested) dispatch();
}

KernelSem* KernSemList::popFront() {
	KernelSem* ret = 0;

	if(this->head != 0) {
		ret = this->head->semaphore;

		KernSemListNode* old = this->head;
		this->head = this->head->next;

		if (this->head == 0) this->tail = 0;
		delete old;
	}

		return ret;
}

void KernSemList::deleteAfter(KernSemListNode* p) {
	if (p->next == 0) return;

	KernSemListNode* old = p->next;

	if(this->tail == old) this->tail = p;

	p->next = p->next->next;

	delete old;
}

void KernSemList::updateAllOnTick() volatile {
	KernSemListNode* p = this->head;

	while (p != 0) {
		p->semaphore->updateOnTick();
		p = p->next;
	}

}

BlockedOnSemPCBList::BlockedOnSemPCBList() {
	this->head = this->tail = 0;
}

BlockedOnSemPCBList::~BlockedOnSemPCBList() {
	while(this->head != 0) {
		this->unblock();
	}
}


void BlockedOnSemPCBList::blockRunning(Time maxTimeToWait) {
	System::runningPCB->ready = FALSE;
	System::runningPCB->ticksWaiting = maxTimeToWait;

	PCBListNode* newNode = new PCBListNode((PCB*) System::runningPCB);
	if(this->tail == 0) {
		this->head = newNode;
	}
	else {
		this->tail->next = newNode;
	}
	this->tail = newNode;

	//cout << "blokirana je nit " <<  System::runningPCB->id << " na smaforu\n";

	System::preemptionEnabled = TRUE;
	dispatch();
}

void BlockedOnSemPCBList::updateOnTick() {
	PCBListNode* curr = this->head;
	PCBListNode* prev = 0;

	while (curr != 0) {
		PCB* blocked = curr->pcb;

		curr = curr->next;

		if (blocked->ticksWaiting > 0) {
			if (--(blocked->ticksWaiting) == 0) {
				blocked->ready = TRUE;
				blocked->unblockedBySignalOnSemaphore = FALSE;

				if(prev == 0) {
					PCBListNode* old = this->head;

					this->head = this->head->next;
					if (this->head == 0) this->tail = 0;

					delete old;
				}
				else {
					PCBListNode* old = prev->next;
					prev->next = curr;

					delete old;
				}
				System::putPCBInScheduler(blocked);
			}
			else {
				prev = prev->next;
			}
		}
		else {
			prev = prev->next;
		}
	}
}

void BlockedOnSemPCBList::unblock() {
	if(this->head == 0) {
		cout << "ERROR: KernelSem::unblock() called on null pointer!\n"; // should never happen
		return;
	}
	PCB* unblocked = this->head->pcb;

	PCBListNode* old = this->head;

	this->head = this->head->next;
	if (this->head == 0) this->tail = 0;

	delete old;

	unblocked->ready = TRUE;
	unblocked->unblockedBySignalOnSemaphore = TRUE;

	System::putPCBInScheduler(unblocked);
}





