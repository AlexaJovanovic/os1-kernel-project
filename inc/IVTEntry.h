#ifndef IVTENTRY_H_
#define IVTENTRY_H_

#include "event.h"
#include "intrpts.h"

class KernelEv;

struct KernelEvNode {
	KernelEvNode(KernelEv* kernelEv_, KernelEvNode* next_ = 0) {
		this->kernelEv = kernelEv_;
		this->next = next_;
	};

	KernelEv* kernelEv;
	KernelEvNode* next;

};

class IVTEntry {
public:
	IVTEntry(IVTNo ivtEntryNumber, pInterrupt newISR);

	~IVTEntry();

	void callOldISR();

	void signal();

	void registerEvent(KernelEv*);
	void unregisterEvent(KernelEv*);

	IVTNo ivtEntryNo;
	pInterrupt oldISR;

	KernelEvNode* registeredEvents;

};

#endif /* IVTENTRY_H_ */
