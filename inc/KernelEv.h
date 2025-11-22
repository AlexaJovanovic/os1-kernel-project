#ifndef KERNELEV_H_
#define KERNELEV_H_

#include "pcb.h"
#include "event.h"

class KernelEv {
public:
	KernelEv(IVTNo ivtNo);
	virtual ~KernelEv();

	void wait();

	void signal();

	void unblock();

	IVTNo ivtEntryNo;

	int val;
	int threadBlockedOnThisEvent;
	PCB* creatingThreadPCB;
};

#endif /* KERNELEV_H_ */
